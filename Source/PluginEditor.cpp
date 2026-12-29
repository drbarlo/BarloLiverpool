#include "PluginEditor.h"

void WreckLookAndFeel::drawRotarySlider (juce::Graphics& g,
                                         int x, int y, int width, int height,
                                         float sliderPosProportional,
                                         float rotaryStartAngle,
                                         float rotaryEndAngle,
                                         juce::Slider& slider)
{
    const bool isDimmed = ! slider.isEnabled();
    const float alpha = isDimmed ? 0.38f : 1.0f;

    const float boundsSize = static_cast<float> (std::min (width, height));
    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float cy = static_cast<float> (y) + static_cast<float> (height) * 0.5f;
    const float radius = boundsSize * 0.34f;
    const float angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

    const int numTicks = 10;
    const float tickInner = radius + 4.5f;
    const float tickOuter = radius + 8.5f;
    for (int i = 0; i <= numTicks; ++i)
    {
        const float frac = static_cast<float> (i) / static_cast<float> (numTicks);
        const float a = rotaryStartAngle + frac * (rotaryEndAngle - rotaryStartAngle) - juce::MathConstants<float>::halfPi;
        const bool major = (i == 0 || i == numTicks || i == numTicks / 2);
        g.setColour ((major ? juce::Colour (0xff151517) : juce::Colour (0xff56524b)).withAlpha (alpha));
        g.drawLine (cx + std::cos (a) * tickInner,
                    cy + std::sin (a) * tickInner,
                    cx + std::cos (a) * (major ? tickOuter + 1.8f : tickOuter),
                    cy + std::sin (a) * (major ? tickOuter + 1.8f : tickOuter),
                    major ? 1.8f : 1.0f);
    }

    g.setColour (juce::Colours::black.withAlpha (0.40f * alpha));
    g.fillEllipse (cx - radius + 1.8f, cy - radius + 3.0f, radius * 2.0f, radius * 2.0f);

    juce::ColourGradient skirtGrad (juce::Colour (0xff3c3f45).withAlpha (alpha), cx - radius * 0.4f, cy - radius * 0.6f,
                                    juce::Colour (0xff101114).withAlpha (alpha), cx + radius * 0.5f, cy + radius * 0.7f, false);
    g.setGradientFill (skirtGrad);
    g.fillEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
    g.setColour (juce::Colour (0xff585c64).withAlpha (alpha));
    g.drawEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 1.0f);

    const float capR = radius * 0.64f;
    juce::ColourGradient aluCap (juce::Colour (0xfff4f5f7).withAlpha (alpha), cx - capR * 0.5f, cy - capR * 0.6f,
                                 juce::Colour (0xff9fa4ad).withAlpha (alpha), cx + capR * 0.5f, cy + capR * 0.7f, false);
    g.setGradientFill (aluCap);
    g.fillEllipse (cx - capR, cy - capR, capR * 2.0f, capR * 2.0f);
    g.setColour (juce::Colour (0xff5e626a).withAlpha (alpha));
    g.drawEllipse (cx - capR, cy - capR, capR * 2.0f, capR * 2.0f, 0.9f);

    const float ptrAngle = angle - juce::MathConstants<float>::halfPi;
    const float cosA = std::cos (ptrAngle);
    const float sinA = std::sin (ptrAngle);
    g.setColour (juce::Colour (0xff9e1d1d).withAlpha (alpha));
    g.drawLine (cx + cosA * (capR * 0.16f), cy + sinA * (capR * 0.16f),
                cx + cosA * (radius * 0.94f), cy + sinA * (radius * 0.94f), 2.5f);
    g.setColour (juce::Colour (0xfffaf8f5).withAlpha (alpha));
    g.drawLine (cx + cosA * (capR * 0.72f), cy + sinA * (capR * 0.72f),
                cx + cosA * (radius * 0.94f), cy + sinA * (radius * 0.94f), 1.6f);
}

void WreckLookAndFeel::drawLinearSlider (juce::Graphics& g,
                                         int x, int y, int width, int height,
                                         float sliderPos,
                                         float minSliderPos,
                                         float maxSliderPos,
                                         const juce::Slider::SliderStyle style,
                                         juce::Slider& slider)
{
    juce::ignoreUnused (minSliderPos, maxSliderPos, style);

    const bool isDimmed = ! slider.isEnabled();
    const float alpha = isDimmed ? 0.35f : 1.0f;

    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float trackTop = static_cast<float> (y) - 3.0f;
    const float trackBottom = static_cast<float> (y + height) + 3.0f;

    g.setColour (juce::Colour (0xff0b0c0e).withAlpha (alpha));
    g.fillRoundedRectangle (cx - 3.0f, trackTop, 6.0f, trackBottom - trackTop, 2.5f);

    g.setColour (juce::Colour (0xff2e3238).withAlpha (alpha));
    g.drawRoundedRectangle (cx - 3.0f, trackTop, 6.0f, trackBottom - trackTop, 2.5f, 1.0f);

    const float midY = static_cast<float> (y) + static_cast<float> (height) * 0.5f;
    g.setColour (juce::Colour (0xffb8bec7).withAlpha (alpha));
    g.drawLine (cx - 12.0f, midY, cx - 5.0f, midY, 1.2f);
    g.drawLine (cx + 5.0f, midY, cx + 12.0f, midY, 1.2f);

    const float capW = 24.0f;
    const float capH = 16.0f;
    const float capX = cx - capW * 0.5f;
    const float capY = sliderPos - capH * 0.5f;

    g.setColour (juce::Colours::black.withAlpha (0.55f * alpha));
    g.fillRoundedRectangle (capX + 1.5f, capY + 2.5f, capW, capH, 2.5f);

    juce::ColourGradient capGrad (juce::Colour (0xff3c4046).withAlpha (alpha), capX, capY,
                                  juce::Colour (0xff17191c).withAlpha (alpha), capX, capY + capH, false);
    g.setGradientFill (capGrad);
    g.fillRoundedRectangle (capX, capY, capW, capH, 2.5f);

    g.setColour (juce::Colour (0xff5a6069).withAlpha (alpha));
    g.drawRoundedRectangle (capX, capY, capW, capH, 2.5f, 1.0f);

    const auto accentHex = slider.getProperties().getWithDefault ("capLineColour", juce::String ("fff4f1e6")).toString();
    g.setColour (juce::Colour::fromString (accentHex).withAlpha (alpha));
    g.fillRect (capX + 2.0f, sliderPos - 1.1f, capW - 4.0f, 2.2f);
}

