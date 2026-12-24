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

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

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

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        "bypass", "Bypass", false));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        "schpf", "SC HPF 85Hz", true));

    return { params.begin(), params.end() };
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

    smoothedInputGainDb.reset (osSampleRate, 0.020);
    smoothedReleaseSec.reset  (osSampleRate, 0.020);
    smoothedBypassMix.reset   (sampleRate,   0.015);

    const float normIn  = (apvts.getRawParameterValue ("input")->load() - 1.0f) / 9.0f;
    const float normRel = (apvts.getRawParameterValue ("release")->load() - 1.0f) / 9.0f;
    const float initInDb  = -12.0f + std::pow (normIn, 1.15f) * 36.0f;
    const float initRel   = 0.1f * std::pow (20.0f, normRel);
    const bool initBypass = apvts.getRawParameterValue ("bypass")->load() > 0.5f;

    smoothedInputGainDb.setCurrentAndTargetValue (initInDb);
    smoothedReleaseSec.setCurrentAndTargetValue  (initRel);
    smoothedBypassMix.setCurrentAndTargetValue   (initBypass ? 0.0f : 1.0f);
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

    // 1. Alignement temporel exact du signal Dry (Bypass) sur la latence de l'oversampling
    for (int ch = 0; ch < totalIn; ++ch)
    {
        for (int s = 0; s < numSamples; ++s)
        {
            const float inVal = buffer.getSample (ch, s);
            dryLatencyCompensator.pushSample (ch, inVal);
            dryBuffer.setSample (ch, s, dryLatencyCompensator.popSample (ch));
        }
    }

    // Loi logarithmique authentique des potentiomètres carbone 1979
    const float normIn  = (apvts.getRawParameterValue ("input")->load() - 1.0f) / 9.0f;
    const float normRel = (apvts.getRawParameterValue ("release")->load() - 1.0f) / 9.0f;
    const float targetInputDb = -12.0f + std::pow (normIn, 1.15f) * 36.0f;
    const float targetRelSec  = 0.1f * std::pow (20.0f, normRel);

    const bool isBypassed = apvts.getRawParameterValue ("bypass")->load() > 0.5f;
    const bool useScHpf   = apvts.getRawParameterValue ("schpf")->load() > 0.5f;

    smoothedInputGainDb.setTargetValue (targetInputDb);
    smoothedReleaseSec.setTargetValue  (targetRelSec);
    smoothedBypassMix.setTargetValue   (isBypassed ? 0.0f : 1.0f);

    // 2. Suréchantillonnage 4x
    juce::dsp::AudioBlock<float> baseBlock (buffer);
    juce::dsp::AudioBlock<float> osBlock = oversampling->processSamplesUp (baseBlock);

    const int osNumSamples   = static_cast<int> (osBlock.getNumSamples());
    const float osSampleRate = static_cast<float> (currentSampleRate * 4.0);

    dcBlockerHpf.process (juce::dsp::ProcessContextReplacing<float> (osBlock));

    for (int ch = 0; ch < totalIn; ++ch)
    {
        auto* dest = sidechainBuffer.getWritePointer (ch);
        const auto* src = osBlock.getChannelPointer (static_cast<size_t> (ch));
        std::memcpy (dest, src, sizeof (float) * static_cast<size_t> (osNumSamples));
    }

    if (useScHpf)
    {
        juce::dsp::AudioBlock<float> scBlock (sidechainBuffer.getArrayOfWritePointers(),
                                              static_cast<size_t> (totalIn),
                                              static_cast<size_t> (osNumSamples));
        sidechainHpf.process (juce::dsp::ProcessContextReplacing<float> (scBlock));
    }

    // Paramètres physiques des composants Bandive Accessit (1979) avec dispersion ±2% L/R
    const float chChargeTau[2]   = { 0.00147f, 0.00153f }; // Résistance série + condo tantale (attaque ~1.5 ms)
    const float chRelScale[2]    = { 1.015f,   0.985f   }; // Tolérance potar Release
    const float chDiodeKneeV[2]  = { 0.122f,   0.128f   }; // Tension seuil redresseur silicium 1N4148 (normalisée)
    const float chMakeupDb[2]    = { 4.42f,    4.58f    }; // Gain étage ampli op de sortie
    const float chFetAlpha[2]    = { 0.115f,   0.125f   }; // Non-linéarité canal JFET 2N5457/BF245

    const float fastChargeCoeff[2] = {
        std::exp (-1.0f / (osSampleRate * chChargeTau[0])),
        std::exp (-1.0f / (osSampleRate * chChargeTau[1]))
    };
    const float slowChargeCoeff = std::exp (-1.0f / (osSampleRate * 0.038f));
    const float slowDischCoeff  = std::exp (-1.0f / (osSampleRate * 0.460f));

    // Limite de vitesse de balayage (Slew Rate) de l'ampli op TL071/741 ramenée au domaine audio normalisé
    const float maxSlewPerSample = 6.5f / (osSampleRate / 44100.0f);

    const float makeupGain[2] = {
        juce::Decibels::decibelsToGain (chMakeupDb[0]),
        juce::Decibels::decibelsToGain (chMakeupDb[1])
    };

    float maxGrBlock = 0.0f;

    // 3. Simulation physique du circuit (Redresseur Diodes -> Condo Tantale -> Grille JFET -> Ampli Op TL071/741)
    for (int s = 0; s < osNumSamples; ++s)
    {
        const float currentInGain = juce::Decibels::decibelsToGain (smoothedInputGainDb.getNextValue());
        const float baseRelSec    = smoothedReleaseSec.getNextValue();

        // Tension en sortie du préampli sidechain
        float scVolt[2] = { 0.0f, 0.0f };
        float linkedScVolt = 0.0f;
        for (int ch = 0; ch < std::min (2, totalIn); ++ch)
        {
            scVolt[ch]   = std::abs (sidechainBuffer.getSample (ch, s) * currentInGain);
            linkedScVolt = std::max (linkedScVolt, scVolt[ch]);
        }

        for (int ch = 0; ch < std::min (2, totalIn); ++ch)
        {
            const float vDrive = (totalIn > 1) ? (0.85f * linkedScVolt + 0.15f * scVolt[ch]) : scVolt[0];

            // Modèle physique du redresseur à diode silicium 1N4148 (conduction exponentielle douce -> Soft Knee naturel)
            // Courant de diode I_d proportionnel à log(1 + exp((V_drive - V_knee) / V_T))
            const float vThermal = 0.048f;
            const float vDiff    = (vDrive - chDiodeKneeV[ch]) / vThermal;
            const float vRectified = (vDiff > 12.0f)
                                       ? (vDiff * vThermal)
                                       : (vThermal * std::log1p (std::exp (vDiff)));

            // Charge et décharge du condensateur tantale de contrôle de grille JFET
            const float dischCoeff = std::exp (-1.0f / (osSampleRate * (baseRelSec * chRelScale[ch])));

            if (vRectified > capVoltageFast[ch])
                capVoltageFast[ch] = fastChargeCoeff[ch] * capVoltageFast[ch] + (1.0f - fastChargeCoeff[ch]) * vRectified;
            else
                capVoltageFast[ch] = dischCoeff * capVoltageFast[ch] + (1.0f - dischCoeff) * vRectified;

            if (vRectified > capVoltageSlow[ch])
                capVoltageSlow[ch] = slowChargeCoeff * capVoltageSlow[ch] + (1.0f - slowChargeCoeff) * vRectified;
            else
                capVoltageSlow[ch] = slowDischCoeff * capVoltageSlow[ch] + (1.0f - slowDischCoeff) * vRectified;

            // Tension de grille V_GS résultante et loi d'atténuation d'usine (~6:1) du pont diviseur JFET
            const float vGate = 0.78f * capVoltageFast[ch] + 0.22f * capVoltageSlow[ch];
            const float gainReductionDb = -20.0f * std::log10 (1.0f + 5.2f * vGate);
            maxGrBlock = std::min (maxGrBlock, gainReductionDb);

            // Pont diviseur résistif + canal JFET en région ohmique (2e harmonique chaude)
            const float vIn     = osBlock.getSample (ch, s) * currentInGain;
            const float gLin    = juce::Decibels::decibelsToGain (gainReductionDb);
            const float grDepth = juce::jlimit (0.0f, 1.0f, -gainReductionDb / 18.0f);
            const float vJfet   = gLin * vIn * (1.0f - chFetAlpha[ch] * grDepth * juce::jlimit (-1.2f, 1.2f, vIn));

            // Étage ampli op de sortie TL071 / 741 alimenté en +24V DC simple :
            // 1) Limitation douce de la vitesse de balayage (Slew Rate)
            float targetOpOut = vJfet * makeupGain[ch];
            float deltaV      = juce::jlimit (-maxSlewPerSample, maxSlewPerSample, targetOpOut - opAmpPrevOut[ch]);
            float slewedOut   = opAmpPrevOut[ch] + deltaV;
            opAmpPrevOut[ch]  = slewedOut;

            // 2) Saturation asymétrique douce des rails d'alimentation 24V (masse virtuelle 12V)
            const float railBias = 0.035f;
            float vOut = (std::tanh ((slewedOut + railBias) * 0.86f) - std::tanh (railBias * 0.86f)) / 0.86f;

            osBlock.setSample (ch, s, vOut);
        }
    }

    vintageAirLpf.process (juce::dsp::ProcessContextReplacing<float> (osBlock));
    oversampling->processSamplesDown (baseBlock);

    // 4. Mixage Bypass / In aligné en phase au sample près
    for (int s = 0; s < numSamples; ++s)
    {
        const float wetMix = smoothedBypassMix.getNextValue();
        const float dryMix = 1.0f - wetMix;

        for (int ch = 0; ch < totalIn; ++ch)
        {
            const float wetSample = buffer.getSample (ch, s);
            const float drySample = dryBuffer.getSample (ch, s);
            buffer.setSample (ch, s, wetSample * wetMix + drySample * dryMix);
        }
    }

    if (isBypassed && smoothedBypassMix.getCurrentValue() < 0.01f)
        currentGainReductionDb.store (0.0f);
    else
        currentGainReductionDb.store (maxGrBlock);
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
