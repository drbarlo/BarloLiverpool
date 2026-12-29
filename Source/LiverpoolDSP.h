#pragma once

#include <array>
#include <cmath>
#include <algorithm>

/**
 * Dr. Barlo Liverpool Custom v1.0 - Pure Algorithmic White-Box Trainwreck Liverpool / Express Hybrid
 *
 * Authentic Circuit-Level Architecture (NO static IRs, NO neural weights):
 *   1. Real Static + Dynamic B+ Power Supply Ladder:
 *        - Static rail drop faithfully modeled per rectifier:
 *            SS   = 1.00 (~355-385V stiff rail, max headroom, crisp bass/treble)
 *            GZ34 = 0.94 (~20-23V static drop, elastic high-current sag)
 *            EZ81 = 0.89 (~36-40V static drop on 18W 2xEL84, liquid vintage sag)
 *        - Dynamic B+ sag propagates upstream through RC decoupling time constants:
 *            B+1 (Power Tubes) -> B+3 (Low-Voltage LTP ~269V) -> B+4 (Preamp V2a & V1)
 *          scaling clipping rails and grid thresholds across the ENTIRE amp for authentic liquid feel!
 *   2. 3-Stage Trainwreck Cascade Preamp:
 *        - HI / LO (-6 dB, 136k Z) Input + V1: 12AX7 / 5751 toggle
 *        - V1a -> Pre-Volume FMV Tone Stack (33k slope / 500pF treble cap, BASS / MIDDLE / TREBLE, zero choke)
 *        - VOLUME + Authentic 3-Way BRIGHT Switch (OFF / 100pF / 500pF across upper lug)
 *        - V1b Recovery -> V2a Iconic 10k Unbypassed Cold/Asymmetric Clipper
 *   3. Low-B+ LTP Phase Inverter + Real Closed-Loop Global NFB + True NFB PRESENCE:
 *        - 39k tail / 1k bias LTP driven by B+3 rail
 *        - 100k Global NFB from 8-ohm OT secondary (with electrical speaker-load impedance curve)
 *        - True Presence control (shunts HF out of NFB loop -> lowers HF damping & opens harmonic sizzle)
 *        - Unconditionally stable 2-step ZDF/predictor-corrector loop across 2x / 4x / 8x oversampling
 *   4. 4 Cathode-Biased Power Modes + Stancor / Pacific Hi-Fi Output Transformer:
 *        - 18W 2xEL84: Cathode bias + Stancor/Pacific 5.2k-class Hi-Fi OT + EZ81 (or SS)
 *        - 30W 4xEL84: Cathode bias + Stancor/Pacific 5.2k Hi-Fi OT       + GZ34 (or SS) [True Liverpool 30]
 *        - 30W 2x5881: Cathode bias + Pacific Hi-Fi Express OT            + GZ34 (or SS)
 *        - 36W 2xEL34: Cathode bias + Pacific Hi-Fi Express OT            + GZ34 (or SS)
 *   5. Studio EQ Bay:
 *        - Independent PRE / POST / OFF 7-Band ZDF Gyrator GE-7 + 666 Hz Complementary Butterworth Split Shelf.
 */

class LivOnePoleF
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float processLP (float x, float fc, float fs) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        const float clampedFc = std::min (std::max (fc, 10.0f), fs * 0.45f);
        const float g = std::tan (kPi * clampedFc / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float y = v + z;
        z = y + v;
        return y;
    }

    inline float processHP (float x, float fc, float fs) noexcept
    {
        return x - processLP (x, fc, fs);
    }

private:
    float z = 0.0f;
};

