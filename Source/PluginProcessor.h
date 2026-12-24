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
#include <array>

class AccessitCompressorAudioProcessor : public juce::AudioProcessor
{
public:
    AccessitCompressorAudioProcessor();
    ~AccessitCompressorAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Accessit Compressor"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;
    std::atomic<float> currentGainReductionDb { 0.0f };

private:
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    double currentSampleRate = 44100.0;

    // États physiques des composants par canal (Condensateur tantale + mémoire lente + état Slew-Rate TL071/741)
    std::array<float, 2> capVoltageFast { 0.0f, 0.0f };
    std::array<float, 2> capVoltageSlow { 0.0f, 0.0f };
    std::array<float, 2> opAmpPrevOut   { 0.0f, 0.0f };

    // Oversampling 4x polyphasé IIR
    std::unique_ptr<juce::dsp::Oversampling<float>> oversampling;

    // Ligne à retard de compensation pour aligner en phase le signal Dry (Bypass)
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Lagrange3rd> dryLatencyCompensator { 64 };
    float osLatencySamples = 0.0f;

    // Filtres analogiques
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> sidechainHpf;
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> dcBlockerHpf;
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> vintageAirLpf;

    // Buffers pré-alloués (zéro allocation en temps réel)
    juce::AudioBuffer<float> sidechainBuffer;
    juce::AudioBuffer<float> dryBuffer;

    // Lissage anti-clic
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedInputGainDb;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedReleaseSec;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedBypassMix;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AccessitCompressorAudioProcessor)
};