BarloLiverpoolAudioProcessorEditor::BarloLiverpoolAudioProcessorEditor (BarloLiverpoolAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&lnf);
    setSize (740, 732);

    auto& apvts = audioProcessor.getAPVTS();

    configureWreckKnob (volKnob,  5.5, "");
    configureWreckKnob (trebKnob, 6.0, "");
    configureWreckKnob (midKnob,  6.0, "");
    configureWreckKnob (bassKnob, 5.0, "");
    configureWreckKnob (presKnob, 5.0, "");
    configureWreckKnob (outKnob,  0.0, " dB");

    for (auto* k : { &volKnob, &trebKnob, &midKnob, &bassKnob, &presKnob, &outKnob })
        addAndMakeVisible (*k);

    volAttach  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "volume",   volKnob);
    trebAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "treble",   trebKnob);
    midAttach  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "middle",   midKnob);
    bassAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "bass",     bassKnob);
    presAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "presence", presKnob);
    outAttach  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "outDb",    outKnob);

    const juce::Colour amberOn (0xffb56914);
    const juce::Colour blueOn  (0xff1b5e91);
    const juce::Colour redOn   (0xffa62626);
    const juce::Colour greenOn (0xff237a43);

    stylePillButton (brOffBtn, juce::Colour (0xff565b63));
    stylePillButton (br100Btn, amberOn);
    stylePillButton (br500Btn, redOn);

    auto setBright = [this] (int idx)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("brightMode"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (idx)));
        syncButtonsFromParams();
    };
    brOffBtn.onClick = [setBright]() { setBright (0); };
    br100Btn.onClick = [setBright]() { setBright (1); };
    br500Btn.onClick = [setBright]() { setBright (2); };

    stylePillButton (pwr18Btn,  amberOn);
    stylePillButton (pwr30LBtn, redOn);
    stylePillButton (pwr58Btn,  blueOn);
    stylePillButton (pwr34Btn,  juce::Colour (0xff8c2d52));

    auto setPowerMode = [this] (int idx)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("powerMode"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (idx)));
        syncButtonsFromParams();
    };
    pwr18Btn.onClick  = [setPowerMode]() { setPowerMode (0); };
    pwr30LBtn.onClick = [setPowerMode]() { setPowerMode (1); };
    pwr58Btn.onClick  = [setPowerMode]() { setPowerMode (2); };
    pwr34Btn.onClick  = [setPowerMode]() { setPowerMode (3); };

    stylePillButton (os2xBtn, amberOn);
    stylePillButton (os4xBtn, amberOn);
    stylePillButton (os8xBtn, amberOn);
    stylePillButton (autoHqBtn, greenOn);
    stylePillButton (powerBtn, redOn);

    auto setOsMode = [this] (int idx)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("osMode"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (idx)));
        syncButtonsFromParams();
    };
    os2xBtn.onClick = [setOsMode]() { setOsMode (0); };
    os4xBtn.onClick = [setOsMode]() { setOsMode (1); };
    os8xBtn.onClick = [setOsMode]() { setOsMode (2); };

    autoHqBtn.onClick = [this]()
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("autoHqRender"))
        {
            const bool next = ! (audioProcessor.getAPVTS().getRawParameterValue ("autoHqRender")->load() > 0.5f);
            param->setValueNotifyingHost (next ? 1.0f : 0.0f);
        }
        syncButtonsFromParams();
    };

    powerBtn.onClick = [this]()
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("active"))
        {
            const bool next = ! (audioProcessor.getAPVTS().getRawParameterValue ("active")->load() > 0.5f);
            param->setValueNotifyingHost (next ? 1.0f : 0.0f);
        }
        syncButtonsFromParams();
    };

    for (auto* b : { &brOffBtn, &br100Btn, &br500Btn, &pwr18Btn, &pwr30LBtn, &pwr58Btn, &pwr34Btn,
                     &os2xBtn, &os4xBtn, &os8xBtn, &autoHqBtn, &powerBtn })
        addAndMakeVisible (*b);

    stylePillButton (ge7PreBtn, greenOn);
    stylePillButton (ge7PostBtn, blueOn);
    stylePillButton (ge7OffBtn, juce::Colour (0xff565b63));
    stylePillButton (ge7FlatBtn, juce::Colour (0xff494e57));

    stylePillButton (shelfPreBtn, greenOn);
    stylePillButton (shelfPostBtn, blueOn);
    stylePillButton (shelfOffBtn, juce::Colour (0xff565b63));
    stylePillButton (shelfFlatBtn, juce::Colour (0xff494e57));

    auto setGe7Route = [this] (int r)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("ge7Route"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (r)));
        syncButtonsFromParams();
    };
    ge7PreBtn.onClick  = [setGe7Route]() { setGe7Route (BarloLiverpoolAudioProcessor::kRoutePre); };
    ge7PostBtn.onClick = [setGe7Route]() { setGe7Route (BarloLiverpoolAudioProcessor::kRoutePost); };
    ge7OffBtn.onClick  = [setGe7Route]() { setGe7Route (BarloLiverpoolAudioProcessor::kRouteOff); };
    ge7FlatBtn.onClick = [this]() { resetGe7Flat(); };

    auto setShelfRoute = [this] (int r)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("shelfRoute"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (r)));
        syncButtonsFromParams();
    };
    shelfPreBtn.onClick  = [setShelfRoute]() { setShelfRoute (BarloLiverpoolAudioProcessor::kRoutePre); };
    shelfPostBtn.onClick = [setShelfRoute]() { setShelfRoute (BarloLiverpoolAudioProcessor::kRoutePost); };
    shelfOffBtn.onClick  = [setShelfRoute]() { setShelfRoute (BarloLiverpoolAudioProcessor::kRouteOff); };
    shelfFlatBtn.onClick = [this]() { resetShelfFlat(); };

    for (auto* b : { &ge7PreBtn, &ge7PostBtn, &ge7OffBtn, &ge7FlatBtn,
                     &shelfPreBtn, &shelfPostBtn, &shelfOffBtn, &shelfFlatBtn })
        addAndMakeVisible (*b);

    const juce::Colour bandCapCol  (0xfff4f1e6);
    const juce::Colour levelCapCol (0xff56ccff);
    const juce::Colour shelfCapCol (0xffffb84d);

    for (int i = 0; i < BarloLiverpoolAudioProcessor::kNumBands; ++i)
    {
        auto& s = bandSliders[static_cast<size_t> (i)];
        configureFader (s, bandCapCol);
        addAndMakeVisible (s);
        bandAttachments[static_cast<size_t> (i)] =
            std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
                apvts, BarloLiverpoolAudioProcessor::kBandParamIDs[static_cast<size_t> (i)], s);
    }

    configureFader (ge7LevelSlider, levelCapCol);
    addAndMakeVisible (ge7LevelSlider);
    ge7LevelAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "ge7Level", ge7LevelSlider);

    configureFader (shelfLowSlider, shelfCapCol);
    addAndMakeVisible (shelfLowSlider);
    shelfLowAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "shelfLow666", shelfLowSlider);

    configureFader (shelfHighSlider, shelfCapCol);
    addAndMakeVisible (shelfHighSlider);
    shelfHighAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "shelfHigh666", shelfHighSlider);

    syncButtonsFromParams();
    startTimerHz (30);
}

