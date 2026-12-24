/*
 * Accessit Compressor v1.0.0
 * Copyright (C) 2026 BandiveReplica
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class AccessitKnobLookAndFeel : public juce::LookAndFeel_V4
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

private:
    void timerCallback() override;
    void drawVuMeter (juce::Graphics& g, juce::Rectangle<float> bounds);
    void drawDialScale (juce::Graphics& g, juce::Point<float> center, float radius, bool isRelease);
    void drawValueReadout (juce::Graphics& g, juce::Rectangle<float> area, const juce::String& text);

    AccessitCompressorAudioProcessor& audioProcessor;
    AccessitKnobLookAndFeel knobLookAndFeel;
    VintageToggleLookAndFeel toggleLookAndFeel;
    MiniSlideSwitchLookAndFeel scSwitchLookAndFeel;

    juce::Slider inputSlider, releaseSlider;
    juce::ToggleButton bypassToggle;
    juce::ToggleButton scHpfToggle;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> inputAttachment, releaseAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bypassAttachment, scHpfAttachment;

    float displayedGrDb = 0.0f;
    float inputHudAlpha = 0.0f;
    float releaseHudAlpha = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AccessitCompressorAudioProcessorEditor)
};
