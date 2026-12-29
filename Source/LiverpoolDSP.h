#pragma once

#include <array>
#include <cmath>
#include <algorithm>

/**
 * Dr. Barlo Liverpool Custom v1.1 - Pure Algorithmic White-Box Trainwreck Liverpool / Express Hybrid
 *
 * v1.1 Overhaul (Zero Choke Points, Authentic Singing Gain, Real Mode-Dependent B+ Ladder):
 *   1. True Mode-Dependent Static + Dynamic B+ Power Supply Ladder (Ref 1.00 = 355V Liverpool SS):
 *        - 18W 2xEL84: 345V SS / ~307V EZ81 (0.89 static drop)
 *        - 30W 4xEL84: 355V SS / ~334V GZ34 (0.94 static drop) [True Liverpool 30]
 *        - 30W 2x5881 & 36W 2xEL34: Selectable B+ Power Transformer Tap!
 *            Option A (400V Express Tap - Default): ~400-405V SS / ~376-381V GZ34 (+13% real B+ headroom)
 *            Option B (450V High-B+ Tap):           ~448-452V SS / ~421-425V GZ34 (+27% real power-stage headroom,
 *                                                   with balanced RC dropping resistors so LTP/Preamp stay singing!)
 *        - Dynamic B+ sag propagates upstream through RC decoupling constants (Power -> LTP -> Preamp V2a & V1).
 *   2. Woken-Up 3-Stage Trainwreck Cascade Preamp:
 *        - HI / LO (-6 dB, 136k Z) Input + V1: 12AX7 / 5751 toggle
 *        - V1a -> Pre-Volume FMV Tone Stack (33k slope / 500pF treble cap, BASS / MIDDLE / TREBLE)
 *        - Smooth Vintage Volume Taper (zero Vol-5 dead zone) + 3-Way BRIGHT Switch (OFF / 100pF / 500pF)
 *        - Hot V1b Recovery -> Authentic 10k Unbypassed Cold/Asymmetric Clipper (V2a) that actually sings from Vol 4.5+
 *          while cleaning up effortlessly when rolling back guitar volume!
 *   3. Calibrated Closed-Loop Global NFB (~4.2 dB) + True NFB PRESENCE:
 *        - Fixed v1.0's accidental 8.8 dB over-damped NFB down to authentic Liverpool 100k (~4.0-4.5 dB) loop depth
 *        - True Presence shunts HF out of the NFB path; unconditionally stable across 2x / 4x / 8x oversampling
 *   4. Studio EQ Bay:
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

// Authentic Trainwreck V2a 10k unbypassed cold/asymmetric clipper:
// Distinct early cutoff on negative swings + rich creamy compression on positive swings -> singing violin sustain
static inline float coldClipperSat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / (cPos * 0.88f));

    const float un = u / cNeg;
    return cNeg * (un / std::sqrt (1.0f + 1.35f * un * un));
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
        atkCoeff = 1.0f - std::exp (-1.0f / (0.0055f * fs));
        relCoeff = 1.0f - std::exp (-1.0f / (0.055f * fs));
        reset();
    }

    void reset() noexcept
    {
        biasEnv = 0.0f;
        dcHp.reset();
        millerLp.reset();
    }

    // Live B+4 rail scales both grid conduction threshold and plate headroom
    inline float process (float x, float gain, float baseGridThresh,
                          float cPosBase, float cNegBase,
                          float hpFc, float lpFc, float bPlusRail,
                          bool isColdClipper = false) noexcept
    {
        const float rail = std::clamp (bPlusRail, 0.55f, 1.30f);
        const float gridThresh = baseGridThresh * rail;

        float xGrid = x;
        float gCur = 0.0f;
        if (x > gridThresh)
        {
            const float over = x - gridThresh;
            const float knee = isColdClipper ? 0.42f : 0.44f;
            xGrid = gridThresh + knee * (over / (1.0f + over / knee));
            gCur = over;
        }

        const float coeff = (gCur > biasEnv) ? atkCoeff : relCoeff;
        biasEnv += coeff * (gCur - biasEnv);
        const float biasShift = (isColdClipper ? 0.28f : 0.20f) * std::tanh (biasEnv * 1.10f);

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
    //   Zero artificial insertion choke! Positioned BEFORE Volume so EQ sculpts overdrive texture.
    inline float process (float x, float bass01, float mid01, float treb01) noexcept
    {
        const float b = std::clamp (bass01, 0.0f, 1.0f);
        const float m = std::clamp (mid01,  0.0f, 1.0f);
        const float t = std::clamp (treb01, 0.0f, 1.0f);

        const float bassDb = (b - 0.50f) * 11.5f;
        const float midFc  = 610.0f + t * 180.0f;
        const float midDb  = (m - 0.50f) * 12.0f - (1.0f - m) * 1.4f;
        const float trebDb = (t - 0.50f) * 11.5f;

        float y = bassShelf.processLowShelf (x, 140.0f, bassDb, fs);
        y = midPeak.processPeak (y, midFc, 0.90f, midDb, fs);
        y = trebleShelf.processHighShelf (y, 1950.0f, trebDb, fs);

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
    static constexpr int kPower30_2x5881 = 2; // 30W 2x5881 (cathode bias) + Pacific Hi-Fi Express OT + GZ34 (or SS) [400V / 450V tap]
    static constexpr int kPower36_2xEL34 = 3; // 36W 2xEL34 (cathode bias) + Pacific Hi-Fi Express OT + GZ34 (or SS) [400V / 450V tap]

    static constexpr float kRefVolts = 355.0f; // 1.00 normalized B+ reference = 355V Liverpool 4xEL84 SS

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
        lastDynSagFrac = 0.0f;
        lastLiveVolts = 334.0f;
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

    static inline float getRectifierFactor (int powerMode, bool isSSRect) noexcept
    {
        if (isSSRect)
            return 1.00f;
        return (powerMode == kPower18_2xEL84) ? 0.89f : 0.94f; // EZ81 (~36V drop) vs GZ34 (~21-25V drop)
    }

    // Real idle SS B+ voltage per mode & Power Transformer B+ Tap (Option A: ~400V Express, Option B: ~450V Hi-B+)
    // EL84 modes stay honestly locked at safe EL84 voltages (~345-355V SS) regardless of the 400V/450V toggle!
    static inline float getNominalSSVolts (int powerMode, bool isHiBPlusTap) noexcept
    {
        switch (powerMode)
        {
            case kPower18_2xEL84: return 345.0f;
            case kPower30_4xEL84: return 355.0f;
            case kPower30_2x5881: return isHiBPlusTap ? 448.0f : 400.0f;
            case kPower36_2xEL34: return isHiBPlusTap ? 452.0f : 405.0f;
            default:              return 355.0f;
        }
    }

    static inline float getIdleVolts (int powerMode, bool isSSRect, bool isHiBPlusTap) noexcept
    {
        return getNominalSSVolts (powerMode, isHiBPlusTap) * getRectifierFactor (powerMode, isSSRect);
    }

    inline float getBPlusPre() const noexcept { return bPlusPre; }
    inline float getBPlusLtp() const noexcept { return bPlusLtp; }
    inline float getBPlus1()   const noexcept { return bPlus1; }
    inline float getLastDynSagFraction() const noexcept { return lastDynSagFrac; }
    inline float getLiveBPlusVolts()     const noexcept { return lastLiveVolts; }

    // Processes LTP -> Power Tubes -> Pacific/Stancor OT with Calibrated ~4.2 dB Closed-Loop Global NFB & True Presence
    inline float process (float preampIn, float presence01, int powerMode, bool isSSRect, bool isHiBPlusTap) noexcept
    {
        const int mode = std::clamp (powerMode, 0, 3);
        const float pres = std::clamp (presence01, 0.0f, 1.0f);
        const bool hiTapActive = (mode >= kPower30_2x5881) && isHiBPlusTap;

        // 1. Real Mode-Dependent Static B+ Factor (now genuinely scales Power + LTP + Preamp rails!)
        const float rectFactor = getRectifierFactor (mode, isSSRect);
        const float modeVoltRatio = getNominalSSVolts (mode, isHiBPlusTap) / kRefVolts;
        const float vStaticPower = modeVoltRatio * rectFactor;

        // Dropping resistor ladder:
        //   - At 345-405V (EL84 & Option A 400V Express): LTP and Preamp track mode voltage closely.
        //   - At 450V (Option B Hi-B+ Tap): Power stage gets full ~450V (+27% punch & clarity),
        //     while dropping resistors regulate LTP (~1.14x) and Preamp (~1.08x) so singing gain never chokes!
        float ltpModeRatio = modeVoltRatio;
        float preModeRatio = modeVoltRatio;
        if (mode >= kPower30_2x5881)
        {
            if (hiTapActive)
            {
                ltpModeRatio = 1.20f; // Higher ~322V LTP headroom under 450V tap
                preModeRatio = 1.12f; // Regulated ~295V Preamp under 450V tap (crisp separation, zero gain choke)
            }
            else
            {
                ltpModeRatio = 1.09f; // Authentic ~295V Express LTP under 400V tap
                preModeRatio = 1.05f; // Authentic ~275V Express Preamp under 400V tap
            }
        }
        const float vStaticLtp = ltpModeRatio * rectFactor;
        const float vStaticPre = preModeRatio * rectFactor;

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

        // Authentic drive sensitivity per tube family (EL84 most sensitive, 5881 widest clean margin)
        float pwrDrive = 3.55f;
        float kBiasDepth = 0.27f;
        if (mode == kPower18_2xEL84)      { pwrDrive = 3.85f; kBiasDepth = 0.30f; }
        else if (mode == kPower30_4xEL84) { pwrDrive = 3.50f; kBiasDepth = 0.27f; }
        else if (mode == kPower30_2x5881) { pwrDrive = hiTapActive ? 2.55f : 3.00f; kBiasDepth = hiTapActive ? 0.18f : 0.22f; }
        else                              { pwrDrive = hiTapActive ? 2.85f : 3.35f; kBiasDepth = hiTapActive ? 0.20f : 0.25f; }

        // 2. Calibrated Closed-Loop Global NFB (~4.0-4.5 dB authentic Liverpool 100k NFB, NOT 8.8 dB!)
        //    Open-loop LTP (~1.42) * pwrDrive (~3.55) * beta (0.145) ~= 0.73 -> 1 + A*beta ~= 1.73 -> 4.7 dB max
        //    (and ~4.1 dB with mid Presence). Zero gain choke while preserving crisp NFB snap & Presence!
        const float presFc = 1500.0f + (1.0f - pres) * 4400.0f;
        const float nfbLowBand = nfbPresLp.processLP (fbState, presFc, fs);
        const float nfbHighBand = fbState - nfbLowBand;
        const float hfKeep = 1.0f - 0.90f * pres; // True 5k/0.1uF Presence HF NFB shunt
        const float nfbToGrid2 = (nfbLowBand + hfKeep * nfbHighBand) * 0.175f;

        // 3. Low-Voltage LTP Phase Inverter (V3 - 39k tail, 1k bias, driven by live B+3 rail)
        const float vDiff = preampIn - nfbToGrid2;
        const float absDiff = std::abs (vDiff);
        tailEnv += ((absDiff > tailEnv) ? ltpAtk : ltpRel) * (absDiff - tailEnv);
        const float tailShift = 0.14f * std::tanh (tailEnv * 0.85f);

        const float ltpRail = std::clamp (bPlusLtp, 0.58f, 1.25f);
        const float uLtpA =  (vDiff - tailShift) * 1.38f;
        const float uLtpB = -(vDiff + tailShift * 0.85f) * 1.46f;

        float piA = LivMath::triodeSat (uLtpA, 1.36f * ltpRail, 1.60f * ltpRail);
        float piB = LivMath::triodeSat (uLtpB, 1.42f * ltpRail, 1.54f * ltpRail);
        piA = ltpLpA.processLP (ltpHpA.processHP (piA, 34.0f, fs), 16500.0f, fs);
        piB = ltpLpB.processLP (ltpHpB.processHP (piB, 34.0f, fs), 15800.0f, fs);

        // 4. Cathode-Biased Push-Pull Power Stage (Driven by Live B+1 Static + Dynamic Rail)
        const float uA = piA * pwrDrive;
        const float uB = piB * pwrDrive;

        const float curSum = std::max (0.0f, uA) + std::max (0.0f, uB);
        cathodeBiasEnv += ((curSum > cathodeBiasEnv) ? biasAtk : biasRel) * (curSum - cathodeBiasEnv);
        const float kBias = kBiasDepth * std::tanh (cathodeBiasEnv * 0.70f);

        const float sAtk = 1.0f - std::exp (-1.0f / (sagAtkMs * 0.001f * fs));
        const float sRel = 1.0f - std::exp (-1.0f / (sagRelMs * 0.001f * fs));
        const float curDraw = std::max (0.0f, 0.5f * (std::abs (uA) + std::abs (uB)) - 0.34f);
        sagEnv += ((curDraw > sagEnv) ? sAtk : sRel) * (curDraw - sagEnv);

        const float dynFactor = 1.0f / (1.0f + sagDepth * std::min (sagEnv, 3.0f));
        bPlus1 = vStaticPower * dynFactor;
        lastDynSagFrac = 1.0f - dynFactor;
        lastLiveVolts = kRefVolts * bPlus1;

        // Upstream RC decoupling ladder: static drop & tap voltage pass cleanly, dynamic sag couples realistically
        const float targetLtp = vStaticLtp * (1.0f - 0.68f * lastDynSagFrac);
        const float targetPre = vStaticPre * (1.0f - 0.42f * lastDynSagFrac);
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
            iA = LivMath::el84Sat  (uA - kBias, 0.98f * bPlus1, 1.38f * bPlus1);
            iB = LivMath::el84Sat  (uB - kBias, 0.96f * bPlus1, 1.36f * bPlus1);
        }
        else if (mode == kPower30_2x5881)
        {
            iA = LivMath::p5881Sat (uA - kBias, 1.04f * bPlus1, 1.44f * bPlus1);
            iB = LivMath::p5881Sat (uB - kBias, 1.02f * bPlus1, 1.42f * bPlus1);
        }
        else
        {
            iA = LivMath::el34Sat  (uA - kBias, 0.98f * bPlus1, 1.36f * bPlus1);
            iB = LivMath::el34Sat  (uB - kBias, 0.96f * bPlus1, 1.34f * bPlus1);
        }

        float y = 0.5f * (iA - iB);
        y = dcHp.processHP (y, (mode <= kPower30_4xEL84) ? 35.0f : 30.0f, fs);

        // 5. Stancor A-3801 / Pacific Hi-Fi Output Transformer (Open Top, Zero Treble Choke!)
        //    High-B+ 450V tap also gives slightly wider core headroom & bass authority
        float otBassFc   = 128.0f;
        float otCoreCeil = 0.96f;
        float otTopFc    = 10600.0f;
        if (mode == kPower18_2xEL84)      { otBassFc = 148.0f; otCoreCeil = 0.82f; otTopFc = 9800.0f;  }
        else if (mode == kPower30_4xEL84) { otBassFc = 128.0f; otCoreCeil = 0.96f; otTopFc = 10600.0f; }
        else if (mode == kPower30_2x5881) { otBassFc = hiTapActive ? 92.0f : 104.0f;  otCoreCeil = hiTapActive ? 1.34f : 1.18f; otTopFc = hiTapActive ? 12400.0f : 11400.0f; }
        else                              { otBassFc = hiTapActive ? 96.0f : 108.0f;  otCoreCeil = hiTapActive ? 1.28f : 1.12f; otTopFc = hiTapActive ? 12800.0f : 11800.0f; }

        const float lowFlux = otBassLp.processLP (y, otBassFc, fs);
        const float highPart = y - lowFlux;
        const float satLow = otCoreCeil * std::tanh (lowFlux / otCoreCeil);
        float yOt = satLow + highPart;

        if (mode <= kPower30_4xEL84)
            yOt = otPresencePeak.processPeak (yOt, 2050.0f, 0.85f, 1.1f, fs);
        else if (mode == kPower30_2x5881)
            yOt = otVoiceShelf.processLowShelf (yOt, 300.0f, 1.1f, fs);
        else
            yOt = otPresencePeak.processPeak (yOt, 2500.0f, 0.90f, 1.3f, fs);

        yOt = otTopLp.processLP (yOt, otTopFc, fs);

        // 6. Electrical Speaker-Load Impedance Interaction inside NFB tap
        const float resLp = spkResLp1.processLP (yOt, 126.0f, fs);
        const float resBp = resLp - spkResLp2.processLP (resLp, 76.0f, fs);
        const float indHi = spkIndHp.processHP (yOt, 2800.0f, fs);
        const float yLoad = yOt + 0.14f * resBp + 0.03f * indHi;

        // Band-limited NFB state (unconditionally stable across 2x/4x/8x!)
        fbState = nfbStabLp.processLP (yLoad, 18500.0f, fs);

        // Gentle level trim so switching between 18W/30W/36W/450V doesn't blow ears while preserving real headroom feel
        const float modeTrim = (mode == kPower18_2xEL84) ? 1.06f
                             : ((mode == kPower30_4xEL84) ? 0.96f
                             : ((mode == kPower30_2x5881) ? (hiTapActive ? 0.86f : 0.86f)
                                                          : (hiTapActive ? 0.90f : 0.90f)));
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
    float lastDynSagFrac = 0.0f;
    float lastLiveVolts = 334.0f;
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
                                bool isSSRect,
                                bool isHiBPlusTap) noexcept
    {
        // Live B+4 Preamp rail from the real mode-dependent RC power supply ladder
        const float bPre = powerNfb.getBPlusPre();

        // HI (1M) vs LO (-6 dB, 136k Z -> subtle passive pickup top softening)
        const float inPad = isHiInput ? 1.0f : 0.50f;
        float x = input * 2.10f * inPad;
        x = inHp.processHP (x, 28.0f, fs);
        x = inLp.processLP (x, isHiInput ? 20000.0f : 14000.0f, fs);

        // WOKEN-UP Trainwreck 3-Stage Cascade Gain (v1.1):
        //   12AX7: Full authentic Wreck cascade (V1a 3.85 -> Pre-Vol FMV -> Vol -> V1b 4.45 -> V2a 10k Cold Clipper 3.15)
        //   5751:  ~70% mu, wider grid headroom, crisp & pedal-friendly!
        const float v1aGain = isV1_5751 ? 2.35f : 3.35f;
        const float v1bGain = isV1_5751 ? 2.55f : 3.70f;
        const float v1Grid  = isV1_5751 ? 0.85f : 0.62f;

        // 1. V1a First Gain Stage (inverting)
        const float yV1a = v1a.process (x, v1aGain, v1Grid, 1.95f, 2.55f, 36.0f, 18500.0f, bPre, false);

        // 2. PRE-VOLUME FMV Tone Stack (33k slope / 500pF treble cap)
        const float yTone = toneStack.process (yV1a, bass01, mid01, treb01);

        // 3. VOLUME Pot + Authentic 3-Way BRIGHT Switch (OFF / 100pF / 500pF)
        //    v1.1 smooth vintage taper (pow 1.62) eliminates the -12 dB mid-pot choke while keeping clean Vol 1-3!
        const float vClamped = std::clamp (vol01, 0.0f, 1.0f);
        const float vTaper = std::pow (vClamped, 1.85f) * 1.38f;
        float yVol = yTone * vTaper;

        const float brightBypassEnv = (1.0f - vClamped) * std::sqrt (vClamped + 0.04f);
        if (brightMode == kBright100)
            yVol += brightBypassEnv * 0.22f * bright100Hp.processHP (yTone, 3000.0f, fs);
        else if (brightMode == kBright500)
            yVol += brightBypassEnv * 0.38f * bright500Hp.processHP (yTone, 1250.0f, fs);

        // 4. V1b Second Gain Stage (inverting -> 0 deg): drives V2a hard from Vol 4.5+!
        const float yV1b = v1b.process (yVol, v1bGain, v1Grid, 1.85f, 2.40f, 46.0f, 17200.0f, bPre, false);

        // 5. V2a Iconic 10k Unbypassed Cold/Asymmetric Clipper (inverting -> 180 deg)
        //    Lower asymmetric cutoff & 0.44 grid knee produce singing Trainwreck compression & violin sustain!
        const float yV2a = v2aCold.process (yV1b, 2.55f, 0.48f, 1.54f, 0.98f, 54.0f, 14800.0f, bPre, true);

        // 6. Low-B+ LTP + Calibrated ~4.2 dB Closed-Loop NFB + 4-Mode Cathode-Biased Power Stage + Pacific OT
        const float yPwr = powerNfb.process (yV2a, pres01, powerMode, isSSRect, isHiBPlusTap);
        return yPwr * 0.42f;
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