BarloLiverpoolAudioProcessorEditor::~BarloLiverpoolAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void BarloLiverpoolAudioProcessorEditor::configureWreckKnob (juce::Slider& knob, double defaultVal, const juce::String& suffix)
{
    knob.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    knob.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    knob.setDoubleClickReturnValue (true, defaultVal);
    knob.setPopupDisplayEnabled (true, true, this);
    if (suffix.isNotEmpty())
        knob.setTextValueSuffix (suffix);
    knob.setRotaryParameters (juce::MathConstants<float>::pi * 1.25f,
                              juce::MathConstants<float>::pi * 2.75f,
                              true);
}

void BarloLiverpoolAudioProcessorEditor::configureFader (juce::Slider& fader, juce::Colour capColour)
{
    fader.setSliderStyle (juce::Slider::LinearVertical);
    fader.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    fader.setDoubleClickReturnValue (true, 0.0);
    fader.setPopupDisplayEnabled (true, true, this);
    fader.setTextValueSuffix (" dB");
    fader.setVelocityBasedMode (false);
    fader.getProperties().set ("capLineColour", capColour.toString());
}

void BarloLiverpoolAudioProcessorEditor::stylePillButton (juce::TextButton& btn, juce::Colour onBg, juce::Colour onText)
{
    btn.setClickingTogglesState (false);
    btn.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff24262b));
    btn.setColour (juce::TextButton::buttonOnColourId, onBg);
    btn.setColour (juce::TextButton::textColourOffId, juce::Colour (0xffc2c6ce));
    btn.setColour (juce::TextButton::textColourOnId, onText);
}

void BarloLiverpoolAudioProcessorEditor::resetGe7Flat()
{
    auto& apvts = audioProcessor.getAPVTS();
    for (int i = 0; i < BarloLiverpoolAudioProcessor::kNumBands; ++i)
    {
        if (auto* p = apvts.getParameter (BarloLiverpoolAudioProcessor::kBandParamIDs[static_cast<size_t> (i)]))
            p->setValueNotifyingHost (p->convertTo0to1 (0.0f));
    }
    if (auto* lvl = apvts.getParameter ("ge7Level"))
        lvl->setValueNotifyingHost (lvl->convertTo0to1 (0.0f));
}

void BarloLiverpoolAudioProcessorEditor::resetShelfFlat()
{
    auto& apvts = audioProcessor.getAPVTS();
    if (auto* lo = apvts.getParameter ("shelfLow666"))
        lo->setValueNotifyingHost (lo->convertTo0to1 (0.0f));
    if (auto* hi = apvts.getParameter ("shelfHigh666"))
        hi->setValueNotifyingHost (hi->convertTo0to1 (0.0f));
}