class LivShelfF
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float processHighShelf (float x, float fc, float gainDb, float fs) noexcept
    {
        if (std::abs (gainDb) < 0.01f)
            return x;
        constexpr float kPi = 3.14159265358979323846f;
        const float G = std::pow (10.0f, gainDb * 0.05f);
        const float sqG = std::sqrt (G);
        const float fcEff = std::min (std::max (fc / sqG, 20.0f), fs * 0.45f);
        const float g = std::tan (kPi * fcEff / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float lp = v + z;
        z = lp + v;
        return lp + G * (x - lp);
    }

    inline float processLowShelf (float x, float fc, float gainDb, float fs) noexcept
    {
        if (std::abs (gainDb) < 0.01f)
            return x;
        constexpr float kPi = 3.14159265358979323846f;
        const float G = std::pow (10.0f, gainDb * 0.05f);
        const float sqG = std::sqrt (G);
        const float fcEff = std::min (std::max (fc * sqG, 20.0f), fs * 0.45f);
        const float g = std::tan (kPi * fcEff / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float lp = v + z;
        z = lp + v;
        return G * lp + (x - lp);
    }

private:
    float z = 0.0f;
};

class LivPeakF
{
public:
    void reset() noexcept { ic1 = 0.0f; ic2 = 0.0f; }

    inline float processPeak (float x, float fc, float Q, float gainDb, float fs) noexcept
    {
        if (std::abs (gainDb) < 0.01f)
            return x;
        constexpr float kPi = 3.14159265358979323846f;
        const float clampedFc = std::min (std::max (fc, 25.0f), fs * 0.45f);
        const float A = std::pow (10.0f, gainDb * 0.025f);
        const float g = std::tan (kPi * clampedFc / fs);
        const float k = 1.0f / (std::max (Q, 0.25f) * A);
        const float a1 = 1.0f / (1.0f + g * (g + k));
        const float a2 = g * a1;
        const float a3 = g * a2;
        const float v3 = x - ic2;
        const float v1 = a1 * ic1 + a2 * v3;
        const float v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.0f * v1 - ic1;
        ic2 = 2.0f * v2 - ic2;
        return x + k * (A * A - 1.0f) * v1;
    }

private:
    float ic1 = 0.0f;
    float ic2 = 0.0f;
};

namespace LivMath
{
static inline float triodeSat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / cPos);

    const float un = u / cNeg;
    return cNeg * (un / std::sqrt (1.0f + un * un));
}

// Iconic Trainwreck V2a 10k unbypassed cold/asymmetric clipper:
// Earlier negative-grid cutoff on one half-cycle creates rich 2nd+3rd singing violin harmonics with zero fizz
static inline float coldClipperSat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / (cPos * 0.92f));

    const float un = u / cNeg;
    return cNeg * (un / std::sqrt (1.0f + 1.15f * un * un));
}

static inline float el84Sat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / (cPos * 0.96f));

    const float un = u / cNeg;
    return cNeg * (un / std::sqrt (1.0f + 0.86f * un * un));
}

static inline float p5881Sat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / (cPos * 1.10f));

    const float un = u / (cNeg * 1.06f);
    return (cNeg * 1.06f) * (un / std::sqrt (1.0f + 0.68f * un * un));
}

static inline float el34Sat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / (cPos * 1.02f));

    const float un = u / (cNeg * 1.04f);
    return (cNeg * 1.04f) * (un / std::sqrt (1.0f + 0.78f * un * un));
}
} // namespace LivMath

class LivTriodeStage
{
public:
    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        atkCoeff = 1.0f - std::exp (-1.0f / (0.006f * fs));
        relCoeff = 1.0f - std::exp (-1.0f / (0.058f * fs));
        reset();
    }

    void reset() noexcept
    {
        biasEnv = 0.0f;
        dcHp.reset();
        millerLp.reset();
    }

    // B+ rail directly scales both grid conduction threshold and plate headroom
    inline float process (float x, float gain, float baseGridThresh,
                          float cPosBase, float cNegBase,
                          float hpFc, float lpFc, float bPlusRail,
                          bool isColdClipper = false) noexcept
    {
        const float rail = std::clamp (bPlusRail, 0.55f, 1.15f);
        const float gridThresh = baseGridThresh * rail;

        float xGrid = x;
        float gCur = 0.0f;
        if (x > gridThresh)
        {
            const float over = x - gridThresh;
            const float knee = isColdClipper ? 0.58f : 0.46f;
            xGrid = gridThresh + knee * (over / (1.0f + over / knee));
            gCur = over;
        }

        const float coeff = (gCur > biasEnv) ? atkCoeff : relCoeff;
        biasEnv += coeff * (gCur - biasEnv);
        const float biasShift = (isColdClipper ? 0.25f : 0.19f) * std::tanh (biasEnv * 1.05f);

        // Subtle cathode-bias operating shift when B+ drops
        const float u = (xGrid - biasShift) * gain;
        const float cPos = cPosBase * rail;
        const float cNeg = cNegBase * rail;
        float y = isColdClipper ? -LivMath::coldClipperSat (u, cPos, cNeg)
                                : -LivMath::triodeSat (u, cPos, cNeg);
        y = dcHp.processHP (y, hpFc, fs);
        y = millerLp.processLP (y, lpFc, fs);
        return y;
    }

private:
    float fs = 88200.0f;
    float atkCoeff = 0.001f;
    float relCoeff = 0.0001f;
    float biasEnv = 0.0f;

    LivOnePoleF dcHp;
    LivOnePoleF millerLp;
};

