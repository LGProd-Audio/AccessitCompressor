#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class AccessitKnobLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPos, float startAngle, float endAngle, juce::Slider&) override;
};

class MiniTrimKnobLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPos, float startAngle, float endAngle, juce::Slider&) override;
};

class VintageToggleLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawToggleButton (juce::Graphics& g, juce::ToggleButton& button, bool, bool) override;
};

class MiniSlideSwitchLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawToggleButton (juce::Graphics& g, juce::ToggleButton& button, bool, bool) override;
};

class AccessitCompressorAudioProcessorEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    AccessitCompressorAudioProcessorEditor (AccessitCompressorAudioProcessor&);
    ~AccessitCompressorAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent& event) override;

private:
    void timerCallback() override;
    void showPresetsMenu();
    void drawVuMeter (juce::Graphics& g, juce::Rectangle<float> bounds);
    void drawDialScale (juce::Graphics& g, juce::Point<float> center, float radius, bool isRelease);
    void drawValueReadout (juce::Graphics& g, juce::Rectangle<float> area, const juce::String& text);

    AccessitCompressorAudioProcessor& audioProcessor;
    AccessitKnobLookAndFeel knobLookAndFeel;
    MiniTrimKnobLookAndFeel miniKnobLookAndFeel;
    VintageToggleLookAndFeel toggleLookAndFeel;
    MiniSlideSwitchLookAndFeel scSwitchLookAndFeel;

    juce::Slider inputSlider, releaseSlider;
    juce::Slider outputSlider, mixSlider;
    juce::ToggleButton bypassToggle;
    juce::ToggleButton scHpfToggle;
    juce::TextButton attackButton;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> inputAttachment, releaseAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> outputAttachment, mixAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bypassAttachment, scHpfAttachment;

    float displayedGrDb = 0.0f;
    float inputHudAlpha = 0.0f;
    float releaseHudAlpha = 0.0f;
    float trimHudAlpha = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AccessitCompressorAudioProcessorEditor)
};
