#include "PluginProcessor.h"
#include "PluginEditor.h"

NOCTURNEFXAudioProcessor::NOCTURNEFXAudioProcessor()
    : AudioProcessor (BusesProperties()
#if ! JucePlugin_IsMidiEffect
#if ! JucePlugin_IsSynth
        .withInput ("Input", juce::AudioChannelSet::stereo(), true)
#endif
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
#endif
      ),
      parameters (*this, nullptr, "PARAMETERS", createParameterLayout())
{
    drive = parameters.getRawParameterValue ("drive");
    tone = parameters.getRawParameterValue ("tone");
    chorusRate = parameters.getRawParameterValue ("chorusRate");
    chorusDepth = parameters.getRawParameterValue ("chorusDepth");
    chorusMix = parameters.getRawParameterValue ("chorusMix");
    delayTime = parameters.getRawParameterValue ("delayTime");
    delayFeedback = parameters.getRawParameterValue ("delayFeedback");
    delayMix = parameters.getRawParameterValue ("delayMix");
    reverbSize = parameters.getRawParameterValue ("reverbSize");
    reverbDamping = parameters.getRawParameterValue ("reverbDamping");
    reverbMix = parameters.getRawParameterValue ("reverbMix");
    output = parameters.getRawParameterValue ("output");
}

juce::AudioProcessorValueTreeState::ParameterLayout NOCTURNEFXAudioProcessor::createParameterLayout()
{
    using Float = juce::AudioParameterFloat;
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;

    p.push_back (std::make_unique<Float> ("drive", "Drive", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.18f));
    p.push_back (std::make_unique<Float> ("tone", "Tone", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.62f));
    p.push_back (std::make_unique<Float> ("chorusRate", "Chorus Rate", juce::NormalisableRange<float> (0.05f, 5.0f, 0.001f), 0.32f));
    p.push_back (std::make_unique<Float> ("chorusDepth", "Chorus Depth", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.55f));
    p.push_back (std::make_unique<Float> ("chorusMix", "Chorus Mix", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.28f));
    p.push_back (std::make_unique<Float> ("delayTime", "Delay Time", juce::NormalisableRange<float> (40.0f, 1200.0f, 1.0f), 380.0f));
    p.push_back (std::make_unique<Float> ("delayFeedback", "Delay Feedback", juce::NormalisableRange<float> (0.0f, 0.88f, 0.001f), 0.32f));
    p.push_back (std::make_unique<Float> ("delayMix", "Delay Mix", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.18f));
    p.push_back (std::make_unique<Float> ("reverbSize", "Reverb Size", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.78f));
    p.push_back (std::make_unique<Float> ("reverbDamping", "Reverb Damping", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.48f));
    p.push_back (std::make_unique<Float> ("reverbMix", "Reverb Mix", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.34f));
    p.push_back (std::make_unique<Float> ("output", "Output", juce::NormalisableRange<float> (-24.0f, 6.0f, 0.1f), 0.0f));

    return { p.begin(), p.end() };
}

void NOCTURNEFXAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32> (samplesPerBlock);
    spec.numChannels = 2;

    chorus.prepare (spec);
    chorus.setCentreDelay (18.0f);
    chorus.setFeedback (0.12f);
    chorus.setRate (*chorusRate);
    chorus.setDepth (*chorusDepth);
    chorus.setMix (*chorusMix);

    reverb.reset();
    reverbParameters.roomSize = *reverbSize;
    reverbParameters.damping = *reverbDamping;
    reverbParameters.wetLevel = *reverbMix;
    reverbParameters.dryLevel = 1.0f - *reverbMix;
    reverbParameters.width = 1.0f;
    reverbParameters.freezeMode = 0.0f;
    reverb.setParameters (reverbParameters);

    const auto delayCapacity = static_cast<size_t> (sampleRate * 1.5) + 2;
    for (auto& line : delayLines)
        line.assign (delayCapacity, 0.0f);
    delayWritePositions = { 0, 0 };
}

void NOCTURNEFXAudioProcessor::releaseResources()
{
    chorus.reset();
    reverb.reset();
    for (auto& line : delayLines)
        std::fill (line.begin(), line.end(), 0.0f);
}

void NOCTURNEFXAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const auto numChannels = juce::jmin (2, getTotalNumOutputChannels());
    const auto numSamples = buffer.getNumSamples();

    for (int ch = getTotalNumInputChannels(); ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear (ch, 0, numSamples);

    const float driveAmount = 1.0f + (*drive * 11.0f);
    const float toneAmount = 0.15f + (*tone * 0.85f);
    const float outputGain = juce::Decibels::decibelsToGain (output->load());

    // Preamp: gentle asymmetric saturation with a simple tone-dependent brightness control.
    for (int ch = 0; ch < numChannels; ++ch)
    {
        auto* data = buffer.getWritePointer (ch);
        float lowState = 0.0f;
        const float lowCoefficient = 0.015f + (toneAmount * 0.35f);
        for (int i = 0; i < numSamples; ++i)
        {
            const float x = data[i] * driveAmount;
            const float saturated = std::tanh (x) * (1.0f + 0.12f * std::tanh (x * 0.5f));
            lowState += lowCoefficient * (saturated - lowState);
            data[i] = lowState * 0.65f + saturated * 0.35f;
        }
    }

    chorus.setRate (*chorusRate);
    chorus.setDepth (*chorusDepth);
    chorus.setMix (*chorusMix);
    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);
    chorus.process (context);

    const int delayLength = juce::jlimit (1, static_cast<int> (delayLines[0].size()) - 1,
        static_cast<int> (currentSampleRate * (*delayTime) / 1000.0f));
    const float feedback = *delayFeedback;
    const float wet = *delayMix;

    for (int ch = 0; ch < numChannels; ++ch)
    {
        auto* data = buffer.getWritePointer (ch);
        auto& line = delayLines[static_cast<size_t> (ch)];
        int& writePos = delayWritePositions[static_cast<size_t> (ch)];
        for (int i = 0; i < numSamples; ++i)
        {
            const int readPos = (writePos - delayLength + static_cast<int> (line.size())) % static_cast<int> (line.size());
            const float delayed = line[static_cast<size_t> (readPos)];
            const float dry = data[i];
            line[static_cast<size_t> (writePos)] = dry + delayed * feedback;
            data[i] = dry * (1.0f - wet) + delayed * wet;
            writePos = (writePos + 1) % static_cast<int> (line.size());
        }
    }

    reverbParameters.roomSize = *reverbSize;
    reverbParameters.damping = *reverbDamping;
    reverbParameters.wetLevel = *reverbMix;
    reverbParameters.dryLevel = 1.0f - *reverbMix;
    reverbParameters.width = 1.0f;
    reverbParameters.freezeMode = 0.0f;
    reverb.setParameters (reverbParameters);
    // JUCE's dsp::Reverb processes an AudioBlock through its ProcessContext API.
    juce::dsp::AudioBlock<float> reverbBlock (buffer);
    juce::dsp::ProcessContextReplacing<float> reverbContext (reverbBlock);
    reverb.process (reverbContext);

    buffer.applyGain (outputGain);
}

juce::AudioProcessorEditor* NOCTURNEFXAudioProcessor::createEditor()
{
    return new juce::GenericAudioProcessorEditor (*this);
}

void NOCTURNEFXAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void NOCTURNEFXAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName (parameters.state.getType()))
        parameters.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new NOCTURNEFXAudioProcessor();
}