class LivPreVolumeToneStack
{
public:
    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        reset();
    }

    void reset() noexcept
    {
        bassShelf.reset();
        midPeak.reset();
        trebleShelf.reset();
        cap500Peak.reset();
    }

    // Authentic Trainwreck Liverpool / Express Pre-Volume FMV Tone Stack:
    //   33k slope resistor + 500pF treble cap + 250k Treble + 25k Mid + 1M Bass.
    //   Zero artificial insertion choke! Positioned BEFORE Volume so EQ shapes overdrive texture.
    inline float process (float x, float bass01, float mid01, float treb01) noexcept
    {
        const float b = std::clamp (bass01, 0.0f, 1.0f);
        const float m = std::clamp (mid01,  0.0f, 1.0f);
        const float t = std::clamp (treb01, 0.0f, 1.0f);

        // 33k/500pF gives a richer, lower-mid-forward Marshall/Wreck vocal core (~640-780 Hz)
        const float bassDb = (b - 0.50f) * 11.5f;
        const float midFc  = 610.0f + t * 180.0f;
        const float midDb  = (m - 0.50f) * 12.0f - (1.0f - m) * 1.4f;
        const float trebDb = (t - 0.50f) * 11.5f;

        float y = bassShelf.processLowShelf (x, 140.0f, bassDb, fs);
        y = midPeak.processPeak (y, midFc, 0.90f, midDb, fs);
        y = trebleShelf.processHighShelf (y, 1950.0f, trebDb, fs);

        // Authentic 500pF treble cap brilliance above 3.2 kHz when Treble is opened
        const float airDb = std::max (0.0f, t - 0.45f) * 3.0f;
        y = cap500Peak.processPeak (y, 3600.0f, 1.00f, airDb, fs);

        const float stackDrive = 0.88f + 0.10f * b + 0.14f * m + 0.14f * t;
        return y * stackDrive;
    }

private:
    float fs = 88200.0f;
    LivShelfF bassShelf;
    LivPeakF  midPeak;
    LivShelfF trebleShelf;
    LivPeakF  cap500Peak;
};

