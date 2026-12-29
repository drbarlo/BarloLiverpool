#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "LiverpoolDSP.h"
#include <array>
#include <atomic>
#include <memory>

class BarloLiverpoolAudioProcessor : public juce::AudioProcessor
{
public:
    static constexpr int kNumBands  = LivGyratorGE7Block::kNumBands;
    static constexpr int kRouteOff  = 0;
    static constexpr int kRoutePre  = 1;
    static constexpr int kRoutePost = 2;

    BarloLiverpoolAudioProcessor();
    ~BarloLiverpoolAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }

    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.02; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getAPVTS() { return apvts; }
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    float getCurrentSagLevel() const noexcept { return sagMeterAtomic.load (std::memory_order_relaxed); }
    float getLiveBPlusVolts()  const noexcept { return bPlusVoltsAtomic.load (std::memory_order_relaxed); }

    static const std::array<const char*, kNumBands> kBandParamIDs;
    static const std::array<const char*, kNumBands> kBandLabels;

private:
    void resetSmoothersForRate (double osRate);

    juce::AudioProcessorValueTreeState apvts;

    std::atomic<float>* volParam       = nullptr;
    std::atomic<float>* trebParam      = nullptr;
    std::atomic<float>* midParam       = nullptr;
    std::atomic<float>* bassParam      = nullptr;
    std::atomic<float>* presParam      = nullptr;
    std::atomic<float>* outDbParam     = nullptr;

    std::atomic<float>* inputHiParam   = nullptr; // 1 = HI, 0 = LO -6dB
    std::atomic<float>* brightParam    = nullptr; // 0 = OFF, 1 = 100pF, 2 = 500pF
    std::atomic<float>* v1_5751Param   = nullptr; // 0 = 12AX7, 1 = 5751
    std::atomic<float>* powerModeParam = nullptr; // 0=18W 2xEL84, 1=30W 4xEL84, 2=30W 2x5881, 3=36W 2xEL34
    std::atomic<float>* rectSSParam    = nullptr; // 0 = TUBE (EZ81 on 18W / GZ34 on 30-36W), 1 = SS
    std::atomic<float>* hiBPlusParam   = nullptr; // 0 = 400V Express Tap (Default), 1 = 450V Hi-B+ Tap (5881/EL34 only)
    std::atomic<float>* activeParam    = nullptr;

    std::atomic<float>* osModeParam    = nullptr;
    std::atomic<float>* autoHqParam    = nullptr;

    std::atomic<float>* ge7RouteParam   = nullptr;
    std::atomic<float>* shelfRouteParam = nullptr;
    std::array<std::atomic<float>*, kNumBands> bandParams {};
    std::atomic<float>* ge7LevelParam   = nullptr;
    std::atomic<float>* shelfLowParam   = nullptr;
    std::atomic<float>* shelfHighParam  = nullptr;

    juce::SmoothedValue<float> smoothVol;
    juce::SmoothedValue<float> smoothTreb;
    juce::SmoothedValue<float> smoothMid;
    juce::SmoothedValue<float> smoothBass;
    juce::SmoothedValue<float> smoothPres;
    juce::SmoothedValue<float> smoothOutGain;

    std::array<juce::SmoothedValue<float>, kNumBands> smoothBandDb;
    juce::SmoothedValue<float> smoothGe7LevelGain;
    juce::SmoothedValue<float> smoothShelfLowDb;
    juce::SmoothedValue<float> smoothShelfHighDb;
    juce::SmoothedValue<float> smoothBypassMix;

    std::array<std::unique_ptr<juce::dsp::Oversampling<float>>, 3> oversamplers;
    std::array<std::array<LivChannelEngine, 2>, 3> engines;
    std::array<double, 3> osRates { 88200.0, 176400.0, 352800.0 };

    int activeOsIndex  = 0;
    int lastGe7Route   = kRoutePre;
    int lastShelfRoute = kRoutePost;

    juce::AudioBuffer<float> dryBuffer;
    std::atomic<float> sagMeterAtomic   { 0.0f };
    std::atomic<float> bPlusVoltsAtomic { 333.7f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BarloLiverpoolAudioProcessor)
};