void BarloLiverpoolAudioProcessorEditor::syncButtonsFromParams()
{
    auto& apvts = audioProcessor.getAPVTS();

    isHiInput    = (apvts.getRawParameterValue ("inputHi")->load() > 0.5f);
    brightMode   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("brightMode")->load())));
    isV1_5751    = (apvts.getRawParameterValue ("v1_5751")->load() > 0.5f);
    powerMode    = juce::jlimit (0, 3, static_cast<int> (std::round (apvts.getRawParameterValue ("powerMode")->load())));
    isSSRect     = (apvts.getRawParameterValue ("rectSS")->load() > 0.5f);
    isHiBPlusTap = (apvts.getRawParameterValue ("hiBPlusTap")->load() > 0.5f);
    isActive     = (apvts.getRawParameterValue ("active")->load() > 0.5f);
    osMode       = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("osMode")->load())));
    autoHq       = (apvts.getRawParameterValue ("autoHqRender")->load() > 0.5f);
    ge7Route     = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("ge7Route")->load())));
    shelfRoute   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("shelfRoute")->load())));

    brOffBtn.setToggleState (brightMode == 0, juce::dontSendNotification);
    br100Btn.setToggleState (brightMode == 1, juce::dontSendNotification);
    br500Btn.setToggleState (brightMode == 2, juce::dontSendNotification);

    pwr18Btn.setToggleState  (powerMode == 0, juce::dontSendNotification);
    pwr30LBtn.setToggleState (powerMode == 1, juce::dontSendNotification);
    pwr58Btn.setToggleState  (powerMode == 2, juce::dontSendNotification);
    pwr34Btn.setToggleState  (powerMode == 3, juce::dontSendNotification);

    os2xBtn.setToggleState (osMode == 0, juce::dontSendNotification);
    os4xBtn.setToggleState (osMode == 1, juce::dontSendNotification);
    os8xBtn.setToggleState (osMode == 2, juce::dontSendNotification);
    autoHqBtn.setToggleState (autoHq, juce::dontSendNotification);

    powerBtn.setToggleState (isActive, juce::dontSendNotification);
    powerBtn.setButtonText  (isActive ? "ACTIVE" : "BYPASS");

    ge7PreBtn.setToggleState  (ge7Route == BarloLiverpoolAudioProcessor::kRoutePre, juce::dontSendNotification);
    ge7PostBtn.setToggleState (ge7Route == BarloLiverpoolAudioProcessor::kRoutePost, juce::dontSendNotification);
    ge7OffBtn.setToggleState  (ge7Route == BarloLiverpoolAudioProcessor::kRouteOff, juce::dontSendNotification);

    shelfPreBtn.setToggleState  (shelfRoute == BarloLiverpoolAudioProcessor::kRoutePre, juce::dontSendNotification);
    shelfPostBtn.setToggleState (shelfRoute == BarloLiverpoolAudioProcessor::kRoutePost, juce::dontSendNotification);
    shelfOffBtn.setToggleState  (shelfRoute == BarloLiverpoolAudioProcessor::kRouteOff, juce::dontSendNotification);

    const bool ge7Enabled = (ge7Route != BarloLiverpoolAudioProcessor::kRouteOff);
    for (auto& s : bandSliders)
        s.setEnabled (ge7Enabled);
    ge7LevelSlider.setEnabled (ge7Enabled);

    const bool shelfEnabled = (shelfRoute != BarloLiverpoolAudioProcessor::kRouteOff);
    shelfLowSlider.setEnabled (shelfEnabled);
    shelfHighSlider.setEnabled (shelfEnabled);

    repaint();
}

void BarloLiverpoolAudioProcessorEditor::timerCallback()
{
    auto& apvts = audioProcessor.getAPVTS();

    const bool pHi   = (apvts.getRawParameterValue ("inputHi")->load() > 0.5f);
    const int  pBr   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("brightMode")->load())));
    const bool pV1   = (apvts.getRawParameterValue ("v1_5751")->load() > 0.5f);
    const int  pPwr  = juce::jlimit (0, 3, static_cast<int> (std::round (apvts.getRawParameterValue ("powerMode")->load())));
    const bool pRect = (apvts.getRawParameterValue ("rectSS")->load() > 0.5f);
    const bool pTap  = (apvts.getRawParameterValue ("hiBPlusTap")->load() > 0.5f);
    const bool pAct  = (apvts.getRawParameterValue ("active")->load() > 0.5f);
    const int  pOs   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("osMode")->load())));
    const bool pHq   = (apvts.getRawParameterValue ("autoHqRender")->load() > 0.5f);
    const int  pG7   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("ge7Route")->load())));
    const int  pSh   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("shelfRoute")->load())));

    bool needsRepaint = false;
    if (pHi != isHiInput || pBr != brightMode || pV1 != isV1_5751 || pPwr != powerMode ||
        pRect != isSSRect || pTap != isHiBPlusTap || pAct != isActive || pOs != osMode ||
        pHq != autoHq || pG7 != ge7Route || pSh != shelfRoute)
    {
        syncButtonsFromParams();
        needsRepaint = true;
    }

    const float rawSag = audioProcessor.getCurrentSagLevel();
    const float nextSag = (rawSag > displaySag) ? (displaySag + 0.45f * (rawSag - displaySag))
                                                : (displaySag * 0.86f);
    const float rawV = audioProcessor.getLiveBPlusVolts();
    const float nextV = displayVolt + 0.35f * (rawV - displayVolt);

    if (std::abs (nextSag - displaySag) > 0.004f || std::abs (nextV - displayVolt) > 0.4f)
    {
        displaySag  = nextSag;
        displayVolt = nextV;
        needsRepaint = true;
    }

    if (needsRepaint)
        repaint();
}

void BarloLiverpoolAudioProcessorEditor::mouseDown (const juce::MouseEvent& e)
{
    auto& apvts = audioProcessor.getAPVTS();
    const auto pos = e.getPosition();

    auto flipBoolParam = [&] (const char* paramId)
    {
        if (auto* p = apvts.getParameter (paramId))
        {
            const bool next = ! (apvts.getRawParameterValue (paramId)->load() > 0.5f);
            p->setValueNotifyingHost (next ? 1.0f : 0.0f);
            syncButtonsFromParams();
        }
    };

    if (inputToggleBounds.contains (pos))
        flipBoolParam ("inputHi");
    else if (v1ToggleBounds.contains (pos))
        flipBoolParam ("v1_5751");
    else if (rectToggleBounds.contains (pos))
        flipBoolParam ("rectSS");
    else if (bPlusTapToggleBounds.contains (pos) && powerMode >= 2) // Honest hardware guard: active on 5881 & EL34 only!
        flipBoolParam ("hiBPlusTap");
}