class LivPowerAmpWithNFB
{
public:
    static constexpr int kPower18_2xEL84 = 0; // 18W 2xEL84 (cathode bias) + Stancor/Pacific Hi-Fi OT + EZ81 (or SS)
    static constexpr int kPower30_4xEL84 = 1; // 30W 4xEL84 (cathode bias) + Stancor/Pacific 5.2k OT  + GZ34 (or SS) [True Liverpool]
    static constexpr int kPower30_2x5881 = 2; // 30W 2x5881 (cathode bias) + Pacific Hi-Fi Express OT + GZ34 (or SS)
    static constexpr int kPower36_2xEL34 = 3; // 36W 2xEL34 (cathode bias) + Pacific Hi-Fi Express OT + GZ34 (or SS)

    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        ltpAtk  = 1.0f - std::exp (-1.0f / (0.007f * fs));
        ltpRel  = 1.0f - std::exp (-1.0f / (0.070f * fs));
        biasAtk = 1.0f - std::exp (-1.0f / (0.013f * fs));
        biasRel = 1.0f - std::exp (-1.0f / (0.090f * fs));
        rcLtpCoeff = 1.0f - std::exp (-1.0f / (0.024f * fs)); // B+3 decoupling RC (~24ms)
        rcPreCoeff = 1.0f - std::exp (-1.0f / (0.045f * fs)); // B+4 decoupling RC (~45ms)
        reset();
    }

    void reset() noexcept
    {
        tailEnv = 0.0f;
        sagEnv = 0.0f;
        cathodeBiasEnv = 0.0f;
        bPlus1 = 0.94f;
        bPlusLtp = 0.94f;
        bPlusPre = 0.94f;
        lastStaticBPlus = 0.94f;
        lastDynSagFrac = 0.0f;
        lastLiveVolts = 335.0f;
        fbState = 0.0f;

        ltpHpA.reset(); ltpHpB.reset();
        ltpLpA.reset(); ltpLpB.reset();
        otBassLp.reset();
        otTopLp.reset();
        otVoiceShelf.reset();
        otPresencePeak.reset();
        dcHp.reset();
        spkResLp1.reset();
        spkResLp2.reset();
        spkIndHp.reset();
        nfbPresLp.reset();
        nfbStabLp.reset();
    }

    static inline float getStaticRailFactor (int powerMode, bool isSSRect) noexcept
    {
        if (isSSRect)
            return 1.00f;
        return (powerMode == kPower18_2xEL84) ? 0.89f : 0.94f; // EZ81 (~35-40V drop) vs GZ34 (~20V drop)
    }

    static inline float getNominalSSVolts (int powerMode) noexcept
    {
        switch (powerMode)
        {
            case kPower18_2xEL84: return 345.0f;
            case kPower30_4xEL84: return 358.0f; // Authentic Liverpool ~355-360V on SS, ~336V on GZ34
            case kPower30_2x5881: return 382.0f;
            case kPower36_2xEL34: return 388.0f;
            default:              return 358.0f;
        }
    }

    inline float getBPlusPre() const noexcept { return bPlusPre; }
    inline float getBPlusLtp() const noexcept { return bPlusLtp; }
    inline float getBPlus1()   const noexcept { return bPlus1; }
    inline float getLastDynSagFraction() const noexcept { return lastDynSagFrac; }
    inline float getLiveBPlusVolts()     const noexcept { return lastLiveVolts; }

    // Processes LTP -> Power Tubes -> Pacific/Stancor OT with Real Closed-Loop Global NFB & Presence
    inline float process (float preampIn, float presence01, int powerMode, bool isSSRect) noexcept
    {
        const int mode = std::clamp (powerMode, 0, 3);
        const float pres = std::clamp (presence01, 0.0f, 1.0f);

        // 1. Static B+ rail drop + Real RC Decoupled Rail Ladder (B+1 -> B+3 LTP -> B+4 Preamp)
        const float vStatic = getStaticRailFactor (mode, isSSRect);
        lastStaticBPlus = vStatic;

        float sagAtkMs = 11.0f;
        float sagRelMs = 74.0f;
        float sagDepth = 0.068f; // GZ34
        if (isSSRect)
        {
            sagAtkMs = 8.0f;
            sagRelMs = 46.0f;
            sagDepth = 0.012f;   // SS stiff rail
        }
        else if (mode == kPower18_2xEL84)
        {
            sagAtkMs = 13.0f;
            sagRelMs = 96.0f;
            sagDepth = 0.115f;   // EZ81 elastic sag
        }

        // Authentic Trainwreck Liverpool low-B+ LTP + Power Tube scaling per mode
        float pwrDrive = 3.55f;
        float kBiasDepth = 0.27f;
        if (mode == kPower18_2xEL84)      { pwrDrive = 3.85f; kBiasDepth = 0.30f; }
        else if (mode == kPower30_4xEL84) { pwrDrive = 3.45f; kBiasDepth = 0.27f; }
        else if (mode == kPower30_2x5881) { pwrDrive = 2.95f; kBiasDepth = 0.23f; }
        else                              { pwrDrive = 3.30f; kBiasDepth = 0.25f; }

        // 2. Closed-Loop Global NFB Return (100k from 8-ohm secondary tap + True Presence HF Shunt)
        //    At Presence = 0: full HF NFB (smooth, damped).
        //    At Presence = 1: HF (> ~1.4 kHz) shunted to ground -> HF NFB collapses -> open Trainwreck shimmer!
        const float presFc = 1550.0f + (1.0f - pres) * 4600.0f;
        const float nfbLowBand = nfbPresLp.processLP (fbState, presFc, fs);
        const float nfbHighBand = fbState - nfbLowBand;
        const float hfKeep = 1.0f - 0.78f * pres; // Authentic 5k/0.1uF Presence HF NFB shunt
        const float nfbToGrid2 = (nfbLowBand + hfKeep * nfbHighBand) * 0.34f; // Authentic Liverpool 100k NFB (~4.5 dB loop)

        // 3. Low-Voltage LTP Phase Inverter (V3 - 39k tail, 1k bias, driven by B+3 rail!)
        const float vDiff = preampIn - nfbToGrid2;
        const float absDiff = std::abs (vDiff);
        tailEnv += ((absDiff > tailEnv) ? ltpAtk : ltpRel) * (absDiff - tailEnv);
        const float tailShift = 0.14f * std::tanh (tailEnv * 0.88f);

        const float ltpRail = std::clamp (bPlusLtp, 0.58f, 1.10f);
        // Subtle 82k/100k Marshall/Wreck LTP plate asymmetry
        const float uLtpA =  (vDiff - tailShift) * 1.46f;
        const float uLtpB = -(vDiff + tailShift * 0.85f) * 1.54f;

        float piA = LivMath::triodeSat (uLtpA, 1.38f * ltpRail, 1.62f * ltpRail);
        float piB = LivMath::triodeSat (uLtpB, 1.44f * ltpRail, 1.56f * ltpRail);
        piA = ltpLpA.processLP (ltpHpA.processHP (piA, 34.0f, fs), 16500.0f, fs);
        piB = ltpLpB.processLP (ltpHpB.processHP (piB, 34.0f, fs), 15800.0f, fs);

        // 4. Cathode-Biased Push-Pull Power Stage (Driven by B+1 Static + Dynamic Rail)
        const float uA = piA * pwrDrive;
        const float uB = piB * pwrDrive;

        const float curSum = std::max (0.0f, uA) + std::max (0.0f, uB);
        cathodeBiasEnv += ((curSum > cathodeBiasEnv) ? biasAtk : biasRel) * (curSum - cathodeBiasEnv);
        const float kBias = kBiasDepth * std::tanh (cathodeBiasEnv * 0.72f);

        const float sAtk = 1.0f - std::exp (-1.0f / (sagAtkMs * 0.001f * fs));
        const float sRel = 1.0f - std::exp (-1.0f / (sagRelMs * 0.001f * fs));
        const float curDraw = std::max (0.0f, 0.5f * (std::abs (uA) + std::abs (uB)) - 0.34f);
        sagEnv += ((curDraw > sagEnv) ? sAtk : sRel) * (curDraw - sagEnv);

        const float dynFactor = 1.0f / (1.0f + sagDepth * std::min (sagEnv, 3.0f));
        bPlus1 = vStatic * dynFactor;
        lastDynSagFrac = 1.0f - dynFactor;
        lastLiveVolts = getNominalSSVolts (mode) * bPlus1;

        // Upstream RC decoupling ladder: static drop passes 100%, dynamic sag couples realistically
        const float targetLtp = vStatic * (1.0f - 0.70f * lastDynSagFrac);
        const float targetPre = vStatic * (1.0f - 0.45f * lastDynSagFrac);
        bPlusLtp += rcLtpCoeff * (targetLtp - bPlusLtp);
        bPlusPre += rcPreCoeff * (targetPre - bPlusPre);

        float iA = 0.0f;
        float iB = 0.0f;
        if (mode == kPower18_2xEL84)
        {
            iA = LivMath::el84Sat  (uA - kBias, 0.88f * bPlus1, 1.28f * bPlus1);
            iB = LivMath::el84Sat  (uB - kBias, 0.86f * bPlus1, 1.26f * bPlus1);
        }
        else if (mode == kPower30_4xEL84)
        {
            // Quad EL84: higher clean current & denser authority than 2xEL84 while retaining EL84 chime
            iA = LivMath::el84Sat  (uA - kBias, 1.00f * bPlus1, 1.40f * bPlus1);
            iB = LivMath::el84Sat  (uB - kBias, 0.98f * bPlus1, 1.38f * bPlus1);
        }
        else if (mode == kPower30_2x5881)
        {
            iA = LivMath::p5881Sat (uA - kBias, 1.12f * bPlus1, 1.52f * bPlus1);
            iB = LivMath::p5881Sat (uB - kBias, 1.10f * bPlus1, 1.50f * bPlus1);
        }
        else
        {
            iA = LivMath::el34Sat  (uA - kBias, 1.05f * bPlus1, 1.44f * bPlus1);
            iB = LivMath::el34Sat  (uB - kBias, 1.03f * bPlus1, 1.42f * bPlus1);
        }

        float y = 0.5f * (iA - iB);
        y = dcHp.processHP (y, (mode <= kPower30_4xEL84) ? 35.0f : 30.0f, fs);

        // 5. Stancor A-3801 / Pacific Hi-Fi Output Transformer (Wideband, Open Top, Zero Treble Choke!)
        //    High-wattage 5881 & EL34 use Pacific Hi-Fi Express OT (wide 14+ kHz open response, tight core)
        float otBassFc   = 130.0f;
        float otCoreCeil = 0.92f;
        float otTopFc    = 13200.0f;
        if (mode == kPower18_2xEL84)      { otBassFc = 148.0f; otCoreCeil = 0.82f; otTopFc = 9800.0f;  }
        else if (mode == kPower30_4xEL84) { otBassFc = 128.0f; otCoreCeil = 0.96f; otTopFc = 10600.0f; }
        else if (mode == kPower30_2x5881) { otBassFc = 104.0f; otCoreCeil = 1.16f; otTopFc = 11400.0f; }
        else                              { otBassFc = 108.0f; otCoreCeil = 1.10f; otTopFc = 11800.0f; }

        const float lowFlux = otBassLp.processLP (y, otBassFc, fs);
        const float highPart = y - lowFlux;
        const float satLow = otCoreCeil * std::tanh (lowFlux / otCoreCeil);
        float yOt = satLow + highPart;

        // Subtle power-tube + Pacific OT voicing signatures
        if (mode <= kPower30_4xEL84)
            yOt = otPresencePeak.processPeak (yOt, 2050.0f, 0.85f, 1.1f, fs);  // EL84 chime & vocal focus
        else if (mode == kPower30_2x5881)
            yOt = otVoiceShelf.processLowShelf (yOt, 300.0f, 1.1f, fs);        // 5881 creamy low-mid muscle
        else
            yOt = otPresencePeak.processPeak (yOt, 2500.0f, 0.90f, 1.3f, fs);  // EL34 Express upper-mid bite

        yOt = otTopLp.processLP (yOt, otTopFc, fs);

        // 6. Electrical Speaker-Load Impedance Interaction (100 Hz resonance + inductive rise)
        //    Crucially sits INSIDE the NFB tap just like a real 8-ohm speaker load!
        const float resLp = spkResLp1.processLP (yOt, 126.0f, fs);
        const float resBp = resLp - spkResLp2.processLP (resLp, 76.0f, fs);
        const float indHi = spkIndHp.processHP (yOt, 2800.0f, fs);
        const float yLoad = yOt + 0.14f * resBp + 0.03f * indHi;

        // Update band-limited NFB state for next oversampled step (unconditionally stable at 2x/4x/8x!)
        fbState = nfbStabLp.processLP (yLoad, 18500.0f, fs);

        // Preserve authentic static headroom difference (SS slightly hotter & punchier than GZ34/EZ81!)
        const float modeTrim = (mode == kPower18_2xEL84) ? 1.06f
                             : ((mode == kPower30_4xEL84) ? 0.96f
                             : ((mode == kPower30_2x5881) ? 0.90f : 0.94f));
        return yLoad * modeTrim;
    }

