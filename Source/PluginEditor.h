#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"
#include <array>
#include <memory>

class WreckLookAndFeel : public juce::LookAndFeel_V4
{
public:
    static constexpr int kThumbRadius = 12;

    int getSliderThumbRadius (juce::Slider&) override { return kThumbRadius; }

    void drawRotarySlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPosProportional,
                           float rotaryStartAngle,
                           float rotaryEndAngle,
                           juce::Slider& slider) override;

    void drawLinearSlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPos,
                           float minSliderPos,
                           float maxSliderPos,
                           const juce::Slider::SliderStyle style,
                           juce::Slider& slider) override;
};

class BarloLiverpoolAudioProcessorEditor : public juce::AudioProcessorEditor,
                                           private juce::Timer
{
public:
    explicit BarloLiverpoolAudioProcessorEditor (BarloLiverpoolAudioProcessor&);
    ~BarloLiverpoolAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent& e) override;

private:
    void timerCallback() override;
    void configureWreckKnob (juce::Slider& knob, double defaultVal, const juce::String& suffix);
    void configureFader (juce::Slider& fader, juce::Colour capColour);
    void stylePillButton (juce::TextButton& btn, juce::Colour onBg, juce::Colour onText = juce::Colours::white);
    void syncButtonsFromParams();
    void resetGe7Flat();
    void resetShelfFlat();
    void drawMiniToggle (juce::Graphics& g,
                         juce::Rectangle<int> area,
                         const juce::String& topLabel,
                         const juce::String& bottomLabel,
                         bool isBottomSelected,
                         juce::Colour activeCol,
                         bool isEnabledToggle = true);

    BarloLiverpoolAudioProcessor& audioProcessor;
    WreckLookAndFeel lnf;

    // 6 Trainwreck Pointer Knobs: VOLUME, TREBLE, MIDDLE, BASS, PRESENCE, OUT LVL
    juce::Slider volKnob;
    juce::Slider trebKnob;
    juce::Slider midKnob;
    juce::Slider bassKnob;
    juce::Slider presKnob;
    juce::Slider outKnob;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> volAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> trebAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> midAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> bassAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> presAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> outAttach;

    // 3-Way Bright Switch (OFF / 100 pF / 500 pF)
    juce::TextButton brOffBtn { "OFF" };
    juce::TextButton br100Btn { "100 pF" };
    juce::TextButton br500Btn { "500 pF" };

    // 4-Way Cathode-Biased Power Stage Grid (2x2)
    juce::TextButton pwr18Btn  { "18W 2xEL84" };
    juce::TextButton pwr30LBtn { "30W 4xEL84" };
    juce::TextButton pwr58Btn  { "30W 2x5881" };
    juce::TextButton pwr34Btn  { "36W 2xEL34" };

    // Top bar controls
    juce::TextButton os2xBtn   { "2x" };
    juce::TextButton os4xBtn   { "4x" };
    juce::TextButton os8xBtn   { "8x" };
    juce::TextButton autoHqBtn { "AUTO 8x MIXDOWN" };
    juce::TextButton powerBtn  { "ACTIVE" };

    // Split-routed EQ controls
    juce::TextButton ge7PreBtn  { "PRE" };
    juce::TextButton ge7PostBtn { "POST" };
    juce::TextButton ge7OffBtn  { "OFF" };
    juce::TextButton ge7FlatBtn { "FLAT" };

    juce::TextButton shelfPreBtn  { "PRE" };
    juce::TextButton shelfPostBtn { "POST" };
    juce::TextButton shelfOffBtn  { "OFF" };
    juce::TextButton shelfFlatBtn { "FLAT" };

    std::array<juce::Slider, BarloLiverpoolAudioProcessor::kNumBands> bandSliders;
    juce::Slider ge7LevelSlider;
    juce::Slider shelfLowSlider;
    juce::Slider shelfHighSlider;

    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>,
               BarloLiverpoolAudioProcessor::kNumBands> bandAttachments;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> ge7LevelAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> shelfLowAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> shelfHighAttach;

    // 4 Hardware Chrome Mini-Toggle Hitboxes (HI/LO, 12AX7/5751, EZ81/GZ34 vs SS, 400V/450V B+ Tap)
    juce::Rectangle<int> inputToggleBounds;
    juce::Rectangle<int> v1ToggleBounds;
    juce::Rectangle<int> rectToggleBounds;
    juce::Rectangle<int> bPlusTapToggleBounds;

    // Cached UI state
    bool isHiInput    = true;
    int  brightMode   = 1;
    bool isV1_5751    = false;
    int  powerMode    = 1;
    bool isSSRect     = false;
    bool isHiBPlusTap = false;
    bool isActive     = true;
    int  ge7Route     = BarloLiverpoolAudioProcessor::kRoutePre;
    int  shelfRoute   = BarloLiverpoolAudioProcessor::kRoutePost;
    int  osMode       = 0;
    bool autoHq       = true;
    float displaySag  = 0.0f;
    float displayVolt = 333.7f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BarloLiverpoolAudioProcessorEditor)
};
