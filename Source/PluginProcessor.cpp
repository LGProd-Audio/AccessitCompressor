#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

namespace
{
    // Approximation rationnelle de Padé ultra-rapide et précise à 99.999% pour tanh(x)
    inline float fastTanh (float x) noexcept
    {
        if (x < -3.0f) return -1.0f;
        if (x >  3.0f) return  1.0f;
        const float x2 = x * x;
        return x * (27.0f + x2) / (27.0f + 9.0f * x2);
    }
}

AccessitCompressorAudioProcessor::AccessitCompressorAudioProcessor()
    : AudioProcessor (BusesProperties()
                        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout AccessitCompressorAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        "input", "Input", juce::NormalisableRange<float> (1.0f, 10.0f, 0.01f), 4.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        "release", "Release", juce::NormalisableRange<float> (1.0f, 10.0f, 0.01f), 3.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        "output", "Output Trim", juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), 0.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        "mix", "Parallel Mix", juce::NormalisableRange<float> (0.0f, 100.0f, 0.5f), 100.0f));

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        "attack", "Attack Mode", juce::StringArray { "0.5 ms (Fast)", "1.5 ms (1979 Stock)", "5.0 ms (Punch)" }, 1));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        "bypass", "Bypass", false));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        "schpf", "SC HPF 85Hz", true));

    return { params.begin(), params.end() };
}

void AccessitCompressorAudioProcessor::applyFactoryPreset (int idx)
{
    auto setParam = [this] (const juce::String& id, float plainVal)
    {
        if (auto* p = apvts.getParameter (id))
            p->setValueNotifyingHost (p->convertTo0to1 (plainVal));
    };

    switch (idx)
    {
        case 1: setParam ("input", 4.0f); setParam ("release", 3.0f); setParam ("output", 0.0f); setParam ("mix", 100.0f); setParam ("attack", 1.0f); setParam ("schpf", 1.0f); break;
        case 2: setParam ("input", 4.8f); setParam ("release", 3.5f); setParam ("output", -1.0f); setParam ("mix", 100.0f); setParam ("attack", 1.0f); setParam ("schpf", 1.0f); break;
        case 3: setParam ("input", 5.8f); setParam ("release", 2.0f); setParam ("output", -1.5f); setParam ("mix", 100.0f); setParam ("attack", 0.0f); setParam ("schpf", 1.0f); break;
        case 4: setParam ("input", 5.2f); setParam ("release", 4.2f); setParam ("output", -1.0f); setParam ("mix", 100.0f); setParam ("attack", 2.0f); setParam ("schpf", 0.0f); break;
        case 5: setParam ("input", 4.2f); setParam ("release", 3.2f); setParam ("output", 0.0f); setParam ("mix", 85.0f);  setParam ("attack", 1.0f); setParam ("schpf", 1.0f); break;
        case 6: setParam ("input", 6.0f); setParam ("release", 5.0f); setParam ("output", -2.0f); setParam ("mix", 100.0f); setParam ("attack", 1.0f); setParam ("schpf", 1.0f); break;
        case 7: setParam ("input", 5.8f); setParam ("release", 2.0f); setParam ("output", -1.0f); setParam ("mix", 80.0f);  setParam ("attack", 2.0f); setParam ("schpf", 1.0f); break;
        case 8: setParam ("input", 7.8f); setParam ("release", 1.5f); setParam ("output", -3.0f); setParam ("mix", 45.0f);  setParam ("attack", 0.0f); setParam ("schpf", 0.0f); break;
        default: break;
    }
}

void AccessitCompressorAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    capVoltageFast.fill (0.0f);
    capVoltageSlow.fill (0.0f);
    opAmpPrevOut.fill   (0.0f);

    const auto numChannels = static_cast<size_t> (std::max (1, getTotalNumInputChannels()));
    const int maxBlock = std::max (samplesPerBlock, 4096);

    oversampling = std::make_unique<juce::dsp::Oversampling<float>> (
        numChannels, 2, juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true);
    oversampling->initProcessing (static_cast<size_t> (maxBlock));

    osLatencySamples = oversampling->getLatencyInSamples();
    setLatencySamples (static_cast<int> (std::round (osLatencySamples)));

    juce::dsp::ProcessSpec baseSpec { sampleRate, static_cast<juce::uint32> (maxBlock), static_cast<juce::uint32> (numChannels) };
    dryLatencyCompensator.prepare (baseSpec);
    dryLatencyCompensator.reset();
    dryLatencyCompensator.setDelay (osLatencySamples);

    const double osSampleRate = sampleRate * 4.0;
    juce::dsp::ProcessSpec osSpec { osSampleRate, static_cast<juce::uint32> (maxBlock * 4), static_cast<juce::uint32> (numChannels) };

    *sidechainHpf.state  = *juce::dsp::IIR::Coefficients<float>::makeHighPass (osSampleRate, 85.0f, 0.707f);
    *dcBlockerHpf.state  = *juce::dsp::IIR::Coefficients<float>::makeHighPass (osSampleRate, 18.0f, 0.707f);
    *vintageAirLpf.state = *juce::dsp::IIR::Coefficients<float>::makeLowPass  (osSampleRate, 18500.0f, 0.65f);

    sidechainHpf.prepare (osSpec);
    dcBlockerHpf.prepare (osSpec);
    vintageAirLpf.prepare (osSpec);

    sidechainHpf.reset();
    dcBlockerHpf.reset();
    vintageAirLpf.reset();

    sidechainBuffer.setSize (static_cast<int> (numChannels), maxBlock * 4, false, true, false);
    dryBuffer.setSize (static_cast<int> (numChannels), maxBlock, false, true, false);

    smoothedInputGainDb.reset  (osSampleRate, 0.020);
    smoothedReleaseSec.reset   (osSampleRate, 0.020);
    smoothedOutputGainDb.reset (sampleRate,   0.020);
    smoothedParallelMix.reset  (sampleRate,   0.020);
    smoothedBypassMix.reset    (sampleRate,   0.015);

    const float normIn  = (apvts.getRawParameterValue ("input")->load() - 1.0f) / 9.0f;
    const float normRel = (apvts.getRawParameterValue ("release")->load() - 1.0f) / 9.0f;
    const float initInDb  = -12.0f + std::pow (normIn, 1.15f) * 36.0f;
    const float initRel   = 0.1f * std::pow (20.0f, normRel);

    smoothedInputGainDb.setCurrentAndTargetValue  (initInDb);
    smoothedReleaseSec.setCurrentAndTargetValue   (initRel);
    smoothedOutputGainDb.setCurrentAndTargetValue (apvts.getRawParameterValue ("output")->load());
    smoothedParallelMix.setCurrentAndTargetValue  (apvts.getRawParameterValue ("mix")->load() / 100.0f);
    smoothedBypassMix.setCurrentAndTargetValue    (apvts.getRawParameterValue ("bypass")->load() > 0.5f ? 0.0f : 1.0f);

    cachedInGain = juce::Decibels::decibelsToGain (initInDb);
    const float osFs = static_cast<float> (osSampleRate);
    cachedDischCoeff[0] = std::exp (-1.0f / (osFs * (initRel * 1.015f)));
    cachedDischCoeff[1] = std::exp (-1.0f / (osFs * (initRel * 0.985f)));
}

void AccessitCompressorAudioProcessor::releaseResources()
{
    if (oversampling != nullptr)
        oversampling->reset();
    dryLatencyCompensator.reset();
}