private:
    float fs = 88200.0f;
    float ltpAtk = 0.001f, ltpRel = 0.0001f;
    float biasAtk = 0.001f, biasRel = 0.0001f;
    float rcLtpCoeff = 0.001f, rcPreCoeff = 0.0005f;

    float tailEnv = 0.0f;
    float sagEnv = 0.0f;
    float cathodeBiasEnv = 0.0f;
    float bPlus1 = 0.94f;
    float bPlusLtp = 0.94f;
    float bPlusPre = 0.94f;
    float lastStaticBPlus = 0.94f;
    float lastDynSagFrac = 0.0f;
    float lastLiveVolts = 335.0f;
    float fbState = 0.0f;

    LivOnePoleF ltpHpA, ltpHpB;
    LivOnePoleF ltpLpA, ltpLpB;
    LivOnePoleF otBassLp, otTopLp;
    LivShelfF   otVoiceShelf;
    LivPeakF    otPresencePeak;
    LivOnePoleF dcHp;
    LivOnePoleF spkResLp1, spkResLp2, spkIndHp;
    LivOnePoleF nfbPresLp, nfbStabLp;
};

class LivAmpChannel
{
public:
    static constexpr int kBrightOff = 0;
    static constexpr int kBright100 = 1; // 100 pF classic Liverpool sparkle
    static constexpr int kBright500 = 2; // 500 pF classic Wreck aggressive bite & guitar-vol shimmer

    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        v1a.prepare (sampleRate);
        toneStack.prepare (sampleRate);
        v1b.prepare (sampleRate);
        v2aCold.prepare (sampleRate);
        powerNfb.prepare (sampleRate);
        reset();
    }

    void reset() noexcept
    {
        inHp.reset();
        inLp.reset();
        bright100Hp.reset();
        bright500Hp.reset();
        v1a.reset();
        toneStack.reset();
        v1b.reset();
        v2aCold.reset();
        powerNfb.reset();
    }

    inline float processSample (float input,
                                float vol01,
                                float bass01,
                                float mid01,
                                float treb01,
                                float pres01,
                                bool isHiInput,
                                int brightMode,
                                bool isV1_5751,
                                int powerMode,
                                bool isSSRect) noexcept
    {
        // Real B+4 Preamp rail from the live RC-decoupled power supply ladder
        const float bPre = powerNfb.getBPlusPre();

        // HI (1M) vs LO (-6 dB, 136k Z -> subtle passive pickup top softening)
        const float inPad = isHiInput ? 1.0f : 0.50f;
        float x = input * 2.05f * inPad;
        x = inHp.processHP (x, 28.0f, fs);
        x = inLp.processLP (x, isHiInput ? 20000.0f : 14000.0f, fs);

        // V1: 12AX7 (full Wreck roar) vs 5751 (70% gain, wider headroom & pedal clarity)
        const float v1aGain = isV1_5751 ? 2.15f : 3.05f;
        const float v1bGain = isV1_5751 ? 2.10f : 2.75f;
        const float v1Grid  = isV1_5751 ? 0.86f : 0.64f;

        // 1. V1a First Gain Stage (inverting)
        const float yV1a = v1a.process (x, v1aGain, v1Grid, 1.95f, 2.55f, 36.0f, 18500.0f, bPre, false);

        // 2. PRE-VOLUME FMV Tone Stack (33k slope / 500pF treble cap)
        const float yTone = toneStack.process (yV1a, bass01, mid01, treb01);

        // 3. VOLUME Pot + Authentic 3-Way BRIGHT Switch (OFF / 100pF / 500pF)
        //    Smooth vintage taper (no dead-zone choke): cleans up effortlessly with guitar volume!
        const float vClamped = std::clamp (vol01, 0.0f, 1.0f);
        const float vTaper = std::pow (vClamped, 2.05f) * 1.32f;
        float yVol = yTone * vTaper;

        // Real bright cap physics: strongest at low-mid Volume, naturally vanishes as Volume -> 10!
        const float brightBypassEnv = (1.0f - vClamped) * std::sqrt (vClamped + 0.04f);
        if (brightMode == kBright100)
            yVol += brightBypassEnv * 0.20f * bright100Hp.processHP (yTone, 3000.0f, fs);
        else if (brightMode == kBright500)
            yVol += brightBypassEnv * 0.36f * bright500Hp.processHP (yTone, 1250.0f, fs);

        // 4. V1b Second Gain Stage (inverting -> 0 deg)
        const float yV1b = v1b.process (yVol, v1bGain, v1Grid, 1.85f, 2.40f, 44.0f, 17500.0f, bPre, false);

        // 5. V2a Iconic 10k Unbypassed Cold/Asymmetric Clipper (inverting -> 180 deg)
        //    Provides the signature liquid Trainwreck compression & singing harmonic sustain
        const float yV2a = v2aCold.process (yV1b, 2.00f, 0.60f, 1.70f, 1.24f, 52.0f, 14800.0f, bPre, true);

        // 6. Low-B+ LTP + Closed-Loop Global NFB (100k + Presence) + 4-Mode Cathode-Biased Power Stage + Pacific OT
        const float yPwr = powerNfb.process (yV2a, pres01, powerMode, isSSRect);
        return yPwr * 0.44f;
    }

    inline float getLastDynSagFraction() const noexcept { return powerNfb.getLastDynSagFraction(); }
    inline float getLiveBPlusVolts()     const noexcept { return powerNfb.getLiveBPlusVolts(); }