void BarloLiverpoolAudioProcessorEditor::drawMiniToggle (juce::Graphics& g,
                                                         juce::Rectangle<int> area,
                                                         const juce::String& topLabel,
                                                         const juce::String& bottomLabel,
                                                         bool isBottomSelected,
                                                         juce::Colour activeCol,
                                                         bool isEnabledToggle)
{
    const float alpha = isEnabledToggle ? 1.0f : 0.34f;
    const auto f = area.toFloat();
    const float cx = f.getCentreX();
    const float cy = f.getCentreY();

    g.setFont (juce::Font (juce::FontOptions (9.8f, juce::Font::bold)));
    g.setColour ((! isBottomSelected ? activeCol : juce::Colour (0xff6e6a62)).withAlpha (alpha));
    g.drawText (topLabel, area.getX(), area.getY() + 1, area.getWidth(), 15, juce::Justification::centred);

    g.setColour ((isBottomSelected ? activeCol : juce::Colour (0xff6e6a62)).withAlpha (alpha));
    g.drawText (bottomLabel, area.getX(), area.getBottom() - 16, area.getWidth(), 15, juce::Justification::centred);

    g.setColour (juce::Colours::black.withAlpha (0.36f * alpha));
    g.fillEllipse (cx - 10.5f, cy - 9.0f, 21.0f, 21.0f);

    juce::ColourGradient nutGrad (juce::Colour (0xfff4f5f7).withAlpha (alpha), cx - 8.0f, cy - 8.0f,
                                  juce::Colour (0xff6f757d).withAlpha (alpha), cx + 8.0f, cy + 8.0f, false);
    g.setGradientFill (nutGrad);
    g.fillEllipse (cx - 10.0f, cy - 10.0f, 20.0f, 20.0f);

    g.setColour (juce::Colour (0xff1a1d22).withAlpha (alpha));
    g.fillEllipse (cx - 5.5f, cy - 5.5f, 11.0f, 11.0f);

    const float tipY = isBottomSelected ? (cy + 10.0f) : (cy - 10.0f);
    juce::ColourGradient batGrad (juce::Colour (0xfffcfdfd).withAlpha (alpha), cx - 3.0f, cy,
                                  juce::Colour (0xff788088).withAlpha (alpha), cx + 3.0f, tipY, false);
    g.setGradientFill (batGrad);
    g.drawLine (cx, cy, cx, tipY, 4.5f);
    g.fillEllipse (cx - 3.4f, tipY - 3.4f, 6.8f, 6.8f);
}

