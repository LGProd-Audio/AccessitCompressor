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

    void applyFactoryPreset (int presetIndex);

    juce::AudioProcessorValueTreeState apvts;
    std::atomic<float> currentGainReductionDb { 0.0f };

private:
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    double currentSampleRate = 44100.0;

    std::array<float, 2> capVoltageFast { 0.0f, 0.0f };
    std::array<float, 2> capVoltageSlow { 0.0f, 0.0f };
    std::array<float, 2> opAmpPrevOut   { 0.0f, 0.0f };

    // Cache CPU pour éviter les appels répétés à std::exp / decibelsToGain au repos
    float cachedInGain = 1.0f;
    std::array<float, 2> cachedDischCoeff { 0.999f, 0.999f };

    std::unique_ptr<juce::dsp::Oversampling<float>> oversampling;

    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Lagrange3rd> dryLatencyCompensator { 64 };
    float osLatencySamples = 0.0f;

    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> sidechainHpf;
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> dcBlockerHpf;
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> vintageAirLpf;

    juce::AudioBuffer<float> sidechainBuffer;
    juce::AudioBuffer<float> dryBuffer;

    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedInputGainDb;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedReleaseSec;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedOutputGainDb;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedParallelMix;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedBypassMix;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AccessitCompressorAudioProcessor)
};