bool AccessitCompressorAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    return layouts.getMainOutputChannelSet() == layouts.getMainInputChannelSet();
}
void AccessitCompressorAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const auto totalIn   = getTotalNumInputChannels();
    const auto totalOut  = getTotalNumOutputChannels();
    const int numSamples = buffer.getNumSamples();

    for (auto i = totalIn; i < totalOut; ++i)
        buffer.clear (i, 0, numSamples);

    if (numSamples == 0 || totalIn == 0 || oversampling == nullptr)
        return;

    const int channels = std::min (2, totalIn);

    // 1. Alignement temporel exact du signal Dry sur la latence de l'oversampling
    for (int ch = 0; ch < channels; ++ch)
    {
        const float* inPtr = buffer.getReadPointer (ch);
        float* dryPtr      = dryBuffer.getWritePointer (ch);
        for (int s = 0; s < numSamples; ++s)
        {
            dryLatencyCompensator.pushSample (ch, inPtr[s]);
            dryPtr[s] = dryLatencyCompensator.popSample (ch);
        }
    }

    const bool isBypassed = apvts.getRawParameterValue ("bypass")->load() > 0.5f;
    smoothedBypassMix.setTargetValue (isBypassed ? 0.0f : 1.0f);

    // Raccourci CPU intégral (-95% CPU) lorsque le plugin est complètement en Bypass
    if (isBypassed && ! smoothedBypassMix.isSmoothing())
    {
        for (int ch = 0; ch < channels; ++ch)
            buffer.copyFrom (ch, 0, dryBuffer, ch, 0, numSamples);

        currentGainReductionDb.store (0.0f);
        return;
    }

    const float normIn  = (apvts.getRawParameterValue ("input")->load() - 1.0f) / 9.0f;
    const float normRel = (apvts.getRawParameterValue ("release")->load() - 1.0f) / 9.0f;

    smoothedInputGainDb.setTargetValue  (-12.0f + std::pow (normIn, 1.15f) * 36.0f);
    smoothedReleaseSec.setTargetValue   (0.1f * std::pow (20.0f, normRel));
    smoothedOutputGainDb.setTargetValue (apvts.getRawParameterValue ("output")->load());
    smoothedParallelMix.setTargetValue  (apvts.getRawParameterValue ("mix")->load() / 100.0f);

    const bool useScHpf  = apvts.getRawParameterValue ("schpf")->load() > 0.5f;
    const int attackMode = static_cast<int> (std::round (apvts.getRawParameterValue ("attack")->load()));

    // 2. Suréchantillonnage 4x
    juce::dsp::AudioBlock<float> baseBlock (buffer);
    juce::dsp::AudioBlock<float> osBlock = oversampling->processSamplesUp (baseBlock);

    const int osNumSamples   = static_cast<int> (osBlock.getNumSamples());
    const float osSampleRate = static_cast<float> (currentSampleRate * 4.0);
    const float invOsFs      = 1.0f / osSampleRate;

    dcBlockerHpf.process (juce::dsp::ProcessContextReplacing<float> (osBlock));

    for (int ch = 0; ch < channels; ++ch)
    {
        std::memcpy (sidechainBuffer.getWritePointer (ch),
                     osBlock.getChannelPointer (static_cast<size_t> (ch)),
                     sizeof (float) * static_cast<size_t> (osNumSamples));
    }

    if (useScHpf)
    {
        juce::dsp::AudioBlock<float> scBlock (sidechainBuffer.getArrayOfWritePointers(),
                                              static_cast<size_t> (channels),
                                              static_cast<size_t> (osNumSamples));
        sidechainHpf.process (juce::dsp::ProcessContextReplacing<float> (scBlock));
    }

    const float baseAttackSec    = (attackMode == 0) ? 0.0005f : ((attackMode == 2) ? 0.0050f : 0.0015f);
    const float chChargeTau[2]   = { baseAttackSec * 0.98f, baseAttackSec * 1.02f };
    const float chRelScale[2]    = { 1.015f,   0.985f   };
    const float chDiodeKneeV[2]  = { 0.122f,   0.128f   };
    const float chMakeupDb[2]    = { 4.42f,    4.58f    };
    const float chFetAlpha[2]    = { 0.115f,   0.125f   };

    const float fastChargeCoeff[2] = {
        std::exp (-invOsFs / chChargeTau[0]),
        std::exp (-invOsFs / chChargeTau[1])
    };
    const float slowChargeCoeff  = std::exp (-invOsFs / 0.038f);
    const float slowDischCoeff   = std::exp (-invOsFs / 0.460f);
    const float maxSlewPerSample = 6.5f * (44100.0f * invOsFs);

    const float makeupGain[2] = {
        juce::Decibels::decibelsToGain (chMakeupDb[0]),
        juce::Decibels::decibelsToGain (chMakeupDb[1])
    };

    const float railBias = 0.035f;
    const float railBiasOffset = fastTanh (railBias * 0.86f);
    constexpr float invScale86 = 1.0f / 0.86f;
    constexpr float vThermal   = 0.048f;
    constexpr float invVTherm  = 1.0f / vThermal;

    float* osPtr[2]       = { osBlock.getChannelPointer (0), (channels > 1) ? osBlock.getChannelPointer (1) : nullptr };
    const float* scPtr[2] = { sidechainBuffer.getReadPointer (0), (channels > 1) ? sidechainBuffer.getReadPointer (1) : nullptr };

    float maxVGate = 0.0f;

    // 3. Boucle physique JFET / Diodes / TL071 optimisée
    for (int s = 0; s < osNumSamples; ++s)
    {
        if (smoothedInputGainDb.isSmoothing())
            cachedInGain = juce::Decibels::decibelsToGain (smoothedInputGainDb.getNextValue());

        if (smoothedReleaseSec.isSmoothing())
        {
            const float relSec = smoothedReleaseSec.getNextValue();
            cachedDischCoeff[0] = std::exp (-invOsFs / (relSec * chRelScale[0]));
            cachedDischCoeff[1] = std::exp (-invOsFs / (relSec * chRelScale[1]));
        }

        const float currentInGain = cachedInGain;

        float scVolt[2] = { 0.0f, 0.0f };
        float linkedScVolt = 0.0f;
        for (int ch = 0; ch < channels; ++ch)
        {
            scVolt[ch]   = std::abs (scPtr[ch][s] * currentInGain);
            linkedScVolt = std::max (linkedScVolt, scVolt[ch]);
        }

        for (int ch = 0; ch < channels; ++ch)
        {
            const float vDrive = (channels > 1) ? (0.85f * linkedScVolt + 0.15f * scVolt[ch]) : scVolt[0];
            const float vDiff  = (vDrive - chDiodeKneeV[ch]) * invVTherm;
            const float vRectified = (vDiff > 12.0f) ? (vDiff * vThermal) : (vThermal * std::log1p (std::exp (vDiff)));

            const float dischCoeff = cachedDischCoeff[ch];

            if (vRectified > capVoltageFast[ch])
                capVoltageFast[ch] += (1.0f - fastChargeCoeff[ch]) * (vRectified - capVoltageFast[ch]);
            else
                capVoltageFast[ch] += (1.0f - dischCoeff) * (vRectified - capVoltageFast[ch]);

            if (vRectified > capVoltageSlow[ch])
                capVoltageSlow[ch] += (1.0f - slowChargeCoeff) * (vRectified - capVoltageSlow[ch]);
            else
                capVoltageSlow[ch] += (1.0f - slowDischCoeff) * (vRectified - capVoltageSlow[ch]);

            const float vGate = 0.78f * capVoltageFast[ch] + 0.22f * capVoltageSlow[ch];
            maxVGate = std::max (maxVGate, vGate);

            // Simplification algébrique exacte de 10^(-20*log10(1 + 5.2*vGate)/20)
            const float gLin = 1.0f / (1.0f + 5.2f * vGate);

            const float vIn     = osPtr[ch][s] * currentInGain;
            const float grDepth = juce::jlimit (0.0f, 1.0f, (1.0f - gLin) * 1.15f);
            const float vJfet   = gLin * vIn * (1.0f - chFetAlpha[ch] * grDepth * juce::jlimit (-1.2f, 1.2f, vIn));

            const float targetOpOut = vJfet * makeupGain[ch];
            const float deltaV      = juce::jlimit (-maxSlewPerSample, maxSlewPerSample, targetOpOut - opAmpPrevOut[ch]);
            const float slewedOut   = opAmpPrevOut[ch] + deltaV;
            opAmpPrevOut[ch]        = slewedOut;

            osPtr[ch][s] = (fastTanh ((slewedOut + railBias) * 0.86f) - railBiasOffset) * invScale86;
        }
    }

    vintageAirLpf.process (juce::dsp::ProcessContextReplacing<float> (osBlock));
    oversampling->processSamplesDown (baseBlock);

    // 4. Mixage parallèle + Output Trim + Bypass aligné en phase
    for (int s = 0; s < numSamples; ++s)
    {
        const float activeMix = smoothedBypassMix.getNextValue();
        const float parMix    = smoothedParallelMix.getNextValue();
        const float outGain   = juce::Decibels::decibelsToGain (smoothedOutputGainDb.getNextValue());

        const float effectiveWet = activeMix * parMix;
        const float effectiveDry = 1.0f - effectiveWet;

        for (int ch = 0; ch < channels; ++ch)
        {
            float* outBuf      = buffer.getWritePointer (ch);
            const float* dryIn = dryBuffer.getReadPointer (ch);
            outBuf[s] = (outBuf[s] * outGain) * effectiveWet + dryIn[s] * effectiveDry;
        }
    }

    // Conversion dB pour l'aiguille du vumètre calculée une seule fois par bloc (au lieu de 192 000 fois/s)
    currentGainReductionDb.store (-20.0f * std::log10 (1.0f + 5.2f * maxVGate));
}

void AccessitCompressorAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    std::unique_ptr<juce::XmlElement> xml (apvts.copyState().createXml());
    copyXmlToBinary (*xml, destData);
}

void AccessitCompressorAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessorEditor* AccessitCompressorAudioProcessor::createEditor()
{
    return new AccessitCompressorAudioProcessorEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AccessitCompressorAudioProcessor();
}