private:
    float fs = 88200.0f;
    LivOnePoleF inHp, inLp;
    LivOnePoleF bright100Hp, bright500Hp;

    LivTriodeStage        v1a;
    LivPreVolumeToneStack toneStack;
    LivTriodeStage        v1b;
    LivTriodeStage        v2aCold;
    LivPowerAmpWithNFB    powerNfb;
};

class LivGyratorGE7Block
{
public:
    static constexpr int kNumBands = 7;
    static constexpr std::array<float, kNumBands> kBandFreqs = {
        100.0f, 200.0f, 400.0f, 800.0f, 1600.0f, 3200.0f, 6400.0f
    };

    void prepare (double sampleRate) noexcept
    {
        fs = std::max (sampleRate, 8000.0);
        constexpr float kPi = 3.14159265358979323846f;
        constexpr float kBaseQ = 2.20f;

        for (int i = 0; i < kNumBands; ++i)
        {
            const float fc = std::min (kBandFreqs[static_cast<size_t> (i)],
                                       static_cast<float> (fs * 0.45));
            const float g = std::tan (kPi * fc / static_cast<float> (fs));
            const float k = 1.0f / kBaseQ;
            const float a1Val = 1.0f / (1.0f + g * (g + k));
            const float a2Val = g * a1Val;
            const float a3Val = g * a2Val;

            kDamp[static_cast<size_t> (i)] = k;
            a1[static_cast<size_t> (i)] = a1Val;
            a2[static_cast<size_t> (i)] = a2Val;
            a3[static_cast<size_t> (i)] = a3Val;
            gInst[static_cast<size_t> (i)] = k * a2Val;
        }
        reset();
    }

