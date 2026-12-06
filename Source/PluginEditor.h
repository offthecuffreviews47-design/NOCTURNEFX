#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include <array>
#include <memory>

class NocturneLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    NocturneLookAndFeel();
    void drawRotarySlider (juce::Graphics&, int, int, int, int, float,
                           float, float, juce::Slider&) override;
};

class NOCTURNEFXAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit NOCTURNEFXAudioProcessorEditor (NOCTURNEFXAudioProcessor&);
    ~NOCTURNEFXAudioProcessorEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    NOCTURNEFXAudioProcessor& audioProcessor;
    NocturneLookAndFeel nocturneLookAndFeel;

    static constexpr int parameterCount = 12;
    std::array<std::unique_ptr<juce::Slider>, parameterCount> sliders;
    std::array<std::unique_ptr<juce::Label>, parameterCount> labels;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, parameterCount> attachments;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NOCTURNEFXAudioProcessorEditor)
};