void BarloLiverpoolAudioProcessorEditor::paint (juce::Graphics& g)
{
    const float w = static_cast<float> (getWidth());
    const float h = static_cast<float> (getHeight());

    // 1. Classic Trainwreck Flamed Walnut Hardwood Cabinet
    juce::ColourGradient woodGrad (juce::Colour (0xff4a2a14), 0.0f, 0.0f,
                                   juce::Colour (0xff1f1007), 0.0f, h, false);
    g.setGradientFill (woodGrad);
    g.fillAll();

    g.setColour (juce::Colour (0xff633819).withAlpha (0.22f));
    for (int gy = 14; gy < getHeight(); gy += 18)
        g.fillRect (0, gy, getWidth(), 5);

    g.setColour (juce::Colour (0xff120903));
    g.drawRoundedRectangle (5.0f, 5.0f, w - 10.0f, h - 10.0f, 12.0f, 4.0f);
    g.setColour (juce::Colour (0xffc99a5b).withAlpha (0.58f));
    g.drawRoundedRectangle (8.5f, 8.5f, w - 17.0f, h - 17.0f, 10.0f, 1.5f);

    // 2. Top Utility Header Bar
    const auto topBar = juce::Rectangle<float> (18.0f, 16.0f, w - 36.0f, 40.0f);
    g.setColour (juce::Colour (0xff161210).withAlpha (0.96f));
    g.fillRoundedRectangle (topBar, 7.0f);
    g.setColour (juce::Colour (0xffa87b43));
    g.drawRoundedRectangle (topBar, 7.0f, 1.2f);

    g.setColour (juce::Colour (0xfff6e5c8));
    g.setFont (juce::Font (juce::FontOptions (16.5f, juce::Font::bold)));
    g.drawText ("DR. BARLO  LIVERPOOL CUSTOM  v1.1", 30, 16, 330, 40, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xffc9b292));
    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));
    g.drawText ("OS:", 356, 16, 28, 40, juce::Justification::centredRight);

    // 3. Brushed Champagne/Silver Trainwreck Faceplate (y = 66..328)
    const auto plate = juce::Rectangle<float> (18.0f, 66.0f, w - 36.0f, 262.0f);
    juce::ColourGradient silverGrad (juce::Colour (0xffe3dfd6), 0.0f, plate.getY(),
                                     juce::Colour (0xffb4afa3), 0.0f, plate.getBottom(), false);
    g.setGradientFill (silverGrad);
    g.fillRoundedRectangle (plate, 8.0f);
    g.setColour (juce::Colour (0xff59544a));
    g.drawRoundedRectangle (plate, 8.0f, 1.8f);

    // Dark Circuit Badge Strip inside Silver Faceplate
    g.setColour (juce::Colour (0xff181716));
    g.fillRoundedRectangle (plate.getX() + 10.0f, plate.getY() + 10.0f, plate.getWidth() - 20.0f, 24.0f, 4.0f);

    const bool tapSelectable = (powerMode >= 2);
    const juce::String pwrStr = (powerMode == 0) ? "18W 2xEL84 (STANCOR)"
                              : ((powerMode == 1) ? "30W 4xEL84 (PACIFIC 5.2K)"
                              : ((powerMode == 2) ? "30W 2x5881 (PACIFIC OT)"
                                                  : "36W 2xEL34 (PACIFIC OT)"));
    const juce::String tubeRectName = (powerMode == 0) ? "EZ81" : "GZ34";
    const juce::String rectStr = isSSRect ? "SS RECT" : (tubeRectName + " RECT");
    const juce::String tapStr  = tapSelectable ? (isHiBPlusTap ? " [450V TAP]" : " [400V TAP]") : "";
    const juce::String voltStr = juce::String (static_cast<int> (std::round (displayVolt))) + "V B+";
    const juce::String badge   = "V1: " + juce::String (isV1_5751 ? "5751" : "12AX7")
                               + "  |  " + pwrStr + tapStr
                               + "  |  " + rectStr + " (" + voltStr + ")";

    g.setColour (juce::Colour (0xfff4dfb4));
    g.setFont (juce::Font (juce::FontOptions (10.4f, juce::Font::bold)));
    g.drawText (badge, plate.getX() + 14.0f, plate.getY() + 10.0f,
                plate.getWidth() - 28.0f, 24.0f, juce::Justification::centred);

    // Left Indicator Column: Ruby/Amber Trainwreck Pilot Jewel + 5-seg B+ SAG + Live B+ Voltmeter
    const float jewelX = 60.0f;
    const float jewelY = 144.0f;
    if (isActive)
    {
        juce::ColourGradient glow (juce::Colour (0xffff3818).withAlpha (0.72f), jewelX, jewelY,
                                   juce::Colour (0xffff3818).withAlpha (0.0f), jewelX + 24.0f, jewelY, true);
        g.setGradientFill (glow);
        g.fillEllipse (jewelX - 24.0f, jewelY - 24.0f, 48.0f, 48.0f);
    }
    g.setColour (juce::Colour (0xff3c3e44));
    g.fillEllipse (jewelX - 12.0f, jewelY - 12.0f, 24.0f, 24.0f);
    g.setColour (juce::Colour (0xff1a1212));
    g.fillEllipse (jewelX - 9.5f, jewelY - 9.5f, 19.0f, 19.0f);
    g.setColour (isActive ? juce::Colour (0xffff381c) : juce::Colour (0xff521814));
    g.fillEllipse (jewelX - 8.0f, jewelY - 8.0f, 16.0f, 16.0f);
    if (isActive)
    {
        g.setColour (juce::Colours::white.withAlpha (0.88f));
        g.fillEllipse (jewelX - 3.2f, jewelY - 4.0f, 5.0f, 5.0f);
    }
    g.setColour (juce::Colour (0xff1c1916));
    g.setFont (juce::Font (juce::FontOptions (9.5f, juce::Font::bold)));
    g.drawText ("PILOT", 32, 162, 56, 14, juce::Justification::centred);

    // 5-segment B+ SAG Meter + Live B+ Voltage Display
    const auto sagBox = juce::Rectangle<float> (31.0f, 224.0f, 58.0f, 82.0f);
    g.setColour (juce::Colour (0xff18191d));
    g.fillRoundedRectangle (sagBox, 5.0f);
    g.setColour (juce::Colour (0xff5c5340));
    g.drawRoundedRectangle (sagBox, 5.0f, 1.0f);
    g.setColour (juce::Colour (0xfff6e2b8));
    g.setFont (juce::Font (juce::FontOptions (9.5f, juce::Font::bold)));
    g.drawText ("B+ SAG", sagBox.getX(), sagBox.getY() + 4.0f, sagBox.getWidth(), 13.0f, juce::Justification::centred);

    const int numSegs = 5;
    for (int s = 0; s < numSegs; ++s)
    {
        const float sx = sagBox.getX() + 7.5f + static_cast<float> (s) * 9.0f;
        const float sy = sagBox.getY() + 21.0f;
        const float thresh = (static_cast<float> (s) + 0.5f) / static_cast<float> (numSegs);
        const bool lit = (displaySag >= thresh);
        const juce::Colour litCol = (s >= 3) ? juce::Colour (0xffff5e24) : juce::Colour (0xffffc642);
        g.setColour (lit ? litCol : juce::Colour (0xff2c3138));
        g.fillRoundedRectangle (sx, sy, 7.0f, 34.0f, 1.5f);
    }

    g.setColour (isSSRect ? juce::Colour (0xff78d2ff) : juce::Colour (0xffffcb66));
    g.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    g.drawText (juce::String (static_cast<int> (std::round (displayVolt))) + "V",
                sagBox.getX(), sagBox.getBottom() - 21.0f, sagBox.getWidth(), 17.0f, juce::Justification::centred);

    // Faceplate structural divider lines
    g.setColour (juce::Colour (0xff7a756c));
    g.drawVerticalLine (102, plate.getY() + 42.0f, plate.getBottom() - 10.0f);
    g.drawVerticalLine (604, 108.0f, 212.0f);
    g.drawHorizontalLine (218, 110.0f, plate.getRight() - 12.0f);

    // Subtle Trainwreck group headers above knobs
    g.setFont (juce::Font (juce::FontOptions (9.5f, juce::Font::bold)));
    g.setColour (juce::Colour (0xff4a1818));
    g.drawText ("PRE-VOL FMV TONE STACK  &  3-STAGE CASCADE  &  NFB PRESENCE", 112, 104, 486, 12, juce::Justification::centred);
    g.setColour (juce::Colour (0xff22201c));
    g.drawText ("OUTPUT", 614, 104, 92, 12, juce::Justification::centred);

    // 6 Knob Labels
    g.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    g.setColour (juce::Colour (0xff151412));
    g.drawText ("VOLUME",   volKnob.getX() - 4,  volKnob.getBottom() + 2,  volKnob.getWidth() + 8,  15, juce::Justification::centred);
    g.drawText ("TREBLE",   trebKnob.getX() - 4, trebKnob.getBottom() + 2, trebKnob.getWidth() + 8, 15, juce::Justification::centred);
    g.drawText ("MIDDLE",   midKnob.getX() - 4,  midKnob.getBottom() + 2,  midKnob.getWidth() + 8,  15, juce::Justification::centred);
    g.drawText ("BASS",     bassKnob.getX() - 4, bassKnob.getBottom() + 2, bassKnob.getWidth() + 8, 15, juce::Justification::centred);
    g.setColour (juce::Colour (0xff8a1818));
    g.drawText ("PRESENCE", presKnob.getX() - 6, presKnob.getBottom() + 2, presKnob.getWidth() + 12, 15, juce::Justification::centred);
    g.setColour (juce::Colour (0xff151412));
    g.drawText ("OUT LVL",  outKnob.getX() - 4,  outKnob.getBottom() + 2,  outKnob.getWidth() + 8,  15, juce::Justification::centred);

    // Bottom Strip Section Headers
    g.setFont (juce::Font (juce::FontOptions (9.8f, juce::Font::bold)));
    g.setColour (juce::Colour (0xff1c1916));
    g.drawText ("BRIGHT CAP", 112, 224, 104, 14, juce::Justification::centred);
    g.drawText ("POWER STAGE (CATHODE BIAS / PACIFIC OT)", 492, 224, 218, 14, juce::Justification::centred);

    // 4 Hardware Chrome Mini-Toggles: HI/LO, 12AX7/5751, EZ81/GZ34 vs SS, and 400V/450V B+ Tap (active on 5881 & EL34)
    const juce::Colour darkInk (0xff161412);
    drawMiniToggle (g, inputToggleBounds,    "HI IN",      "LO -6dB", ! isHiInput, darkInk, true);
    drawMiniToggle (g, v1ToggleBounds,       "12AX7",      "5751",    isV1_5751,   isV1_5751 ? juce::Colour (0xff104875) : darkInk, true);
    drawMiniToggle (g, rectToggleBounds,     tubeRectName, "SS RECT", isSSRect,    isSSRect  ? juce::Colour (0xff104875) : juce::Colour (0xff8a1818), true);
    drawMiniToggle (g, bPlusTapToggleBounds,
                    tapSelectable ? "400V" : "EL84",
                    tapSelectable ? "450V" : "SAFE",
                    tapSelectable && isHiBPlusTap,
                    (tapSelectable && isHiBPlusTap) ? juce::Colour (0xff104875) : juce::Colour (0xff8a1818),
                    tapSelectable);

    // 4. Recessed Charcoal Split-Routed EQ Bay (y = 338..680)
    const auto eqPanel = juce::Rectangle<float> (18.0f, 338.0f, w - 36.0f, 342.0f);
    g.setColour (juce::Colour (0xff1a1c20));
    g.fillRoundedRectangle (eqPanel, 8.0f);
    g.setColour (juce::Colour (0xff484c54));
    g.drawRoundedRectangle (eqPanel, 8.0f, 1.5f);

    g.setFont (juce::Font (juce::FontOptions (11.5f, juce::Font::bold)));
    g.setColour (ge7Route == BarloLiverpoolAudioProcessor::kRouteOff ? juce::Colour (0xff656a73) : juce::Colour (0xfff4f1e6));
    g.drawText ("7-BAND GYRATOR GE-7", 30, 350, 175, 22, juce::Justification::centredLeft);

    const int eqDivX = 524;
    g.setColour (juce::Colour (0xff4c515c));
    g.drawVerticalLine (eqDivX, eqPanel.getY() + 12.0f, eqPanel.getBottom() - 12.0f);

    g.setColour (shelfRoute == BarloLiverpoolAudioProcessor::kRouteOff ? juce::Colour (0xff656a73) : juce::Colour (0xffffb84d));
    g.drawText ("666 Hz SHELF", eqDivX + 12, 350, 108, 22, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xff2e3239));
    g.drawHorizontalLine (408, eqPanel.getX() + 12.0f, eqPanel.getRight() - 12.0f);

    const float gridTop    = static_cast<float> (bandSliders[0].getY() + WreckLookAndFeel::kThumbRadius);
    const float gridBottom = static_cast<float> (bandSliders[0].getBottom() - WreckLookAndFeel::kThumbRadius);
    const float scaleLeft  = 58.0f;
    const float scaleRight = eqPanel.getRight() - 14.0f;

    const std::array<int, 7> dbMarks = { 15, 10, 5, 0, -5, -10, -15 };
    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));

    for (size_t i = 0; i < dbMarks.size(); ++i)
    {
        const float frac = static_cast<float> (i) / static_cast<float> (dbMarks.size() - 1);
        const float yPos = gridTop + frac * (gridBottom - gridTop);
        const bool isZero = (dbMarks[i] == 0);

        g.setColour (isZero ? juce::Colour (0xff838995) : juce::Colour (0xff2f333b));
        g.drawHorizontalLine (static_cast<int> (std::round (yPos)), scaleLeft, scaleRight);

        g.setColour (isZero ? juce::Colour (0xfff4f1e6) : juce::Colour (0xff9da3ae));
        const juce::String txt = (dbMarks[i] > 0 ? "+" : "") + juce::String (dbMarks[i]);
        g.drawText (txt, 22, static_cast<int> (std::round (yPos)) - 7, 30, 14, juce::Justification::centredRight);
    }

    const int ge7LvlDivX = bandSliders[6].getRight() + 9;
    g.setColour (juce::Colour (0xff3a3e47));
    g.drawVerticalLine (ge7LvlDivX, 420.0f, 658.0f);

    const int labelY = bandSliders[0].getBottom() + 10;
    g.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));

    const float ge7LblAlpha = (ge7Route == BarloLiverpoolAudioProcessor::kRouteOff) ? 0.35f : 1.0f;
    g.setColour (juce::Colour (0xfff4f1e6).withAlpha (ge7LblAlpha));
    for (int i = 0; i < BarloLiverpoolAudioProcessor::kNumBands; ++i)
    {
        const auto& s = bandSliders[static_cast<size_t> (i)];
        g.drawText (BarloLiverpoolAudioProcessor::kBandLabels[static_cast<size_t> (i)],
                    s.getX() - 4, labelY, s.getWidth() + 8, 20, juce::Justification::centred);
    }
    g.setColour (juce::Colour (0xff56ccff).withAlpha (ge7LblAlpha));
    g.drawText ("LVL", ge7LevelSlider.getX() - 4, labelY, ge7LevelSlider.getWidth() + 8, 20, juce::Justification::centred);

    const float shLblAlpha = (shelfRoute == BarloLiverpoolAudioProcessor::kRouteOff) ? 0.35f : 1.0f;
    g.setColour (juce::Colour (0xffffb84d).withAlpha (shLblAlpha));
    g.drawText ("<666", shelfLowSlider.getX() - 4, labelY, shelfLowSlider.getWidth() + 8, 20, juce::Justification::centred);
    g.drawText ("666>", shelfHighSlider.getX() - 4, labelY, shelfHighSlider.getWidth() + 8, 20, juce::Justification::centred);

    // 5. Dynamic Live Signal Flow Footer Bar
    const auto flowBar = juce::Rectangle<float> (18.0f, 690.0f, w - 36.0f, 26.0f);
    g.setColour (juce::Colour (0xff161210).withAlpha (0.96f));
    g.fillRoundedRectangle (flowBar, 6.0f);
    g.setColour (juce::Colour (0xffa87b43));
    g.drawRoundedRectangle (flowBar, 6.0f, 1.0f);

    juce::String flowStr = "SIGNAL FLOW:  IN";
    if (ge7Route == BarloLiverpoolAudioProcessor::kRoutePre)    flowStr += " -> [GE-7 PRE]";
    if (shelfRoute == BarloLiverpoolAudioProcessor::kRoutePre)  flowStr += " -> [666 PRE]";
    flowStr += " -> [WRECK 3-STG -> NFB/LTP -> " + pwrStr + "]";
    if (ge7Route == BarloLiverpoolAudioProcessor::kRoutePost)   flowStr += " -> [GE-7 POST]";
    if (shelfRoute == BarloLiverpoolAudioProcessor::kRoutePost) flowStr += " -> [666 POST]";
    flowStr += " -> OUT (NO CAB)";

    g.setColour (isActive ? juce::Colour (0xfff6e5c8) : juce::Colour (0xff8a7d6c));
    g.setFont (juce::Font (juce::FontOptions (10.1f, juce::Font::bold)));
    g.drawText (isActive ? flowStr : "TRUE BYPASS  (CLICK ACTIVE TO ENGAGE)",
                flowBar.toNearestInt(), juce::Justification::centred);
}