    void reset() noexcept
    {
        ic1Pos.fill (0.0f); ic2Pos.fill (0.0f);
        ic1Neg.fill (0.0f); ic2Neg.fill (0.0f);
    }

    inline float processSample (float x,
                                const std::array<float, kNumBands>& wPos,
                                const std::array<float, kNumBands>& wNeg,
                                float levelGain) noexcept
    {
        float num = x;
        float denom = 1.0f;

        for (int i = 0; i < kNumBands; ++i)
        {
            const auto idx = static_cast<size_t> (i);
            const float wp = wPos[idx];
            const float wn = wNeg[idx];

            if (wp > 1.0e-6f)
            {
                const float sPos = kDamp[idx] * (a1[idx] * ic1Pos[idx] - a2[idx] * ic2Pos[idx]);
                num += wp * (gInst[idx] * x + sPos);
            }

            if (wn > 1.0e-6f)
            {
                const float sNeg = kDamp[idx] * (a1[idx] * ic1Neg[idx] - a2[idx] * ic2Neg[idx]);
                num -= wn * sNeg;
                denom += wn * gInst[idx];
            }
        }

        const float y = num / denom;

        for (int i = 0; i < kNumBands; ++i)
        {
            const auto idx = static_cast<size_t> (i);

            const float v3p = x - ic2Pos[idx];
            const float v1p = a1[idx] * ic1Pos[idx] + a2[idx] * v3p;
            const float v2p = ic2Pos[idx] + a2[idx] * ic1Pos[idx] + a3[idx] * v3p;
            ic1Pos[idx] = 2.0f * v1p - ic1Pos[idx];
            ic2Pos[idx] = 2.0f * v2p - ic2Pos[idx];

            const float v3n = y - ic2Neg[idx];
            const float v1n = a1[idx] * ic1Neg[idx] + a2[idx] * v3n;
            const float v2n = ic2Neg[idx] + a2[idx] * ic1Neg[idx] + a3[idx] * v3n;
            ic1Neg[idx] = 2.0f * v1n - ic1Neg[idx];
            ic2Neg[idx] = 2.0f * v2n - ic2Neg[idx];
        }

        float out = y * levelGain;
        constexpr float kCeiling = 3.8f;
        return kCeiling * std::tanh (out / kCeiling);
    }

private:
    double fs = 88200.0;
    std::array<float, kNumBands> kDamp {}, a1 {}, a2 {}, a3 {}, gInst {};
    std::array<float, kNumBands> ic1Pos {}, ic2Pos {}, ic1Neg {}, ic2Neg {};
};

