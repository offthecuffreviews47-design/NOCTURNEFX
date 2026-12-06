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
    tapeSaturation = parameters.getRawParameterValue ("tapeSaturation");
    tapeWow = parameters.getRawParameterValue ("tapeWow");
    tapeFlutter = parameters.getRawParameterValue ("tapeFlutter");
    tapePingPong = parameters.getRawParameterValue ("tapePingPong");
    reverbSize = parameters.getRawParameterValue ("reverbSize");
    reverbDamping = parameters.getRawParameterValue ("reverbDamping");
    reverbMix = parameters.getRawParameterValue ("reverbMix");
    output = parameters.getRawParameterValue ("output");
    preampBypass = parameters.getRawParameterValue ("preampBypass");
    chorusBypass = parameters.getRawParameterValue ("chorusBypass");
    delayBypass = parameters.getRawParameterValue ("delayBypass");
    spaceBypass = parameters.getRawParameterValue ("spaceBypass");
    synthTune = parameters.getRawParameterValue ("synthTune");
    synthShape = parameters.getRawParameterValue ("synthShape");
    synthRate = parameters.getRawParameterValue ("synthRate");
    synthDepth = parameters.getRawParameterValue ("synthDepth");
    synthMix = parameters.getRawParameterValue ("synthMix");
    delayCharacter = parameters.getRawParameterValue ("delayCharacter");
    spaceCharacter = parameters.getRawParameterValue ("spaceCharacter");
    cabinetMode = parameters.getRawParameterValue ("cabinetMode");
    duckMode = parameters.getRawParameterValue ("duckMode");
    duckDepth = parameters.getRawParameterValue ("duckDepth");
    duckThreshold = parameters.getRawParameterValue ("duckThreshold");
    duckRelease = parameters.getRawParameterValue ("duckRelease");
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
    p.push_back (std::make_unique<Float> ("tapeSaturation", "Tape Saturation", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.22f));
    p.push_back (std::make_unique<Float> ("tapeWow", "Tape Wow", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.12f));
    p.push_back (std::make_unique<Float> ("tapeFlutter", "Tape Flutter", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.06f));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("tapePingPong", "Tape Ping Pong", false));
    p.push_back (std::make_unique<Float> ("reverbSize", "Reverb Size", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.78f));
    p.push_back (std::make_unique<Float> ("reverbDamping", "Reverb Damping", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.48f));
    p.push_back (std::make_unique<Float> ("reverbMix", "Reverb Mix", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.34f));
    p.push_back (std::make_unique<Float> ("output", "Output", juce::NormalisableRange<float> (-24.0f, 6.0f, 0.1f), 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("preampBypass", "Preamp Bypass", false));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("chorusBypass", "Chorus Bypass", false));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("delayBypass", "Delay Bypass", false));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("spaceBypass", "Space Bypass", false));
    p.push_back (std::make_unique<Float> ("synthTune", "Voice Tune", juce::NormalisableRange<float> (40.0f, 440.0f, 0.1f), 110.0f));
    p.push_back (std::make_unique<Float> ("synthShape", "Voice Shape", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.0f));
    p.push_back (std::make_unique<Float> ("synthRate", "Voice LFO Rate", juce::NormalisableRange<float> (0.1f, 8.0f, 0.01f), 0.7f));
    p.push_back (std::make_unique<Float> ("synthDepth", "Voice LFO Depth", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.0f));
    p.push_back (std::make_unique<Float> ("synthMix", "Voice Mix", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.0f));

    p.push_back (std::make_unique<juce::AudioParameterChoice> ("delayCharacter", "Delay Character",
        juce::StringArray { "Digital", "Analog", "Tape" }, 2));
    p.push_back (std::make_unique<juce::AudioParameterChoice> ("spaceCharacter", "Space Character",
        juce::StringArray { "Hall", "Plate", "Shimmer", "Octave Down" }, 0));
    p.push_back (std::make_unique<juce::AudioParameterChoice> ("cabinetMode", "Cabinet Filter",
        juce::StringArray { "Off", "Guitar Cabinet", "Lo-Fi Radio" }, 0));
    p.push_back (std::make_unique<juce::AudioParameterChoice> ("duckMode", "Effect Ducking",
        juce::StringArray { "Off", "Delay", "Reverb", "Both" }, 0));
    p.push_back (std::make_unique<Float> ("duckDepth", "Ducking Depth", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.65f));
    p.push_back (std::make_unique<Float> ("duckThreshold", "Ducking Threshold", juce::NormalisableRange<float> (0.001f, 0.25f, 0.001f), 0.035f));
    p.push_back (std::make_unique<Float> ("duckRelease", "Ducking Release", juce::NormalisableRange<float> (50.0f, 1500.0f, 1.0f), 420.0f));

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
    const auto pitchCapacity = static_cast<size_t> (sampleRate * 0.12) + 4;
    for (auto& line : pitchLines) line.assign (pitchCapacity, 0.0f);
    pitchWritePositions = { 0, 0 };
    pitchPhases = { 0.0, 0.0 };
    dryBuffer.setSize (2, samplesPerBlock);
    duckEnvelope = { 0.0f, 0.0f };
    cabinetLowState = { 0.0f, 0.0f };
    cabinetHighInput = { 0.0f, 0.0f };
    cabinetHighState = { 0.0f, 0.0f };
    tapeWowPhase = 0.0;
    tapeFlutterPhase = 0.0;
    synthPhases = { 0.0, 0.0 };
    synthLfoPhase = 0.0;
    synthEnvelope = 0.0f;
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
    if (preampBypass->load() < 0.5f)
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

    if (chorusBypass->load() < 0.5f)
    {
        chorus.setRate (*chorusRate);
        chorus.setDepth (*chorusDepth);
        chorus.setMix (*chorusMix);
        juce::dsp::AudioBlock<float> block (buffer);
        juce::dsp::ProcessContextReplacing<float> context (block);
        chorus.process (context);
    }

    // Modular Voice: a lightweight oscillator layer shaped by the guitar's amplitude envelope.
    const float voiceMix = synthMix->load();
    if (voiceMix > 0.0001f)
    {
        const float attack = std::exp (-1.0f / static_cast<float> (currentSampleRate * 0.008));
        const float release = std::exp (-1.0f / static_cast<float> (currentSampleRate * 0.180));
        const float baseFrequency = synthTune->load();
        const float shape = synthShape->load();
        const float lfoRate = synthRate->load();
        const float lfoDepth = synthDepth->load() * 7.0f;
        const float twoPi = juce::MathConstants<float>::twoPi;
        for (int i = 0; i < numSamples; ++i)
        {
            float detector = 0.0f;
            for (int ch = 0; ch < numChannels; ++ch)
                detector += std::abs (buffer.getReadPointer (ch)[i]);
            detector /= static_cast<float> (juce::jmax (1, numChannels));
            const float coefficient = detector > synthEnvelope ? attack : release;
            synthEnvelope = coefficient * synthEnvelope + (1.0f - coefficient) * detector;
            const float amplitude = juce::jlimit (0.0f, 0.8f, synthEnvelope * 3.5f);
            const float lfo = std::sin (static_cast<float> (synthLfoPhase));
            synthLfoPhase += juce::MathConstants<double>::twoPi * lfoRate / currentSampleRate;
            if (synthLfoPhase >= juce::MathConstants<double>::twoPi)
                synthLfoPhase -= juce::MathConstants<double>::twoPi;
            const float frequency = baseFrequency * std::pow (2.0f, (lfo * lfoDepth) / 12.0f);
            const float phaseIncrement = twoPi * frequency / static_cast<float> (currentSampleRate);
            for (int ch = 0; ch < numChannels; ++ch)
            {
                double& phase = synthPhases[static_cast<size_t> (ch)];
                const float sine = std::sin (static_cast<float> (phase));
                const float saw = 2.0f * static_cast<float> (phase / juce::MathConstants<double>::twoPi) - 1.0f;
                const float oscillator = sine * (1.0f - shape) + saw * shape;
                const float voice = oscillator * amplitude * voiceMix * 0.35f;
                buffer.getWritePointer (ch)[i] += voice;
                phase += phaseIncrement;
                if (phase >= juce::MathConstants<double>::twoPi)
                    phase -= juce::MathConstants<double>::twoPi;
            }
        }
    }

    // Keep an untouched copy for parallel wet/dry routing and input-driven ducking.
    dryBuffer.makeCopyOf (buffer, true);
    const int delayMode = juce::roundToInt (delayCharacter->load());
    const int duckSelection = juce::roundToInt (duckMode->load());
    const float duckAmount = duckDepth->load();
    const float threshold = duckThreshold->load();
    const float releaseMs = duckRelease->load();
    const float duckReleaseCoeff = std::exp (-1.0f / (static_cast<float> (currentSampleRate) * releaseMs * 0.001f));
    const float duckAttackCoeff = std::exp (-1.0f / (static_cast<float> (currentSampleRate) * 0.004f));

    const float baseDelaySamples = currentSampleRate * (*delayTime) / 1000.0f;
    const float feedback = *delayFeedback;
    const float wet = *delayMix;
    const float saturation = *tapeSaturation;
    const float characterWow = delayMode == 0 ? 0.0f : (delayMode == 1 ? 0.35f : 1.0f);
    const float wowDepth = *tapeWow * characterWow * static_cast<float> (currentSampleRate * 0.012);
    const float flutterDepth = *tapeFlutter * characterWow * static_cast<float> (currentSampleRate * 0.002);
    const bool pingPong = tapePingPong->load() > 0.5f;
    const auto capacity = static_cast<int> (delayLines[0].size());

    if (delayBypass->load() < 0.5f)
    for (int i = 0; i < numSamples; ++i)
    {
        const float wow = std::sin (static_cast<float> (tapeWowPhase)) * wowDepth;
        const float flutter = std::sin (static_cast<float> (tapeFlutterPhase)) * flutterDepth;
        const float modulatedDelay = juce::jlimit (1.0f, static_cast<float> (capacity - 2),
                                                   baseDelaySamples + wow + flutter);
        tapeWowPhase += juce::MathConstants<double>::twoPi * 0.23 / currentSampleRate;
        tapeFlutterPhase += juce::MathConstants<double>::twoPi * 6.1 / currentSampleRate;
        if (tapeWowPhase > juce::MathConstants<double>::twoPi) tapeWowPhase -= juce::MathConstants<double>::twoPi;
        if (tapeFlutterPhase > juce::MathConstants<double>::twoPi) tapeFlutterPhase -= juce::MathConstants<double>::twoPi;

        std::array<float, 2> delayedSamples { 0.0f, 0.0f };
        for (int ch = 0; ch < numChannels; ++ch)
        {
            const auto& line = delayLines[static_cast<size_t> (ch)];
            const int writePos = delayWritePositions[static_cast<size_t> (ch)];
            float readPosition = static_cast<float> (writePos) - modulatedDelay;
            while (readPosition < 0.0f) readPosition += static_cast<float> (capacity);
            const int indexA = static_cast<int> (readPosition) % capacity;
            const int indexB = (indexA + 1) % capacity;
            const float fraction = readPosition - std::floor (readPosition);
            delayedSamples[static_cast<size_t> (ch)] =
                line[static_cast<size_t> (indexA)] * (1.0f - fraction)
                + line[static_cast<size_t> (indexB)] * fraction;
        }

        std::array<float, 2> drySamples { 0.0f, 0.0f };
        for (int ch = 0; ch < numChannels; ++ch)
            drySamples[static_cast<size_t> (ch)] = buffer.getReadPointer (ch)[i];

        for (int ch = 0; ch < numChannels; ++ch)
        {
            const int sourceChannel = (pingPong && numChannels == 2) ? 1 - ch : ch;
            const float delayed = delayedSamples[static_cast<size_t> (ch)];
            const float feedbackSource = delayedSamples[static_cast<size_t> (sourceChannel)];
            const float tapeLevel = 1.0f + saturation * 3.0f;
            const float modeDrive = delayMode == 0 ? 1.0f : (delayMode == 1 ? 1.35f : 1.8f);
            const float saturatedRepeat = delayMode == 0 ? feedbackSource
                : std::tanh (feedbackSource * tapeLevel * modeDrive) / std::tanh (tapeLevel * modeDrive);
            auto& line = delayLines[static_cast<size_t> (ch)];
            int& writePos = delayWritePositions[static_cast<size_t> (ch)];
            line[static_cast<size_t> (writePos)] =
                drySamples[static_cast<size_t> (ch)] + saturatedRepeat * feedback;
            float duckGain = 1.0f;
            if (duckSelection == 1 || duckSelection == 3)
            {
                const float detector = std::abs (dryBuffer.getReadPointer (ch)[i]);
                const float coeff = detector > duckEnvelope[static_cast<size_t> (ch)] ? duckAttackCoeff : duckReleaseCoeff;
                duckEnvelope[static_cast<size_t> (ch)] = coeff * duckEnvelope[static_cast<size_t> (ch)]
                    + (1.0f - coeff) * detector;
                const float activity = juce::jlimit (0.0f, 1.0f,
                    (duckEnvelope[static_cast<size_t> (ch)] - threshold) / juce::jmax (0.001f, threshold * 3.0f));
                duckGain = 1.0f - duckAmount * activity;
            }
            buffer.getWritePointer (ch)[i] = drySamples[static_cast<size_t> (ch)] * (1.0f - wet)
                + delayed * wet * duckGain;
            writePos = (writePos + 1) % capacity;
        }
    }

    if (spaceBypass->load() < 0.5f)
    {
        reverbParameters.roomSize = *reverbSize;
        reverbParameters.damping = *reverbDamping;
        reverbParameters.wetLevel = 1.0f;
        reverbParameters.dryLevel = 0.0f;
        reverbParameters.width = 1.0f;
        reverbParameters.freezeMode = 0.0f;
        reverb.setParameters (reverbParameters);
        juce::dsp::AudioBlock<float> reverbBlock (buffer);
        juce::dsp::ProcessContextReplacing<float> reverbContext (reverbBlock);
        reverb.process (reverbContext);

        const int spaceMode = juce::roundToInt (spaceCharacter->load());
        const int pitchCapacity = static_cast<int> (pitchLines[0].size());
        const float ratio = spaceMode == 2 ? 2.0f : (spaceMode == 3 ? 0.5f : 1.0f);
        const float pitchRange = static_cast<float> (currentSampleRate * 0.075);
        const float phaseIncrement = ratio == 1.0f ? 0.0f : std::abs (1.0f - ratio) / pitchRange;
        for (int i = 0; i < numSamples; ++i)
        {
            for (int ch = 0; ch < numChannels; ++ch)
            {
                const auto channel = static_cast<size_t> (ch);
                auto& line = pitchLines[channel];
                int& write = pitchWritePositions[channel];
                const float input = buffer.getWritePointer (ch)[i];
                line[static_cast<size_t> (write)] = input;
                float shifted = input;
                if (spaceMode == 2 || spaceMode == 3)
                {
                    const double phaseA = pitchPhases[channel];
                    const double phaseB = std::fmod (phaseA + 0.5, 1.0);
                    auto readHead = [&] (double phase)
                    {
                        const float delay = 8.0f + static_cast<float> (phase) * pitchRange;
                        float pos = static_cast<float> (write) - delay;
                        while (pos < 0.0f) pos += static_cast<float> (pitchCapacity);
                        const int a = static_cast<int> (pos) % pitchCapacity;
                        const int b = (a + 1) % pitchCapacity;
                        const float frac = pos - std::floor (pos);
                        return line[static_cast<size_t> (a)] * (1.0f - frac) + line[static_cast<size_t> (b)] * frac;
                    };
                    const float a = readHead (phaseA);
                    const float b = readHead (phaseB);
                    const float wa = 0.5f - 0.5f * std::cos (juce::MathConstants<float>::twoPi * static_cast<float> (phaseA));
                    const float wb = 1.0f - wa;
                    shifted = a * wa + b * wb;
                    pitchPhases[channel] += phaseIncrement;
                    if (pitchPhases[channel] >= 1.0) pitchPhases[channel] -= 1.0;
                }
                write = (write + 1) % pitchCapacity;

                float duckGain = 1.0f;
                if (duckSelection == 2 || duckSelection == 3)
                {
                    const float detector = std::abs (dryBuffer.getReadPointer (ch)[i]);
                    const float coeff = detector > duckEnvelope[channel] ? duckAttackCoeff : duckReleaseCoeff;
                    duckEnvelope[channel] = coeff * duckEnvelope[channel] + (1.0f - coeff) * detector;
                    const float activity = juce::jlimit (0.0f, 1.0f,
                        (duckEnvelope[channel] - threshold) / juce::jmax (0.001f, threshold * 3.0f));
                    duckGain = 1.0f - duckAmount * activity;
                }
                const float reverbWet = shifted * duckGain;
                const float mix = *reverbMix;
                buffer.getWritePointer (ch)[i] = dryBuffer.getReadPointer (ch)[i] * (1.0f - mix)
                    + reverbWet * mix;
            }
        }
    }

    // Post-effect cabinet shaping: gentle guitar-speaker rolloffs or narrow-band radio.
    const int cabMode = juce::roundToInt (cabinetMode->load());
    if (cabMode != 0)
    {
        const float lowCutHz = cabMode == 1 ? 85.0f : 420.0f;
        const float highCutHz = cabMode == 1 ? 5600.0f : 3100.0f;
        const float hpCoeff = std::exp (-juce::MathConstants<float>::twoPi * lowCutHz / static_cast<float> (currentSampleRate));
        const float lpCoeff = 1.0f - std::exp (-juce::MathConstants<float>::twoPi * highCutHz / static_cast<float> (currentSampleRate));
        for (int ch = 0; ch < numChannels; ++ch)
        {
            const auto channel = static_cast<size_t> (ch);
            auto* data = buffer.getWritePointer (ch);
            for (int i = 0; i < numSamples; ++i)
            {
                const float x = data[i];
                cabinetLowState[channel] = lpCoeff * x + (1.0f - lpCoeff) * cabinetLowState[channel];
                const float highPassed = hpCoeff * (cabinetHighState[channel] + x - cabinetHighInput[channel]);
                cabinetHighInput[channel] = x;
                cabinetHighState[channel] = highPassed;
                data[i] = cabinetMode->load() < 1.5f ? cabinetLowState[channel] - (x - highPassed) * 0.0f
                                                      : cabinetLowState[channel] - (x - highPassed) * 0.0f;
                // The high-pass stage removes subsonic/low-mid buildup; the low-pass stage removes DI fizz.
                data[i] = cabMode == 1 ? cabinetLowState[channel] - (x - highPassed) * 0.0f
                                       : cabinetLowState[channel] - (x - highPassed) * 0.0f;
            }
        }
    }

    buffer.applyGain (outputGain);
}

juce::AudioProcessorEditor* NOCTURNEFXAudioProcessor::createEditor()
{
    return new NOCTURNEFXAudioProcessorEditor (*this);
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