void BarloLiverpoolAudioProcessorEditor::resized()
{
    os2xBtn.setBounds   (390, 24, 34, 24);
    os4xBtn.setBounds   (426, 24, 34, 24);
    os8xBtn.setBounds   (462, 24, 34, 24);
    autoHqBtn.setBounds (504, 24, 128, 24);
    powerBtn.setBounds  (640, 24, 66, 24);

    // 6 Trainwreck Knobs: VOLUME, TREBLE, MIDDLE, BASS, PRESENCE | OUT LVL
    const int knobSize = 74;
    const int knobY = 118;
    volKnob.setBounds  (118, knobY, knobSize, knobSize);
    trebKnob.setBounds (214, knobY, knobSize, knobSize);
    midKnob.setBounds  (310, knobY, knobSize, knobSize);
    bassKnob.setBounds (406, knobY, knobSize, knobSize);
    presKnob.setBounds (502, knobY, knobSize, knobSize);
    outKnob.setBounds  (622, knobY, knobSize, knobSize);

    // Left Bottom: 3-Way Bright Switch Buttons
    brOffBtn.setBounds (114, 242, 100, 20);
    br100Btn.setBounds (114, 266, 100, 20);
    br500Btn.setBounds (114, 290, 100, 20);

    // Center Bottom: 4 Chrome Mini-Toggles (HI/LO, 12AX7/5751, EZ81/GZ34 vs SS, 400V/450V B+ Tap)
    const int togY = 232;
    const int togH = 78;
    inputToggleBounds    = juce::Rectangle<int> (224, togY, 64, togH);
    v1ToggleBounds       = juce::Rectangle<int> (290, togY, 64, togH);
    rectToggleBounds     = juce::Rectangle<int> (356, togY, 64, togH);
    bPlusTapToggleBounds = juce::Rectangle<int> (422, togY, 64, togH);

    // Right Bottom: 4-Way Cathode-Biased Power Stage Grid (2x2)
    pwr18Btn.setBounds  (496, 244, 102, 28);
    pwr30LBtn.setBounds (604, 244, 102, 28);
    pwr58Btn.setBounds  (496, 278, 102, 28);
    pwr34Btn.setBounds  (604, 278, 102, 28);

    // EQ Header & Routing Bars
    ge7FlatBtn.setBounds   (456, 350, 54, 22);
    ge7PreBtn.setBounds    (64,  376, 56, 22);
    ge7PostBtn.setBounds   (124, 376, 60, 22);
    ge7OffBtn.setBounds    (188, 376, 52, 22);

    shelfFlatBtn.setBounds (656, 350, 52, 22);
    shelfPreBtn.setBounds  (536, 376, 52, 22);
    shelfPostBtn.setBounds (592, 376, 60, 22);
    shelfOffBtn.setBounds  (656, 376, 52, 22);

    // EQ Faders (204 px height, 12 px thumb radius = exact 180 px travel)
    const int faderY = 426;
    const int faderH = 204;
    const int bandW  = 52;
    const int startX = 64;

    for (int i = 0; i < BarloLiverpoolAudioProcessor::kNumBands; ++i)
        bandSliders[static_cast<size_t> (i)].setBounds (startX + i * bandW, faderY, bandW, faderH);

    ge7LevelSlider.setBounds (startX + BarloLiverpoolAudioProcessor::kNumBands * bandW + 22, faderY, 54, faderH);

    shelfLowSlider.setBounds  (552, faderY, 62, faderH);
    shelfHighSlider.setBounds (628, faderY, 62, faderH);
}