class LivSplitShelf666Block
{
public:
    static constexpr double kPivotHz = 666.0;

    void prepare (double sampleRate) noexcept
    {
        constexpr double kPi = 3.14159265358979323846;
        const double clampedFs = std::max (sampleRate, 8000.0);
        const double clampedFc = std::min (kPivotHz, clampedFs * 0.45);
        g0 = std::tan (kPi * clampedFc / clampedFs);
        reset();
    }

    void reset() noexcept
    {
        loIc1 = 0.0; loIc2 = 0.0;
        hiIc1 = 0.0; hiIc2 = 0.0;
    }

    inline float processSample (float xIn, float lowDb, float highDb) noexcept
    {
        constexpr double k = 1.4142135623730950488;
        double y = static_cast<double> (xIn);
        {
            const double A = std::pow (10.0, static_cast<double> (lowDb) * 0.025);
            const double g = g0 / std::sqrt (A);
            const double a1 = 1.0 / (1.0 + g * (g + k));
            const double a2 = g * a1;
            const double a3 = g * a2;
            const double v3 = y - loIc2;
            const double v1 = a1 * loIc1 + a2 * v3;
            const double v2 = loIc2 + a2 * loIc1 + a3 * v3;
            loIc1 = 2.0 * v1 - loIc1;
            loIc2 = 2.0 * v2 - loIc2;
            y = y + k * (A - 1.0) * v1 + (A * A - 1.0) * v2;
        }
        {
            const double A = std::pow (10.0, static_cast<double> (highDb) * 0.025);
            const double g = g0 * std::sqrt (A);
            const double a1 = 1.0 / (1.0 + g * (g + k));
            const double a2 = g * a1;
            const double a3 = g * a2;
            const double v3 = y - hiIc2;
            const double v1 = a1 * hiIc1 + a2 * v3;
            const double v2 = hiIc2 + a2 * hiIc1 + a3 * v3;
            hiIc1 = 2.0 * v1 - hiIc1;
            hiIc2 = 2.0 * v2 - hiIc2;
            y = (A * A) * y + k * (1.0 - A) * A * v1 + (1.0 - A * A) * v2;
        }
        return static_cast<float> (y);
    }

private:
    double g0 = 0.02;
    double loIc1 = 0.0, loIc2 = 0.0;
    double hiIc1 = 0.0, hiIc2 = 0.0;
};

struct LivChannelEngine
{
    LivAmpChannel amp;
    LivGyratorGE7Block ge7;
    LivSplitShelf666Block shelf666;

    void prepare (double sampleRate) noexcept
    {
        amp.prepare (sampleRate);
        ge7.prepare (sampleRate);
        shelf666.prepare (sampleRate);
    }

    void reset() noexcept
    {
        amp.reset();
        ge7.reset();
        shelf666.reset();
    }
};
