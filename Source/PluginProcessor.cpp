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
    chorusMode = parameters.getRawParameterValue ("chorusMode");
    flangerRate = parameters.getRawParameterValue ("flangerRate");
    flangerDepth = parameters.getRawParameterValue ("flangerDepth");
    flangerFeedback = parameters.getRawParameterValue ("flangerFeedback");
    flangerMix = parameters.getRawParameterValue ("flangerMix");
    flangerBypass = parameters.getRawParameterValue ("flangerBypass");
    compressorAmount = parameters.getRawParameterValue ("compressorAmount");
    compressorBypass = parameters.getRawParameterValue ("compressorBypass");
    tremoloRate = parameters.getRawParameterValue ("tremoloRate");
    tremoloDepth = parameters.getRawParameterValue ("tremoloDepth");
    tremoloBypass = parameters.getRawParameterValue ("tremoloBypass");
    eqLow = parameters.getRawParameterValue ("eqLow");
    eqMid = parameters.getRawParameterValue ("eqMid");
    eqHigh = parameters.getRawParameterValue ("eqHigh");
    eqBypass = parameters.getRawParameterValue ("eqBypass");
    overdriveGain = parameters.getRawParameterValue ("overdriveGain");
    overdriveTone = parameters.getRawParameterValue ("overdriveTone");
    overdriveBypass = parameters.getRawParameterValue ("overdriveBypass");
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
    reverbType = parameters.getRawParameterValue ("reverbType");
    output = parameters.getRawParameterValue ("output");
    preampBypass = parameters.getRawParameterValue ("preampBypass");
    voiceBypass = parameters.getRawParameterValue ("voiceBypass");
    chorusBypass = parameters.getRawParameterValue ("chorusBypass");
    delayBypass = parameters.getRawParameterValue ("delayBypass");
    spaceBypass = parameters.getRawParameterValue ("spaceBypass");
    synthTune = parameters.getRawParameterValue ("synthTune");
    synthShape = parameters.getRawParameterValue ("synthShape");
    synthRate = parameters.getRawParameterValue ("synthRate");
    synthDepth = parameters.getRawParameterValue ("synthDepth");
    synthMix = parameters.getRawParameterValue ("synthMix");
#if defined(__x86_64__) && JUCE_MAC
    synthMode = parameters.getRawParameterValue ("synthMode");
    synthOutputGain = parameters.getRawParameterValue ("synthOutputGain");
#endif
    delayCharacter = parameters.getRawParameterValue ("delayCharacter");
    spaceCharacter = parameters.getRawParameterValue ("spaceCharacter");
    cabinetMode = parameters.getRawParameterValue ("cabinetMode");
    duckMode = parameters.getRawParameterValue ("duckMode");
    duckDepth = parameters.getRawParameterValue ("duckDepth");
    duckThreshold = parameters.getRawParameterValue ("duckThreshold");
    duckRelease = parameters.getRawParameterValue ("duckRelease");
    bassMode = parameters.getRawParameterValue ("bassMode");
    bassMix = parameters.getRawParameterValue ("bassMix");
    bassDrive = parameters.getRawParameterValue ("bassDrive");
    combMode = parameters.getRawParameterValue ("combMode");
    combMix = parameters.getRawParameterValue ("combMix");
    combTune = parameters.getRawParameterValue ("combTune");
    spaceTailMode = parameters.getRawParameterValue ("spaceTailMode");
    gateThreshold = parameters.getRawParameterValue ("gateThreshold");
    gateHold = parameters.getRawParameterValue ("gateHold");
    preampVoice = parameters.getRawParameterValue ("preampVoice");
    transientAmount = parameters.getRawParameterValue ("transientAmount");
    freezeEnabled = parameters.getRawParameterValue ("freezeEnabled");
    modulationLink = parameters.getRawParameterValue ("modulationLink");
    modulationAmount = parameters.getRawParameterValue ("modulationAmount");
    modulationSpeed = parameters.getRawParameterValue ("modulationSpeed");
    modulationCharacter = parameters.getRawParameterValue ("modulationCharacter");
    modulationTarget = parameters.getRawParameterValue ("modulationTarget");
    cassetteMode = parameters.getRawParameterValue ("cassetteMode");
    heavyAmpDrive = parameters.getRawParameterValue ("heavyAmpDrive");
    heavyAmpTone = parameters.getRawParameterValue ("heavyAmpTone");
    heavyAmpCharacter = parameters.getRawParameterValue ("heavyAmpCharacter");
    heavyFuzzDrive = parameters.getRawParameterValue ("heavyFuzzDrive");
    heavyFuzzBlend = parameters.getRawParameterValue ("heavyFuzzBlend");
    heavyFuzzCharacter = parameters.getRawParameterValue ("heavyFuzzCharacter");
    heavyFuzzModel = parameters.getRawParameterValue ("heavyFuzzModel");
    heavyFuzzTone = parameters.getRawParameterValue ("heavyFuzzTone");
    heavyFuzzTightness = parameters.getRawParameterValue ("heavyFuzzTightness");
    heavyCabinetTone = parameters.getRawParameterValue ("heavyCabinetTone");
    heavyDoomWeight = parameters.getRawParameterValue ("heavyDoomWeight");
    heavyDoomDensity = parameters.getRawParameterValue ("heavyDoomDensity");
    heavyGateThreshold = parameters.getRawParameterValue ("heavyGateThreshold");
    heavyAmpBypass = parameters.getRawParameterValue ("heavyAmpBypass");
    heavyFuzzBypass = parameters.getRawParameterValue ("heavyFuzzBypass");
    heavyCabinetBypass = parameters.getRawParameterValue ("heavyCabinetBypass");
    heavyEnabled = parameters.getRawParameterValue ("heavyEnabled");
    heavyRouting = parameters.getRawParameterValue ("heavyRouting");
    heavyMix = parameters.getRawParameterValue ("heavyMix");
    cabinetIrEnabled = parameters.getRawParameterValue ("cabinetIrEnabled");
    namModelEnabled = parameters.getRawParameterValue ("namModelEnabled");
    cabinetIrPath = parameters.state.getProperty ("cabinetIrPath").toString();
}

juce::AudioProcessorValueTreeState::ParameterLayout NOCTURNEFXAudioProcessor::createParameterLayout()
{
    using Float = juce::AudioParameterFloat;
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;

    p.push_back (std::make_unique<juce::AudioParameterBool> ("cabinetIrEnabled", "User Cabinet IR", false));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("namModelEnabled", "NAM Amp Model Enabled", false));
    p.push_back (std::make_unique<Float> ("drive", "Drive", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.18f));
    p.push_back (std::make_unique<Float> ("tone", "Tone", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.62f));
    p.push_back (std::make_unique<Float> ("chorusRate", "Chorus Rate", juce::NormalisableRange<float> (0.05f, 5.0f, 0.001f), 0.32f));
    p.push_back (std::make_unique<Float> ("chorusDepth", "Chorus Depth", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.55f));
    p.push_back (std::make_unique<Float> ("chorusMix", "Chorus Mix", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.28f));
    // Appended as a new parameter so all existing automation IDs and presets remain valid.
    p.push_back (std::make_unique<juce::AudioParameterChoice> ("chorusMode", "Chorus Mode",
        juce::StringArray { "CE-2 Standard", "CE-1 Chorus", "CE-1 Vibrato" }, 0));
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
    p.push_back (std::make_unique<juce::AudioParameterBool> ("preampBypass", "Preamp Bypass", true));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("chorusBypass", "Chorus Bypass", false));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("delayBypass", "Delay Bypass", false));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("spaceBypass", "Space Bypass", false));
    p.push_back (std::make_unique<Float> ("synthTune", "Voice Tune", juce::NormalisableRange<float> (40.0f, 440.0f, 0.1f),
#if defined(__x86_64__) && JUCE_MAC
        240.0f));
#else
        110.0f));
#endif
    p.push_back (std::make_unique<Float> ("synthShape", "Voice Shape", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.0f));
    p.push_back (std::make_unique<Float> ("synthRate", "Voice LFO Rate", juce::NormalisableRange<float> (0.1f, 8.0f, 0.01f), 0.7f));
    p.push_back (std::make_unique<Float> ("synthDepth", "Voice LFO Depth", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.0f));
    p.push_back (std::make_unique<Float> ("synthMix", "Voice Mix", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f),
#if defined(__x86_64__) && JUCE_MAC
        0.45f));
#else
        0.0f));
#endif

    p.push_back (std::make_unique<juce::AudioParameterChoice> ("delayCharacter", "Delay Character",
        juce::StringArray { "Digital", "Analog", "Tape" }, 2));
    p.push_back (std::make_unique<juce::AudioParameterChoice> ("spaceCharacter", "Space Character",
        juce::StringArray { "Hall", "Plate", "Shimmer", "Octave Down" }, 0));
    p.push_back (std::make_unique<juce::AudioParameterChoice> ("cabinetMode", "Cabinet Filter",
        juce::StringArray { "Off", "Solid-State 2x12", "Dark 4x12", "Lo-Fi Radio" }, 0));
    p.push_back (std::make_unique<juce::AudioParameterChoice> ("duckMode", "Effect Ducking",
        juce::StringArray { "Off", "Delay", "Reverb", "Both" }, 0));
    p.push_back (std::make_unique<Float> ("duckDepth", "Ducking Depth", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.65f));
    p.push_back (std::make_unique<Float> ("duckThreshold", "Ducking Threshold", juce::NormalisableRange<float> (0.001f, 0.25f, 0.001f), 0.035f));
    p.push_back (std::make_unique<Float> ("duckRelease", "Ducking Release", juce::NormalisableRange<float> (50.0f, 1500.0f, 1.0f), 420.0f));
    p.push_back (std::make_unique<juce::AudioParameterChoice> ("bassMode", "Bass VI Doubler", juce::StringArray { "Off", "Octave Down" }, 0));
    p.push_back (std::make_unique<Float> ("bassMix", "Bass Voice Mix", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.35f));
    p.push_back (std::make_unique<Float> ("bassDrive", "Bass Voice Drive", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.12f));
    p.push_back (std::make_unique<juce::AudioParameterChoice> ("combMode", "Cold-Wave Resonator", juce::StringArray { "Off", "Root", "Fifth", "Octave", "Manual" }, 0));
    p.push_back (std::make_unique<Float> ("combMix", "Resonator Mix", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.18f));
    p.push_back (std::make_unique<Float> ("combTune", "Resonator Tune", juce::NormalisableRange<float> (70.0f, 900.0f, 1.0f), 220.0f));
    p.push_back (std::make_unique<juce::AudioParameterChoice> ("spaceTailMode", "Space Tail", juce::StringArray { "Standard", "Gated", "Reverse Bloom" }, 0));
    p.push_back (std::make_unique<Float> ("gateThreshold", "Gate Threshold", juce::NormalisableRange<float> (0.001f, 0.2f, 0.001f), 0.018f));
    p.push_back (std::make_unique<Float> ("gateHold", "Gate Hold", juce::NormalisableRange<float> (20.0f, 900.0f, 1.0f), 260.0f));
    p.push_back (std::make_unique<juce::AudioParameterChoice> ("preampVoice", "Preamp Voice", juce::StringArray { "Neutral", "Solid-State", "BBD Dark" }, 1));
    p.push_back (std::make_unique<Float> ("transientAmount", "Pick Bite", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.18f));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("freezeEnabled", "Nocturne Sustain Freeze", false));
    p.push_back (std::make_unique<juce::AudioParameterChoice> ("modulationLink", "Dynamic Mod Link", juce::StringArray { "Off", "Subtle", "Strong" }, 0));
    // New unified modulation macros are host-automatable now; the plugin panel remains unchanged.
    p.push_back (std::make_unique<Float> ("modulationAmount", "Modulation Amount", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.25f));
    p.push_back (std::make_unique<Float> ("modulationSpeed", "Modulation Speed", juce::NormalisableRange<float> (0.05f, 2.0f, 0.001f), 0.5f));
    p.push_back (std::make_unique<juce::AudioParameterChoice> ("modulationCharacter", "Modulation Character", juce::StringArray { "Smooth", "Vintage", "Unstable", "Warped", "Random" }, 0));
    p.push_back (std::make_unique<juce::AudioParameterChoice> ("modulationTarget", "Modulation Target", juce::StringArray { "Chorus", "Delay", "Reverb", "Filter", "Combined" }, 4));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("cassetteMode", "Cassette Output", false));

    // Independent four-control flanger; appended to preserve existing host parameter order.
    p.push_back (std::make_unique<Float> ("flangerRate", "Flanger Rate", juce::NormalisableRange<float> (0.05f, 5.0f, 0.001f), 0.32f));
    p.push_back (std::make_unique<Float> ("flangerDepth", "Flanger Depth", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.55f));
    p.push_back (std::make_unique<Float> ("flangerFeedback", "Flanger Feedback", juce::NormalisableRange<float> (0.0f, 0.90f, 0.001f), 0.28f));
    p.push_back (std::make_unique<Float> ("flangerMix", "Flanger Mix", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.30f));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("flangerBypass", "Flanger Bypass", false));

    // Simple one-knob compressor; bypassed by default to preserve existing presets.
    p.push_back (std::make_unique<Float> ("compressorAmount", "Compressor Amount", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.45f));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("compressorBypass", "Compressor Bypass", true));
    // Additional effects are appended to preserve every existing host parameter ID and index.
    p.push_back (std::make_unique<Float> ("tremoloRate", "Tremolo Rate", juce::NormalisableRange<float> (0.1f, 12.0f, 0.01f), 4.0f));
    p.push_back (std::make_unique<Float> ("tremoloDepth", "Tremolo Depth", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.35f));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("tremoloBypass", "Tremolo Bypass", true));
    p.push_back (std::make_unique<Float> ("eqLow", "EQ Low", juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), 0.0f));
    p.push_back (std::make_unique<Float> ("eqMid", "EQ Mid", juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), 0.0f));
    p.push_back (std::make_unique<Float> ("eqHigh", "EQ High", juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("eqBypass", "EQ Bypass", true));
    p.push_back (std::make_unique<Float> ("overdriveGain", "Overdrive Drive", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.25f));
    p.push_back (std::make_unique<Float> ("overdriveTone", "Overdrive Tone", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.55f));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("overdriveBypass", "Overdrive Bypass", true));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("voiceBypass", "Modular Voice Bypass", true));
    // Appended to preserve the parameter order of existing sessions and automation.
    p.push_back (std::make_unique<juce::AudioParameterChoice> ("reverbType", "Reverb Type",
        juce::StringArray { "Room", "Chamber", "Plate", "Hall", "Cathedral", "Dark Hall", "Spring", "Ambience" }, 3));

    // Dedicated high-gain section. All three processing blocks start bypassed.
    p.push_back (std::make_unique<Float> ("heavyAmpDrive", "Heavy Amp Drive", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.38f));
    p.push_back (std::make_unique<Float> ("heavyAmpTone", "Heavy Amp Tone", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.48f));
    p.push_back (std::make_unique<juce::AudioParameterChoice> ("heavyAmpCharacter", "Heavy Amp Character", juce::StringArray { "British", "American", "Vintage", "Dark", "Blackstar Style", "Orange Style", "Modern High Gain" }, 0));
    p.push_back (std::make_unique<Float> ("heavyFuzzDrive", "Heavy Fuzz Drive", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.72f));
    p.push_back (std::make_unique<Float> ("heavyFuzzBlend", "Heavy Fuzz Blend", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.65f));
    p.push_back (std::make_unique<juce::AudioParameterChoice> ("heavyFuzzCharacter", "Heavy Fuzz Character", juce::StringArray { "Thick", "Gated", "Octave" }, 0));
    p.push_back (std::make_unique<juce::AudioParameterChoice> ("heavyFuzzModel", "Heavy Fuzz Model", juce::StringArray { "Classic", "Cloven Hoof Style", "Jupiter Style", "Eons Multi-Fuzz" }, 0));
    p.push_back (std::make_unique<Float> ("heavyCabinetTone", "Heavy Cabinet Tone", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.52f));
    p.push_back (std::make_unique<Float> ("heavyDoomWeight", "Doom Low Weight", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.35f));
    p.push_back (std::make_unique<Float> ("heavyDoomDensity", "Doom Density", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.30f));
    p.push_back (std::make_unique<Float> ("heavyGateThreshold", "Heavy Gate Threshold", juce::NormalisableRange<float> (0.0f, 0.2f, 0.001f), 0.025f));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("heavyAmpBypass", "Heavy Amp Bypass", false));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("heavyFuzzBypass", "Heavy Fuzz Bypass", true));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("heavyCabinetBypass", "Heavy Cabinet Bypass", false));
    p.push_back (std::make_unique<juce::AudioParameterBool> ("heavyEnabled", "Heavy Enabled", false));
    p.push_back (std::make_unique<juce::AudioParameterChoice> ("heavyRouting", "Heavy Routing",
        juce::StringArray { "Amp Before Effects", "Amp After Effects" }, 0));
    p.push_back (std::make_unique<Float> ("heavyMix", "Heavy Blend", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 1.0f));
    // Appended to preserve all existing Heavy parameter IDs and automation.
    p.push_back (std::make_unique<Float> ("heavyFuzzTone", "Heavy Fuzz Tone", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.42f));
    p.push_back (std::make_unique<Float> ("heavyFuzzTightness", "Heavy Fuzz Tightness", juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.45f));
#if defined(__x86_64__) && JUCE_MAC
    // Intel macOS-only pitch transpose control; appended to preserve every existing host parameter ID.
    p.push_back (std::make_unique<Float> ("transposeSemitones", "Transpose", juce::NormalisableRange<float> (-12.0f, 12.0f, 1.0f), 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterChoice> ("synthMode", "Synth / Vocal Engine",
        juce::StringArray { "Sub Voice", "Ring Mod", "Vowel Formant", "Lo-Fi Stutter" }, 1));
    p.push_back (std::make_unique<Float> ("synthOutputGain", "Voice Output", juce::NormalisableRange<float> (0.0f, 2.0f, 0.001f), 1.0f));
#endif

    return { p.begin(), p.end() };
}

void NOCTURNEFXAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    currentMaxBlockSize = juce::jmax (1, samplesPerBlock);
    namModelBuffer.setSize (2, currentMaxBlockSize, false, false, true);
    heavyBlackstarLowState = { 0.0f, 0.0f };
    heavyBlackstarMidLowState = { 0.0f, 0.0f };
    heavyBlackstarMidHighState = { 0.0f, 0.0f };
    heavyBlackstarTopState = { 0.0f, 0.0f };

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32> (samplesPerBlock);
    spec.numChannels = 2;

    chorus.prepare (spec);
    cabinetConvolution.prepare (spec);
    cabinetIrDryBuffer.setSize (2, samplesPerBlock, false, false, true);
    if (cabinetIrPath.startsWith ("factory:"))
        loadFactoryCabinetImpulseResponse (cabinetIrPath.substring (8).getIntValue());
    else if (cabinetIrPath.isNotEmpty() && juce::File (cabinetIrPath).existsAsFile())
        loadCabinetImpulseResponse (juce::File (cabinetIrPath));
    if (namModelPath.isNotEmpty() && juce::File (namModelPath).existsAsFile())
        loadNamModel (juce::File (namModelPath));
    compressor.prepare (spec);
    compressor.reset();
    compressor.setAttack (10.0f);
    compressor.setRelease (120.0f);
    chorus.setCentreDelay (18.0f);
#if defined(__x86_64__) && JUCE_MAC
    // Keep the Intel macOS chorus clean; regenerative feedback belongs to the
    // flanger and delay stages, where it is an intentional user control.
    chorus.setFeedback (0.0f);
#else
    chorus.setFeedback (0.12f);
#endif
    chorus.setRate (*chorusRate);
    chorus.setDepth (*chorusDepth);
    chorus.setMix (*chorusMix);
    // BBD-inspired dual delay lines. The 50 ms capacity covers the full sweep
    // with headroom while keeping the engine allocation-free during playback.
    const auto chorusCapacity = static_cast<size_t> (sampleRate * 0.05) + 8;
    for (auto& line : chorusDelayLines) line.assign (chorusCapacity, 0.0f);
    chorusWritePositions = { 0, 0 };
    chorusToneState = { 0.0f, 0.0f };
    chorusPhase = 0.0;

    reverb.reset();
    // Allocate the vintage hall network outside the audio callback. Each channel
    // has eight mutually-coupled delay lines with independent prime-length taps.
    const size_t maxReverbDelay = static_cast<size_t> (sampleRate * 0.18) + 4;
    for (auto& channel : vintageReverbLines)
        for (auto& line : channel)
            line.assign (maxReverbDelay, 0.0f);
    vintageReverbWritePositions = {};
    vintageReverbDampingState = {};
    vintageReverbModPhase = 0.0;

    const auto delayCapacity = static_cast<size_t> (sampleRate * 1.5) + 2;
    for (auto& line : delayLines)
        line.assign (delayCapacity, 0.0f);
    delayWritePositions = { 0, 0 };
#if defined(__x86_64__) && JUCE_MAC
    delayToneState = { 0.0f, 0.0f };
    smoothedDelayTimeSamples = static_cast<float> (sampleRate * (*delayTime) / 1000.0f);
#endif
    const auto flangerCapacity = static_cast<size_t> (sampleRate * 0.012) + 8;
    for (auto& line : flangerLines) line.assign (flangerCapacity, 0.0f);
    flangerWritePositions = { 0, 0 };
    flangerPhase = 0.0;
    const auto pitchCapacity = static_cast<size_t> (sampleRate * 0.12) + 4;
    for (auto& line : pitchLines) line.assign (pitchCapacity, 0.0f);
#if defined(__x86_64__) && JUCE_MAC
    const auto transposeCapacity = static_cast<size_t> (sampleRate * 0.16) + 8;
    for (auto& line : transposeLines) line.assign (transposeCapacity, 0.0f);
    transposeWritePositions = { 0, 0 };
    transposePhases = { 0.0, 0.0 };
    tunerHistory.assign (2048, 0.0f);
    tunerHistoryWrite = 0;
    tunerHistoryCount = 0;
    tunerAnalysisCountdown = 0;
    tunerFrequencyHz.store (0.0f, std::memory_order_relaxed);
#endif
    const auto subCapacity = static_cast<size_t> (sampleRate * 0.12) + 4;
    for (auto& line : subLines) line.assign (subCapacity, 0.0f);
    const auto cassetteCapacity = static_cast<size_t> (sampleRate * 0.012) + 4;
    for (auto& line : cassetteLines) line.assign (cassetteCapacity, 0.0f);
    cassetteWrite = { 0, 0 }; cassettePhase = 0.0;
    bassLowState = { 0.0f, 0.0f }; bassHighState = { 0.0f, 0.0f }; bassHighInput = { 0.0f, 0.0f };
    subPhases = { 0.0, 0.0 };
    const auto combCapacity = static_cast<size_t> (sampleRate * 0.03) + 4;
    for (auto& line : combLines) line.assign (combCapacity, 0.0f);
    subWrite = { 0, 0 }; combWrite = { 0, 0 };
    gateEnvelope = { 0.0f, 0.0f }; gateHoldSamples = { 0, 0 };
    noiseState = { 0.0f, 0.0f }; preampLowState = { 0.0f, 0.0f };
    transientEnvelope = { 0.0f, 0.0f };
    pitchWritePositions = { 0, 0 };
    pitchPhases = { 0.0, 0.0 };
    dryBuffer.setSize (2, samplesPerBlock);
    inputBuffer.setSize (2, samplesPerBlock);
    duckEnvelope = { 0.0f, 0.0f };
    cabinetLowState = { 0.0f, 0.0f };
    cabinetHighInput = { 0.0f, 0.0f };
    cabinetHighState = { 0.0f, 0.0f };
    tapeWowPhase = 0.0;
    tapeFlutterPhase = 0.0;
#if defined(__x86_64__) && JUCE_MAC
    voiceFormantStates = {};
    voiceHoldSamples = { 0.0f, 0.0f };
    voiceGateEnvelope = { 1.0f, 1.0f };
    voiceHoldPhase = 0.0;
    voiceStutterPhase = 0.0;
#endif
    modulationPhase = 0.0;
    modulationSecondaryPhase = 0.0;
    modulationRandom = 0.0f;
    modulationRandomSeed = 0x6d2b79f5u;
    modulationBuffer.assign (static_cast<size_t> (samplesPerBlock), 0.0f);
    synthPhases = { 0.0, 0.0 };
    synthLfoPhase = 0.0;
    synthEnvelope = 0.0f;
    tremoloPhase = 0.0;
    eqLowState = { 0.0f, 0.0f }; eqMidLowState = { 0.0f, 0.0f }; eqMidHighState = { 0.0f, 0.0f }; overdriveToneState = { 0.0f, 0.0f };
    heavyAmpToneState = { 0.0f, 0.0f };
    heavyCabinetInputState = { 0.0f, 0.0f };
    heavyCabinetHighState = { 0.0f, 0.0f };
    heavyCabinetLowState = { 0.0f, 0.0f };
    heavyDoomLowState = { 0.0f, 0.0f };
    heavyGateEnvelope = { 0.0f, 0.0f };
    heavyFuzzPreInput = { 0.0f, 0.0f };
    heavyFuzzPreHighpass = { 0.0f, 0.0f };
    heavyFuzzPostLowpass = { 0.0f, 0.0f };
    heavyFuzzPrevious = { 0.0f, 0.0f };
}

void NOCTURNEFXAudioProcessor::releaseResources()
{
    chorus.reset();
    compressor.reset();
    reverb.reset();
    for (auto& channel : vintageReverbLines)
        for (auto& line : channel)
            std::fill (line.begin(), line.end(), 0.0f);
    vintageReverbWritePositions = {};
    vintageReverbDampingState = {};
    for (auto& line : delayLines)
        std::fill (line.begin(), line.end(), 0.0f);
#if defined(__x86_64__) && JUCE_MAC
    delayToneState = { 0.0f, 0.0f };
#endif
    for (auto& line : flangerLines)
        std::fill (line.begin(), line.end(), 0.0f);
    flangerWritePositions = { 0, 0 };
    flangerPhase = 0.0;
}

void NOCTURNEFXAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const auto numChannels = juce::jmin (2, getTotalNumOutputChannels());
    const auto numSamples = buffer.getNumSamples();

    for (int ch = getTotalNumInputChannels(); ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear (ch, 0, numSamples);

    // Measure the current input signal level for this audio block.
    std::array<double, 2> inputBlockEnergy { 0.0, 0.0 };
    for (int ch = 0; ch < juce::jmin (2, getTotalNumInputChannels()); ++ch)
    {
        const auto* input = buffer.getReadPointer (ch);
        for (int i = 0; i < numSamples; ++i)
        {
            const double sample = static_cast<double> (input[i]);
            inputBlockEnergy[static_cast<size_t> (ch)] += sample * sample;
        }
    }
    std::array<float, 2> inputBlockLevels { 0.0f, 0.0f };
    if (numSamples > 0)
        for (int ch = 0; ch < 2; ++ch)
            inputBlockLevels[static_cast<size_t> (ch)] =
                static_cast<float> (std::sqrt (inputBlockEnergy[static_cast<size_t> (ch)] / numSamples));
    if (getTotalNumInputChannels() == 1)
        inputBlockLevels[1] = inputBlockLevels[0];

    for (int ch = 0; ch < 2; ++ch)
        inputLevel[static_cast<size_t> (ch)].store (inputBlockLevels[static_cast<size_t> (ch)],
                                                   std::memory_order_relaxed);

    const int inputChannels = juce::jmin (2, getTotalNumInputChannels());
    if (numSamples > 0 && inputChannels > 0)
        for (int point = 0; point < 64; ++point)
        {
            const int sampleIndex = point * (numSamples - 1) / 63;
            float sample = 0.0f;
            for (int ch = 0; ch < inputChannels; ++ch)
                sample += buffer.getReadPointer (ch)[sampleIndex];
            sample /= static_cast<float> (inputChannels);
            inputWaveform[static_cast<size_t> (point)].store (
                juce::jlimit (-1.0f, 1.0f, sample), std::memory_order_relaxed);
        }
#if ! (defined(__x86_64__) && JUCE_MAC)
    // Preserve the original non-Intel modulation page input trace.
    constexpr int waveformPoints = 64;
    if (numSamples > 0 && inputChannels > 0)
        for (int point = 0; point < waveformPoints; ++point)
        {
            const int sampleIndex = point * (numSamples - 1) / (waveformPoints - 1);
            float sample = 0.0f;
            for (int ch = 0; ch < inputChannels; ++ch)
                sample += buffer.getReadPointer (ch)[sampleIndex];
            sample /= static_cast<float> (inputChannels);
            voiceWaveform[static_cast<size_t> (point)].store (
                juce::jlimit (-1.0f, 1.0f, sample), std::memory_order_relaxed);
        }
#endif

#if defined(__x86_64__) && JUCE_MAC
    // Maintain a rolling input window and estimate the fundamental with normalized autocorrelation.
    // Analysis runs periodically on the audio thread; the editor only reads the atomic result.
    if (inputChannels > 0 && ! tunerHistory.empty()
        && tunerAnalysisEnabled.load (std::memory_order_relaxed))
    {
        const auto* tunerInput = buffer.getReadPointer (0);
        for (int i = 0; i < numSamples; ++i)
        {
            tunerHistory[static_cast<size_t> (tunerHistoryWrite)] = tunerInput[i];
            tunerHistoryWrite = (tunerHistoryWrite + 1) % static_cast<int> (tunerHistory.size());
            tunerHistoryCount = juce::jmin (tunerHistoryCount + 1, static_cast<int> (tunerHistory.size()));
            ++tunerAnalysisCountdown;
        }
        if (tunerHistoryCount >= 1024 && tunerAnalysisCountdown >= 2048)
        {
            tunerAnalysisCountdown = 0;
            constexpr int window = 1024;
            double energy = 0.0;
            for (int n = 0; n < window; ++n)
            {
                const int index = (tunerHistoryWrite - window + n + static_cast<int> (tunerHistory.size())) % static_cast<int> (tunerHistory.size());
                const float v = tunerHistory[static_cast<size_t> (index)];
                energy += static_cast<double> (v) * v;
            }
            if (energy / window < 0.000025)
                tunerFrequencyHz.store (0.0f, std::memory_order_relaxed);
            else
            {
                int bestLag = 0;
                double bestCorrelation = 0.0;
                const int minLag = juce::jmax (2, static_cast<int> (currentSampleRate / 1000.0));
                const int maxLag = juce::jmin (600, static_cast<int> (currentSampleRate / 65.0));
                for (int lag = minLag; lag <= maxLag; ++lag)
                {
                    double cross = 0.0, leftEnergy = 0.0, rightEnergy = 0.0;
                    for (int n = 0; n < window - lag; n += 2)
                    {
                        const int ia = (tunerHistoryWrite - window + n + static_cast<int> (tunerHistory.size())) % static_cast<int> (tunerHistory.size());
                        const int ib = (ia + lag) % static_cast<int> (tunerHistory.size());
                        const double a = tunerHistory[static_cast<size_t> (ia)];
                        const double b = tunerHistory[static_cast<size_t> (ib)];
                        cross += a * b; leftEnergy += a * a; rightEnergy += b * b;
                    }
                    const double norm = cross / std::sqrt (juce::jmax (1.0e-18, leftEnergy * rightEnergy));
                    if (norm > bestCorrelation) { bestCorrelation = norm; bestLag = lag; }
                }
                const float frequency = bestLag > 0 && bestCorrelation > 0.55
                    ? static_cast<float> (currentSampleRate / bestLag) : 0.0f;
                tunerFrequencyHz.store (frequency, std::memory_order_relaxed);
            }
        }
    }
#endif

    const float outputGain = juce::Decibels::decibelsToGain (output->load());
    const float transientMix = transientAmount->load();
    const float modLink = modulationLink->load();
    const float modAmount = modulationAmount->load();
    const float modSpeed = modulationSpeed->load();
    const int modCharacter = juce::roundToInt (modulationCharacter->load() * 4.0f);
    const int modTarget = juce::roundToInt (modulationTarget->load() * 4.0f);
    const bool modToChorus = modTarget == 0 || modTarget == 4;
    const bool modToDelay = modTarget == 1 || modTarget == 4;
    const bool modToReverb = modTarget == 2 || modTarget == 4;
    const bool modToFilter = modTarget == 3 || modTarget == 4;
    float blockDrive = 0.0f;

    // Heavy is a separately enabled insert, placed before or after the existing effects.
    // It has no regenerative routing: each sample passes through the insert once.
    auto processHeavyInsert = [&]()
    {
        if (heavyEnabled->load (std::memory_order_relaxed) < 0.5f)
            return;
        const bool ampOn = heavyAmpBypass->load (std::memory_order_relaxed) < 0.5f;
        const bool fuzzOn = heavyFuzzBypass->load (std::memory_order_relaxed) < 0.5f;
        const bool cabinetOn = heavyCabinetBypass->load (std::memory_order_relaxed) < 0.5f;
        if (! ampOn && ! fuzzOn && ! cabinetOn)
            return;
        const float blend = juce::jlimit (0.0f, 1.0f, heavyMix->load (std::memory_order_relaxed));
        if (blend <= 0.0001f)
            return;

        const int ampCharacter = juce::jlimit (0, 6, juce::roundToInt (heavyAmpCharacter->load() * 6.0f));
        // Expand the built-in amp voices' high-gain range without normalizing away saturation.
        const float ampGain = 1.0f + heavyAmpDrive->load() * (ampCharacter == 6 ? 14.0f : 11.0f);
        const std::array<float, 7> ampVoicingCutoffs { 3300.0f, 4700.0f, 2700.0f, 2100.0f, 3500.0f, 2850.0f, 4550.0f };
        const float ampToneHz = ampVoicingCutoffs[(size_t) ampCharacter] + heavyAmpTone->load() * 3600.0f;
        const float ampToneCoeff = 1.0f - std::exp (-juce::MathConstants<float>::twoPi * ampToneHz / static_cast<float> (currentSampleRate));
        const float blackstarLowCoeff = 1.0f - std::exp (-juce::MathConstants<float>::twoPi * 78.0f / static_cast<float> (currentSampleRate));
        const float blackstarMidLowCoeff = 1.0f - std::exp (-juce::MathConstants<float>::twoPi * 620.0f / static_cast<float> (currentSampleRate));
        const float blackstarMidHighCoeff = 1.0f - std::exp (-juce::MathConstants<float>::twoPi * 1850.0f / static_cast<float> (currentSampleRate));
        const float blackstarTopCoeff = 1.0f - std::exp (-juce::MathConstants<float>::twoPi * 6100.0f / static_cast<float> (currentSampleRate));
        const float characterGain = ampCharacter == 0 ? 1.08f
            : (ampCharacter == 1 ? 0.94f
            : (ampCharacter == 2 ? 1.02f
            : (ampCharacter == 3 ? 0.88f
            : (ampCharacter == 4 ? 1.12f : (ampCharacter == 5 ? 1.06f : 1.16f)))));
        const int fuzzModel = juce::jlimit (0, 3, juce::roundToInt (heavyFuzzModel->load() * 3.0f));
        const float modelGain = fuzzModel == 1 ? 1.28f : (fuzzModel == 2 ? 1.48f : (fuzzModel == 3 ? 1.22f : 1.0f));
        // Higher gain ceiling for genuinely saturated fuzz; preserve each model's voicing.
        const float fuzzGain = (1.0f + heavyFuzzDrive->load() * 22.0f) * modelGain;
        const float fuzzBlend = heavyFuzzBlend->load();
        const float fuzzTone = heavyFuzzTone->load (std::memory_order_relaxed);
        const float fuzzTightness = heavyFuzzTightness->load (std::memory_order_relaxed);
        const float fuzzPreCoeff = std::exp (-juce::MathConstants<float>::twoPi * (65.0f + fuzzTightness * 155.0f) / static_cast<float> (currentSampleRate));
        const float fuzzPostCoeff = 1.0f - std::exp (-juce::MathConstants<float>::twoPi * (1700.0f + fuzzTone * 5600.0f) / static_cast<float> (currentSampleRate));
        const int fuzzCharacter = juce::jlimit (0, 2, juce::roundToInt (heavyFuzzCharacter->load() * 2.0f));
        const float doomWeight = heavyDoomWeight->load();
        const float doomDensity = heavyDoomDensity->load();
        const float gateThresholdValue = heavyGateThreshold->load();
        const float hpCoeff = std::exp (-juce::MathConstants<float>::twoPi * (55.0f + doomWeight * 55.0f) / static_cast<float> (currentSampleRate));
        const float lpCoeff = 1.0f - std::exp (-juce::MathConstants<float>::twoPi * (3200.0f + heavyCabinetTone->load() * 4300.0f) / static_cast<float> (currentSampleRate));
        const float doomCoeff = 1.0f - std::exp (-juce::MathConstants<float>::twoPi * 135.0f / static_cast<float> (currentSampleRate));

        const bool useNamAmp = ampOn && namModelEnabled->load (std::memory_order_relaxed) >= 0.5f
            && namModelHost.processBlock (buffer, namModelBuffer, numChannels, numSamples);

        for (int ch = 0; ch < numChannels; ++ch)
        {
            const auto channel = static_cast<size_t> (ch);
            auto* data = buffer.getWritePointer (ch);
            for (int i = 0; i < numSamples; ++i)
            {
                const float dry = data[i];
                float shaped = useNamAmp ? namModelBuffer.getSample (ch, i) : dry;
                if (ampOn && ! useNamAmp)
                {
                    const float driven = std::tanh (shaped * ampGain);
                    heavyAmpToneState[channel] += ampToneCoeff * (driven - heavyAmpToneState[channel]);
                    shaped = (driven * 0.35f + heavyAmpToneState[channel] * 0.65f) * characterGain;
                    if (ampCharacter == 4)
                    {
                        heavyBlackstarLowState[channel] += blackstarLowCoeff * (shaped - heavyBlackstarLowState[channel]);
                        const float tightSignal = shaped - heavyBlackstarLowState[channel];
                        heavyBlackstarMidLowState[channel] += blackstarMidLowCoeff * (tightSignal - heavyBlackstarMidLowState[channel]);
                        heavyBlackstarMidHighState[channel] += blackstarMidHighCoeff * (tightSignal - heavyBlackstarMidHighState[channel]);
                        heavyBlackstarTopState[channel] += blackstarTopCoeff * (tightSignal - heavyBlackstarTopState[channel]);
                        const float upperMidPresence = heavyBlackstarMidHighState[channel] - heavyBlackstarMidLowState[channel];
                        shaped = heavyBlackstarTopState[channel] * 0.82f + upperMidPresence * 0.24f + tightSignal * 0.04f;
                    }
                }
                if (fuzzOn)
                {
                    // Tightness filter trims sub-bass before clipping. The separate post filter
                    // controls fizz, while two interpolated waveshaper evaluations soften aliasing.
                    const float preHigh = fuzzPreCoeff * (heavyFuzzPreHighpass[channel] + shaped - heavyFuzzPreInput[channel]);
                    heavyFuzzPreInput[channel] = shaped;
                    heavyFuzzPreHighpass[channel] = preHigh;
                    const float fuzzInput = preHigh;
                    const float midpoint = 0.5f * (heavyFuzzPrevious[channel] + fuzzInput);
                    auto shapeFuzz = [&] (float sample)
                    {
                        const float driven = sample * fuzzGain;
                        float fuzzed = std::tanh (driven);
                        if (fuzzModel == 1)
                        {
                            const float roundedEdge = driven / (1.0f + std::abs (driven) * 0.72f);
                            fuzzed = fuzzed * 0.76f + roundedEdge * 0.24f;
                        }
                        else if (fuzzModel == 2)
                        {
                            const float asym = 0.5f * (std::tanh ((driven + 0.16f) * 1.12f) + std::tanh ((driven - 0.16f) * 1.12f));
                            fuzzed = asym;
                        }
                        else if (fuzzModel == 3)
                        {
                            const float octaveTexture = std::copysign (std::sqrt (std::abs (fuzzed)), fuzzed);
                            fuzzed = fuzzed * 0.80f + octaveTexture * 0.20f;
                        }
                        if (fuzzCharacter == 1)
                            fuzzed *= juce::jlimit (0.0f, 1.0f, (std::abs (sample) - 0.012f) * 45.0f);
                        else if (fuzzCharacter == 2)
                            fuzzed = std::copysign (std::sqrt (std::abs (fuzzed)), fuzzed);
                        return fuzzed;
                    };
                    const float fuzzed = 0.5f * (shapeFuzz (midpoint) + shapeFuzz (fuzzInput));
                    heavyFuzzPrevious[channel] = fuzzInput;
                    heavyFuzzPostLowpass[channel] += fuzzPostCoeff * (fuzzed - heavyFuzzPostLowpass[channel]);
                    shaped = shaped * (1.0f - fuzzBlend) + heavyFuzzPostLowpass[channel] * fuzzBlend;
                }
                if (doomDensity > 0.0001f)
                {
                    const float dense = std::tanh (shaped * (1.0f + doomDensity * 2.2f));
                    shaped += (dense - shaped) * (doomDensity * 0.45f);
                }
                if (cabinetOn)
                {
                    const float highPassed = hpCoeff * (heavyCabinetHighState[channel] + shaped - heavyCabinetInputState[channel]);
                    heavyCabinetInputState[channel] = shaped;
                    heavyCabinetHighState[channel] = highPassed;
                    heavyCabinetLowState[channel] += lpCoeff * (highPassed - heavyCabinetLowState[channel]);
                    shaped = heavyCabinetLowState[channel];
                }
                if (doomWeight > 0.0001f)
                {
                    heavyDoomLowState[channel] += doomCoeff * (shaped - heavyDoomLowState[channel]);
                    shaped += heavyDoomLowState[channel] * doomWeight * 0.32f;
                }
                if (gateThresholdValue > 0.0001f)
                {
                    const float envCoeff = std::abs (shaped) > heavyGateEnvelope[channel] ? 0.995f : 0.9995f;
                    heavyGateEnvelope[channel] = envCoeff * heavyGateEnvelope[channel] + (1.0f - envCoeff) * std::abs (shaped);
                    const float gate = juce::jlimit (0.0f, 1.0f, (heavyGateEnvelope[channel] - gateThresholdValue) / juce::jmax (0.001f, gateThresholdValue));
                    shaped *= gate;
                }
                // Keep headroom for high-gain tones; this guard only engages on unusually hot levels.
                shaped = 3.0f * std::tanh (shaped / 3.0f);
                data[i] = dry + (shaped - dry) * blend;
            }
        }
    };

    const bool heavyAfterEffects = heavyRouting->load (std::memory_order_relaxed) >= 0.5f;
    if (! heavyAfterEffects)
        processHeavyInsert();

    // Legacy Preamp saturation and its injected hiss have been removed from the signal path.
    // Amp-style overdrive: stronger soft clipping as Drive rises, with a restrained speaker-like top end.
    // This stage adds no noise; its tone filter smooths high-frequency clipping fizz.
    if (overdriveBypass->load() < 0.5f)
    {
        const float amount = overdriveGain->load();
        const float gain = 1.0f + amount * 34.0f;
        const float toneHz = 1900.0f + overdriveTone->load() * 4300.0f;
        const float coeff = 1.0f - std::exp (-juce::MathConstants<float>::twoPi * toneHz / static_cast<float> (currentSampleRate));
        for (int ch = 0; ch < numChannels; ++ch)
        {
            const auto c = static_cast<size_t> (ch);
            auto* data = buffer.getWritePointer (ch);
            for (int i = 0; i < numSamples; ++i)
            {
                const float driven = std::tanh (data[i] * gain);
                overdriveToneState[c] += coeff * (driven - overdriveToneState[c]);
                data[i] = overdriveToneState[c] * 0.94f;
            }
        }
    }

    // A single Amount macro moves threshold and ratio together; fixed timing keeps it simple.
    // This sits before modulation effects, while Pick Attack is enhanced later in the chain.
    float blockGainReductionDb = 0.0f;
    if (compressorBypass->load() < 0.5f)
    {
        const float amount = compressorAmount->load();
        compressor.setThreshold (-6.0f - amount * 24.0f);
        compressor.setRatio (1.0f + amount * 7.0f);
        compressor.setAttack (10.0f);
        compressor.setRelease (120.0f);

        double inputEnergy = 0.0;
        for (int ch = 0; ch < numChannels; ++ch)
            for (int i = 0; i < numSamples; ++i)
            {
                const float sample = buffer.getSample (ch, i);
                inputEnergy += static_cast<double> (sample) * sample;
            }

        juce::dsp::AudioBlock<float> compressorBlock (buffer);
        juce::dsp::ProcessContextReplacing<float> compressorContext (compressorBlock);
        compressor.process (compressorContext);

        double outputEnergy = 0.0;
        for (int ch = 0; ch < numChannels; ++ch)
            for (int i = 0; i < numSamples; ++i)
            {
                const float sample = buffer.getSample (ch, i);
                outputEnergy += static_cast<double> (sample) * sample;
            }

        if (inputEnergy > 1.0e-12 && outputEnergy > 1.0e-12)
        {
            const float inputRms = static_cast<float> (std::sqrt (inputEnergy));
            const float outputRms = static_cast<float> (std::sqrt (outputEnergy));
            blockGainReductionDb = juce::jlimit (0.0f, 24.0f,
                juce::Decibels::gainToDecibels (inputRms / outputRms));
        }
    }
    compressorGainReductionDb.store (blockGainReductionDb, std::memory_order_relaxed);

    // Measure playing intensity before modulation so the dynamic cross-link responds in this block.
    double preModLevel = 0.0;
    for (int ch = 0; ch < numChannels; ++ch)
        for (int i = 0; i < numSamples; ++i)
            preModLevel += std::abs (buffer.getReadPointer (ch)[i]);
    const double preModCount = static_cast<double> (juce::jmax (1, numChannels * numSamples));
    blockDrive = juce::jlimit (0.0f, 1.0f, static_cast<float> ((preModLevel / preModCount) * 3.0));

    // One shared, continuous modulation source feeds each selected destination.
    // Random character is smoothed so it evolves rather than producing zipper noise.
    for (int i = 0; i < numSamples; ++i)
    {
        const float primary = std::sin (static_cast<float> (modulationPhase));
        const float secondary = std::sin (static_cast<float> (modulationSecondaryPhase));
        modulationRandomSeed = modulationRandomSeed * 1664525u + 1013904223u;
        const float randomTarget = static_cast<float> ((modulationRandomSeed >> 8) & 0xffffu) / 32767.5f - 1.0f;
        modulationRandom += 0.0015f * (randomTarget - modulationRandom);
        float shape = primary;
        if (modCharacter == 1) shape = primary * 0.82f + secondary * 0.18f;
        else if (modCharacter == 2) shape = primary * 0.58f + secondary * 0.24f + modulationRandom * 0.18f;
        else if (modCharacter == 3) shape = std::sin (static_cast<float> (modulationPhase) + secondary * 0.85f);
        else if (modCharacter == 4) shape = modulationRandom;
        modulationBuffer[static_cast<size_t> (i)] = juce::jlimit (-1.0f, 1.0f, shape);
        modulationPhase += juce::MathConstants<double>::twoPi * (0.12 + modSpeed * 1.45) / currentSampleRate;
        modulationSecondaryPhase += juce::MathConstants<double>::twoPi * (0.31 + modSpeed * 2.7) / currentSampleRate;
        if (modulationPhase >= juce::MathConstants<double>::twoPi) modulationPhase -= juce::MathConstants<double>::twoPi;
        if (modulationSecondaryPhase >= juce::MathConstants<double>::twoPi) modulationSecondaryPhase -= juce::MathConstants<double>::twoPi;
    }

    if (chorusBypass->load() < 0.5f)
    {
        const int mode = juce::jlimit (0, 2, juce::roundToInt (chorusMode->load() * 2.0f));
        const float characterDepth = modCharacter == 0 ? 1.0f : (modCharacter == 1 ? 0.72f : (modCharacter == 2 ? 1.15f : (modCharacter == 3 ? 1.65f : 1.25f)));
        const float baseRate = chorusRate->load() * (1.0f + modLink * blockDrive * 1.8f);
        const float baseDepth = juce::jlimit (0.0f, 1.0f, chorusDepth->load());
        const float mix = juce::jlimit (0.0f, 1.0f, chorusMix->load());
        const float centreDelayMs = mode == 0 ? 18.0f : 20.0f;
        const float sweepMs = mode == 0 ? 2.4f : (mode == 1 ? 6.2f : 7.6f);
        const float bbdCutoff = mode == 0 ? 6800.0f : 6200.0f;
        const float filterCoefficient = 1.0f - std::exp (-juce::MathConstants<float>::twoPi * bbdCutoff
                                                         / static_cast<float> (currentSampleRate));
        const int capacity = static_cast<int> (chorusDelayLines[0].size());
        for (int i = 0; i < numSamples; ++i)
        {
            const float macro = modulationBuffer.empty() ? 0.0f : modulationBuffer[static_cast<size_t> (i)];
            const float macroRate = modToChorus ? macro * modAmount * characterDepth * 0.22f : 0.0f;
            const float rate = juce::jlimit (0.05f, 5.0f, baseRate * (1.0f + macroRate));
            const float depth = juce::jlimit (0.0f, 1.0f,
                baseDepth + (modToChorus ? macro * modAmount * characterDepth * 0.12f : 0.0f));
            const float phase = static_cast<float> (chorusPhase);
            for (int ch = 0; ch < juce::jmin (2, numChannels); ++ch)
            {
                auto& line = chorusDelayLines[static_cast<size_t> (ch)];
                int& write = chorusWritePositions[static_cast<size_t> (ch)];
                const float channelPhase = phase + (ch == 0 ? 0.0f : juce::MathConstants<float>::halfPi);
                const float lfo = std::sin (channelPhase);
                const float delayMs = centreDelayMs + lfo * sweepMs * depth;
                const float delaySamples = juce::jlimit (2.0f, static_cast<float> (capacity - 3),
                    delayMs * 0.001f * static_cast<float> (currentSampleRate));
                const float readPosition = static_cast<float> (write) - delaySamples;
                float wrapped = readPosition;
                while (wrapped < 0.0f) wrapped += static_cast<float> (capacity);
                const int indexA = static_cast<int> (wrapped) % capacity;
                const int indexB = (indexA + 1) % capacity;
                const float fraction = wrapped - std::floor (wrapped);
                const float delayed = line[static_cast<size_t> (indexA)] * (1.0f - fraction)
                                    + line[static_cast<size_t> (indexB)] * fraction;
                const float input = buffer.getSample (ch, i);
                line[static_cast<size_t> (write)] = input;
                write = (write + 1) % capacity;

                // A gentle BBD-style bandwidth limit rounds the top end without
                // adding feedback or the metallic combing of a flanger.
                auto& toneState = chorusToneState[static_cast<size_t> (ch)];
                toneState += filterCoefficient * (delayed - toneState);
                const float wet = toneState;
                const float dryGain = mode == 2 ? 0.0f : 1.0f - mix;
                buffer.setSample (ch, i, input * dryGain + wet * mix);
            }
            chorusPhase += juce::MathConstants<double>::twoPi * static_cast<double> (rate)
                         / currentSampleRate;
            if (chorusPhase >= juce::MathConstants<double>::twoPi)
                chorusPhase -= juce::MathConstants<double>::twoPi;
        }
    }

    // Independent stereo flanger: short modulated delay with regenerative feedback.
    // It is intentionally separate from Chorus and can run at the same time.
    if (flangerBypass->load() < 0.5f)
    {
        const float rate = flangerRate->load();
        const float depth = flangerDepth->load();
        const float feedback = juce::jlimit (0.0f, 0.90f, flangerFeedback->load());
        const float mix = flangerMix->load();
        const int capacity = static_cast<int> (flangerLines[0].size());
        const float centreDelay = static_cast<float> (currentSampleRate * 0.0032);
        const float sweep = static_cast<float> (currentSampleRate * 0.0027) * depth;
        for (int i = 0; i < numSamples; ++i)
        {
            for (int ch = 0; ch < numChannels; ++ch)
            {
                const auto channel = static_cast<size_t> (ch);
                auto& line = flangerLines[channel];
                int& write = flangerWritePositions[channel];
                const float stereoLfo = std::sin (static_cast<float> (flangerPhase)
                    + (ch == 0 ? 0.0f : juce::MathConstants<float>::halfPi));
                const float delaySamples = juce::jlimit (2.0f, static_cast<float> (capacity - 3),
                    centreDelay + sweep * (0.5f + 0.5f * stereoLfo));
                float readPosition = static_cast<float> (write) - delaySamples;
                while (readPosition < 0.0f) readPosition += static_cast<float> (capacity);
                const int indexA = static_cast<int> (readPosition) % capacity;
                const int indexB = (indexA + 1) % capacity;
                const float fraction = readPosition - std::floor (readPosition);
                const float delayed = line[static_cast<size_t> (indexA)] * (1.0f - fraction)
                    + line[static_cast<size_t> (indexB)] * fraction;
                const float input = buffer.getReadPointer (ch)[i];
                line[static_cast<size_t> (write)] = input + delayed * feedback;
                buffer.getWritePointer (ch)[i] = input * (1.0f - mix) + delayed * mix;
                write = (write + 1) % capacity;
            }
            flangerPhase += juce::MathConstants<double>::twoPi * rate / currentSampleRate;
            if (flangerPhase >= juce::MathConstants<double>::twoPi)
                flangerPhase -= juce::MathConstants<double>::twoPi;
        }
    }

    // Tremolo: sample-accurate amplitude modulation.
    if (tremoloBypass->load() < 0.5f)
    {
        const float rate = tremoloRate->load(), depth = tremoloDepth->load();
        for (int i = 0; i < numSamples; ++i)
        {
            const float lfo = 0.5f + 0.5f * std::sin (static_cast<float> (tremoloPhase));
            const float gain = 1.0f - depth * (1.0f - lfo);
            for (int ch = 0; ch < numChannels; ++ch) buffer.getWritePointer (ch)[i] *= gain;
            tremoloPhase += juce::MathConstants<double>::twoPi * rate / currentSampleRate;
            if (tremoloPhase >= juce::MathConstants<double>::twoPi) tremoloPhase -= juce::MathConstants<double>::twoPi;
        }
    }

    // Snapshot the signal at the Voice Lab input so the modulation-page scope
    // compares the same signal before and after this engine.
#if defined(__x86_64__) && JUCE_MAC
    constexpr int voiceInputWaveformPoints = 64;
    if (numSamples > 0 && numChannels > 0)
        for (int point = 0; point < voiceInputWaveformPoints; ++point)
        {
            const int sampleIndex = point * (numSamples - 1) / (voiceInputWaveformPoints - 1);
            float sample = 0.0f;
            for (int ch = 0; ch < numChannels; ++ch)
                sample += buffer.getReadPointer (ch)[sampleIndex];
            sample /= static_cast<float> (numChannels);
            voiceWaveform[static_cast<size_t> (point)].store (
                juce::jlimit (-1.0f, 1.0f, sample), std::memory_order_relaxed);
        }
#endif

    // Voice Lab: dedicated synth/vocal transformations, separate from amp effects.
    const float voiceMix = synthMix->load();
    if (voiceBypass->load() < 0.5f && voiceMix > 0.0001f)
    {
#if defined(__x86_64__) && JUCE_MAC
        const int voiceMode = juce::jlimit (0, 3, juce::roundToInt (synthMode->load()));
#else
        const int voiceMode = 0;
#endif
        const float attack = std::exp (-1.0f / static_cast<float> (currentSampleRate * 0.008));
        const float release = std::exp (-1.0f / static_cast<float> (currentSampleRate * 0.180));
        const float shape = synthShape->load();
#if defined(__x86_64__) && JUCE_MAC
        const float tuneNormalised = juce::jlimit (0.0f, 1.0f, (synthTune->load() - 40.0f) / 400.0f);
        const float rateNormalised = juce::jlimit (0.0f, 1.0f, (synthRate->load() - 0.1f) / 7.9f);
        const float depth = synthDepth->load();
        const float lfoRate = voiceMode == 0 ? juce::jmap (rateNormalised, 0.03f, 4.0f)
            : (voiceMode == 1 ? juce::jmap (rateNormalised, 0.1f, 20.0f)
            : (voiceMode == 2 ? juce::jmap (rateNormalised, 0.05f, 8.0f)
                              : juce::jmap (rateNormalised, 1.0f, 16.0f)));
        const float baseFrequency = voiceMode == 0 ? juce::jmap (tuneNormalised, 30.0f, 120.0f)
            : (voiceMode == 1 ? 20.0f * std::pow (100.0f, tuneNormalised)
            : (voiceMode == 2 ? juce::jmap (tuneNormalised, 0.70f, 1.45f)
                              : 300.0f * std::pow (73.5f, tuneNormalised)));
        const float lfoDepth = depth * (voiceMode == 0 ? 12.0f : (voiceMode == 1 ? 48.0f : 0.0f));
#else
        const float lfoRate = synthRate->load();
        const float baseFrequency = synthTune->load();
        const float lfoDepth = synthDepth->load() * 7.0f;
#endif
        const float twoPi = juce::MathConstants<float>::twoPi;
#if defined(__x86_64__) && JUCE_MAC
        const int bitDepth = juce::roundToInt (juce::jmap (shape, 3.0f, 12.0f));
        const float quantiseLevels = std::pow (2.0f, static_cast<float> (bitDepth - 1));
        const float holdFrequency = juce::jlimit (300.0f, static_cast<float> (currentSampleRate * 0.45), baseFrequency);
        const float holdPhaseIncrement = holdFrequency / static_cast<float> (currentSampleRate);
        const float stutterPhaseIncrement = lfoRate / static_cast<float> (currentSampleRate);
        const float gateAttack = std::exp (-1.0f / static_cast<float> (currentSampleRate * 0.002));
        const float gateRelease = std::exp (-1.0f / static_cast<float> (currentSampleRate * 0.006));
        const float formantShift = baseFrequency;
        static constexpr float vowelFormants[5][3] {
            { 400.0f, 800.0f, 2500.0f }, { 450.0f, 1100.0f, 2550.0f },
            { 700.0f, 1200.0f, 2600.0f }, { 500.0f, 1900.0f, 2800.0f },
            { 300.0f, 2400.0f, 3200.0f }
        };
        // Refresh the resonant filter at control rate to avoid trigonometric
        // coefficient work on every sample while preserving smooth vowel sweeps.
        std::array<float, 3> formantB0 {}, formantB2 {}, formantA1 {}, formantA2 {};
        const float voiceOutputTrim = synthOutputGain->load();
#endif
        for (int i = 0; i < numSamples; ++i)
        {
            float detector = 0.0f;
            for (int ch = 0; ch < numChannels; ++ch)
                detector += std::abs (buffer.getReadPointer (ch)[i]);
            detector /= static_cast<float> (juce::jmax (1, numChannels));
            const float coefficient = detector > synthEnvelope ? attack : release;
            synthEnvelope = coefficient * synthEnvelope + (1.0f - coefficient) * detector;
            float lfo = 0.0f;
            if (voiceMode != 3)
            {
                lfo = std::sin (static_cast<float> (synthLfoPhase));
                synthLfoPhase += juce::MathConstants<double>::twoPi * lfoRate / currentSampleRate;
                if (synthLfoPhase >= juce::MathConstants<double>::twoPi)
                    synthLfoPhase -= juce::MathConstants<double>::twoPi;
            }
#if defined(__x86_64__) && JUCE_MAC
            bool captureLoFiSample = false;
            float stutterTarget = 1.0f;
            if (voiceMode == 3)
            {
                voiceHoldPhase += holdPhaseIncrement;
                captureLoFiSample = voiceHoldPhase >= 1.0;
                if (captureLoFiSample) voiceHoldPhase -= 1.0;
                voiceStutterPhase += stutterPhaseIncrement;
                if (voiceStutterPhase >= 1.0) voiceStutterPhase -= 1.0;
                stutterTarget = std::sin (static_cast<float> (voiceStutterPhase * twoPi)) >= 0.0f ? 1.0f : 0.0f;
            }
            if (voiceMode == 2 && (i & 15) == 0)
            {
                const float formantPosition = juce::jlimit (0.0f, 4.0f, shape * 4.0f + lfo * depth * 2.0f);
                const int vowelA = juce::jlimit (0, 3, static_cast<int> (formantPosition));
                const int vowelB = vowelA + 1;
                const float vowelFraction = formantPosition - static_cast<float> (vowelA);
                for (int band = 0; band < 3; ++band)
                {
                    const float formantFrequency = juce::jlimit (90.0f,
                        static_cast<float> (currentSampleRate * 0.42),
                        (vowelFormants[vowelA][band] * (1.0f - vowelFraction)
                         + vowelFormants[vowelB][band] * vowelFraction) * formantShift);
                    const float omega = twoPi * formantFrequency / static_cast<float> (currentSampleRate);
                    const float alpha = std::sin (omega) / 8.0f; // Q = 4, broad vocal formants.
                    const float inverseA0 = 1.0f / (1.0f + alpha);
                    formantB0[static_cast<size_t> (band)] = alpha * inverseA0;
                    formantB2[static_cast<size_t> (band)] = -alpha * inverseA0;
                    formantA1[static_cast<size_t> (band)] = -2.0f * std::cos (omega) * inverseA0;
                    formantA2[static_cast<size_t> (band)] = (1.0f - alpha) * inverseA0;
                }
            }
            const float frequency = baseFrequency * std::pow (2.0f, (lfo * lfoDepth) / 12.0f);
            const float phaseIncrement = twoPi * frequency / static_cast<float> (currentSampleRate);
#else
            const float amplitude = juce::jlimit (0.0f, 0.8f, synthEnvelope * 3.5f);
            const float frequency = baseFrequency * std::pow (2.0f, (lfo * lfoDepth) / 12.0f);
            const float phaseIncrement = twoPi * frequency / static_cast<float> (currentSampleRate);
#endif
            for (int ch = 0; ch < numChannels; ++ch)
            {
                double& phase = synthPhases[static_cast<size_t> (ch)];
                const float sine = std::sin (static_cast<float> (phase));
                const float saw = 2.0f * static_cast<float> (phase / juce::MathConstants<double>::twoPi) - 1.0f;
                const float oscillator = sine * (1.0f - shape) + saw * shape;
#if defined(__x86_64__) && JUCE_MAC
                auto* data = buffer.getWritePointer (ch);
                const float input = data[i];
                float wet = input;
                if (voiceMode == 0)
                {
                    const float amplitude = juce::jlimit (0.0f, 1.0f, synthEnvelope * 6.0f);
                    wet = input + oscillator * amplitude * 0.7f;
                }
                else if (voiceMode == 1)
                    wet = input * oscillator * 1.8f;
                else if (voiceMode == 2)
                {
                    float vowelSignal = 0.0f;
                    auto& states = voiceFormantStates[static_cast<size_t> (ch)];
                    for (int band = 0; band < 3; ++band)
                    {
                        auto& state = states[static_cast<size_t> (band)];
                        const float bandOutput = formantB0[static_cast<size_t> (band)] * input
                            + formantB2[static_cast<size_t> (band)] * state.x2
                            - formantA1[static_cast<size_t> (band)] * state.y1
                            - formantA2[static_cast<size_t> (band)] * state.y2;
                        state.x2 = state.x1; state.x1 = input;
                        state.y2 = state.y1; state.y1 = bandOutput;
                        vowelSignal += bandOutput * (band == 0 ? 0.85f : (band == 1 ? 0.60f : 0.32f));
                    }
                    wet = vowelSignal;
                }
                else
                {
                    if (captureLoFiSample)
                        voiceHoldSamples[static_cast<size_t> (ch)] = std::round (input * quantiseLevels) / quantiseLevels;
                    const float gateCoeff = stutterTarget > voiceGateEnvelope[static_cast<size_t> (ch)] ? gateAttack : gateRelease;
                    voiceGateEnvelope[static_cast<size_t> (ch)] = gateCoeff * voiceGateEnvelope[static_cast<size_t> (ch)]
                        + (1.0f - gateCoeff) * stutterTarget;
                    const float gateGain = 1.0f - depth * (1.0f - voiceGateEnvelope[static_cast<size_t> (ch)]);
                    wet = voiceHoldSamples[static_cast<size_t> (ch)] * gateGain;
                }
                data[i] = (input * (1.0f - voiceMix) + wet * voiceMix) * voiceOutputTrim;
#else
                const float voice = oscillator * amplitude * voiceMix * 0.35f;
                buffer.getWritePointer (ch)[i] += voice;
#endif
                phase += phaseIncrement;
                if (phase >= juce::MathConstants<double>::twoPi)
                    phase -= juce::MathConstants<double>::twoPi;
            }
        }
    }

#if defined(__x86_64__) && JUCE_MAC
    // Capture the modulation output before downstream effects so the page
    // visualizer compares the incoming signal with this engine's actual result.
    constexpr int processedWaveformPoints = 64;
    if (numSamples > 0 && numChannels > 0)
        for (int point = 0; point < processedWaveformPoints; ++point)
        {
            const int sampleIndex = point * (numSamples - 1) / (processedWaveformPoints - 1);
            float sample = 0.0f;
            for (int ch = 0; ch < numChannels; ++ch)
                sample += buffer.getReadPointer (ch)[sampleIndex];
            sample /= static_cast<float> (numChannels);
            processedVoiceWaveform[static_cast<size_t> (point)].store (
                juce::jlimit (-1.0f, 1.0f, sample), std::memory_order_relaxed);
        }
#endif

    // Keep an untouched copy for parallel wet/dry routing and input-driven ducking.
    inputBuffer.makeCopyOf (buffer, true);
    double blockLevel = 0.0;
    for (int ch = 0; ch < numChannels; ++ch)
        for (int i = 0; i < numSamples; ++i)
            blockLevel += std::abs (inputBuffer.getReadPointer (ch)[i]);
    const double sampleCount = static_cast<double> (juce::jmax (1, numChannels * numSamples));
    // The same input-sensitive value already drives modulation and remains available to ducking.
    blockDrive = juce::jmax (blockDrive, juce::jlimit (0.0f, 1.0f, static_cast<float> ((blockLevel / sampleCount) * 3.0)));
    const int delayMode = juce::roundToInt (delayCharacter->load() * 2.0f);
    const int duckSelection = juce::roundToInt (duckMode->load() * 3.0f);
    const float duckAmount = duckDepth->load();
    const float threshold = duckThreshold->load();
    const float releaseMs = duckRelease->load();
    const float duckReleaseCoeff = std::exp (-1.0f / (static_cast<float> (currentSampleRate) * releaseMs * 0.001f));
    const float duckAttackCoeff = std::exp (-1.0f / (static_cast<float> (currentSampleRate) * 0.004f));

    // Apply the Pick Attack transient enhancement when its amount is raised.
    for (int ch = 0; ch < numChannels; ++ch)
    {
        auto* dst = buffer.getWritePointer (ch);
        const auto* src = inputBuffer.getReadPointer (ch);
        for (int i = 0; i < numSamples; ++i)
        {
            const float magnitude = std::abs (src[i]);
            const float fast = magnitude > transientEnvelope[static_cast<size_t> (ch)] ? 0.35f : 0.995f;
            transientEnvelope[static_cast<size_t> (ch)] = fast * transientEnvelope[static_cast<size_t> (ch)] + (1.0f - fast) * magnitude;
            const float attack = juce::jmax (0.0f, magnitude - transientEnvelope[static_cast<size_t> (ch)] * 0.72f);
            if (transientMix > 0.0001f)
                dst[i] += attack * transientMix * 0.75f;
        }
    }
#if defined(__x86_64__) && JUCE_MAC
    // Monophonic-style, dual-read-head delay pitch shifter. The two Hann-windowed
    // heads overlap to avoid discontinuities while providing real semitone transposition.
    if (auto* transposeParameter = parameters.getRawParameterValue ("transposeSemitones"))
    {
        const float semitones = transposeParameter->load (std::memory_order_relaxed);
        if (std::abs (semitones) >= 0.5f && ! transposeLines[0].empty())
        {
            const float ratio = std::pow (2.0f, semitones / 12.0f);
            const int capacity = static_cast<int> (transposeLines[0].size());
            const float range = static_cast<float> (currentSampleRate * 0.075);
            const double increment = std::abs (1.0 - ratio) / range;
            for (int i = 0; i < numSamples; ++i)
                for (int ch = 0; ch < numChannels; ++ch)
                {
                    const auto c = static_cast<size_t> (ch);
                    auto& line = transposeLines[c];
                    int& write = transposeWritePositions[c];
                    const float in = buffer.getReadPointer (ch)[i];
                    line[static_cast<size_t> (write)] = in;
                    const double phaseA = transposePhases[c];
                    const double phaseB = std::fmod (phaseA + 0.5, 1.0);
                    auto readHead = [&] (double phase)
                    {
                        const float travel = static_cast<float> (phase) * range;
                        const float delay = 8.0f + (ratio > 1.0f ? range - travel : travel);
                        float pos = static_cast<float> (write) - delay;
                        while (pos < 0.0f) pos += static_cast<float> (capacity);
                        const int a = static_cast<int> (pos) % capacity;
                        const int b = (a + 1) % capacity;
                        const float frac = pos - std::floor (pos);
                        return line[static_cast<size_t> (a)] * (1.0f - frac) + line[static_cast<size_t> (b)] * frac;
                    };
                    const float wa = 0.5f - 0.5f * std::cos (juce::MathConstants<float>::twoPi * static_cast<float> (phaseA));
                    const float shifted = readHead (phaseA) * wa + readHead (phaseB) * (1.0f - wa);
                    buffer.getWritePointer (ch)[i] = shifted;
                    transposePhases[c] += increment;
                    if (transposePhases[c] >= 1.0) transposePhases[c] -= 1.0;
                    write = (write + 1) % capacity;
                }
        }
    }
#endif

    const int bassEnabled = juce::roundToInt (bassMode->load());
    if (bassEnabled > 0)
    {
        const int cap = static_cast<int> (subLines[0].size());
        const float range = static_cast<float> (currentSampleRate * 0.075);
        const float inc = 0.5f / range;
        for (int i = 0; i < numSamples; ++i)
            for (int ch = 0; ch < numChannels; ++ch)
            {
                const auto c = static_cast<size_t> (ch);
                auto& line = subLines[c]; int& wr = subWrite[c];
                const float x = inputBuffer.getReadPointer (ch)[i];
                line[static_cast<size_t> (wr)] = x;
                const double p1 = subPhases[c], p2 = std::fmod (p1 + 0.5, 1.0);
                auto read = [&] (double p) { const float d = 8.0f + static_cast<float> (p) * range;
                    float pos = static_cast<float> (wr) - d; while (pos < 0.0f) pos += static_cast<float> (cap);
                    const int a = static_cast<int> (pos) % cap, b = (a + 1) % cap; const float f = pos - std::floor (pos);
                    return line[static_cast<size_t> (a)] * (1.0f - f) + line[static_cast<size_t> (b)] * f; };
                const float w = 0.5f - 0.5f * std::cos (juce::MathConstants<float>::twoPi * static_cast<float> (p1));
                const float sub = read (p1) * w + read (p2) * (1.0f - w);
                subPhases[c] += inc; if (subPhases[c] >= 1.0) subPhases[c] -= 1.0;
                wr = (wr + 1) % cap;
                const float low = sub;
                const float hpCoeff = std::exp (-juce::MathConstants<float>::twoPi * 32.0f / static_cast<float> (currentSampleRate));
                const float hp = hpCoeff * (bassHighState[c] + low - bassHighInput[c]);
                bassHighInput[c] = low; bassHighState[c] = hp;
                const float lpCoeff = 1.0f - std::exp (-juce::MathConstants<float>::twoPi * 620.0f / static_cast<float> (currentSampleRate));
                bassLowState[c] += lpCoeff * (hp - bassLowState[c]);
                const float driven = std::tanh (bassLowState[c] * (1.0f + bassDrive->load() * 5.0f));
                buffer.getWritePointer (ch)[i] += driven * bassMix->load() * 0.55f;
            }
    }

    const int resonatorMode = juce::roundToInt (combMode->load() * 4.0f);
    if (resonatorMode > 0)
    {
        const float hz = resonatorMode == 1 ? combTune->load() : (resonatorMode == 2 ? combTune->load() * 1.5f : (resonatorMode == 3 ? combTune->load() * 2.0f : combTune->load()));
        const int cap = static_cast<int> (combLines[0].size());
        const int delay = juce::jlimit (2, cap - 2, juce::roundToInt (static_cast<float> (currentSampleRate) / juce::jlimit (70.0f, 1800.0f, hz)));
        for (int i = 0; i < numSamples; ++i)
            for (int ch = 0; ch < numChannels; ++ch)
            {
                const auto c = static_cast<size_t> (ch); auto& line = combLines[c]; int& wr = combWrite[c];
                const float x = buffer.getReadPointer (ch)[i]; const int rd = (wr - delay + cap) % cap;
                const float resonated = line[static_cast<size_t> (rd)];
                line[static_cast<size_t> (wr)] = x + resonated * 0.78f;
                buffer.getWritePointer (ch)[i] = x * (1.0f - combMix->load()) + resonated * combMix->load();
                wr = (wr + 1) % cap;
            }
    }

    const float baseDelaySamples = currentSampleRate * (*delayTime) / 1000.0f;
    const float feedback = *delayFeedback;
    const float wet = *delayMix;
    const float saturation = *tapeSaturation;
    const float characterWow = delayMode == 0 ? 0.0f : (delayMode == 1 ? 0.35f : 1.0f);
    const float characterDepth = modCharacter == 0 ? 1.0f : (modCharacter == 1 ? 0.72f : (modCharacter == 2 ? 1.15f : (modCharacter == 3 ? 1.65f : 1.25f)));
#if ! (defined(__x86_64__) && JUCE_MAC)
    const float macroWow = modToDelay ? modAmount * characterDepth * static_cast<float> (currentSampleRate * 0.0018) : 0.0f;
    const float wowDepth = *tapeWow * characterWow * static_cast<float> (currentSampleRate * 0.012) + macroWow;
    const float flutterDepth = *tapeFlutter * characterWow * static_cast<float> (currentSampleRate * 0.002) + (modToDelay ? modAmount * characterDepth * static_cast<float> (currentSampleRate * 0.00035) : 0.0f);
#endif
    const bool pingPong = tapePingPong->load() > 0.5f;
    const auto capacity = static_cast<int> (delayLines[0].size());
#if defined(__x86_64__) && JUCE_MAC
    // Slower tape transport has a softer playback head response. The same
    // record/playback bandwidth is applied to new input and every feedback pass.
    const float referenceDelaySamples = static_cast<float> (currentSampleRate * 0.380);
    const float speedToneScale = juce::jlimit (0.65f, 1.35f,
        std::sqrt (referenceDelaySamples / juce::jmax (1.0f, baseDelaySamples)));
    const float repeatCutoff = delayMode == 0 ? 20000.0f
        : (delayMode == 1 ? 8500.0f - saturation * 1800.0f
                          : 5800.0f - saturation * 2200.0f) * speedToneScale;
    const float repeatToneCoeff = 1.0f - std::exp (-juce::MathConstants<float>::twoPi
                                                   * repeatCutoff / static_cast<float> (currentSampleRate));
    // A moving playback point ramps in time like changing a transport speed,
    // avoiding the abrupt pitch jump of an instantaneous delay-time change.
    const float delaySlewCoeff = 1.0f - std::exp (-1.0f
        / (static_cast<float> (currentSampleRate) * 0.075f));
    const float effectiveFeedback = delayMode == 2
        ? feedback + 0.20f * feedback * feedback : feedback;
#endif

    if (delayBypass->load() < 0.5f)
    for (int i = 0; i < numSamples; ++i)
    {
        const float macroMotion = modToDelay ? modulationBuffer[static_cast<size_t> (i)] * modAmount * characterDepth : 0.0f;
#if defined(__x86_64__) && JUCE_MAC
        smoothedDelayTimeSamples += delaySlewCoeff * (baseDelaySamples - smoothedDelayTimeSamples);
        const float wowWave = std::sin (static_cast<float> (tapeWowPhase)) * 0.76f
            + std::sin (static_cast<float> (tapeWowPhase * 0.67 + 1.13)) * 0.24f;
        const float flutterWave = std::sin (static_cast<float> (tapeFlutterPhase)) * 0.78f
            + std::sin (static_cast<float> (tapeFlutterPhase * 1.43 + 0.71)) * 0.22f;
        const float speedVariation = *tapeWow * characterWow * 0.010f * wowWave
            + *tapeFlutter * characterWow * 0.002f * flutterWave
            + macroMotion * 0.0018f;
        const float modulatedDelay = juce::jlimit (1.0f, static_cast<float> (capacity - 2),
            smoothedDelayTimeSamples / juce::jmax (0.90f, 1.0f + speedVariation));
#else
        const float wow = std::sin (static_cast<float> (tapeWowPhase)) * wowDepth + macroMotion * static_cast<float> (currentSampleRate * 0.0007);
        const float flutter = std::sin (static_cast<float> (tapeFlutterPhase)) * flutterDepth;
        const float modulatedDelay = juce::jlimit (1.0f, static_cast<float> (capacity - 2),
                                                   baseDelaySamples + wow + flutter);
#endif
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
#if defined(__x86_64__) && JUCE_MAC
            auto& toneState = delayToneState[static_cast<size_t> (ch)];
            const float recordAndFeedback = drySamples[static_cast<size_t> (ch)]
                + feedbackSource * effectiveFeedback;
            toneState += repeatToneCoeff * (recordAndFeedback - toneState);
#endif
            const float tapeLevel = 1.0f + saturation * 3.0f;
            const float modeDrive = delayMode == 0 ? 1.0f : (delayMode == 1 ? 1.35f : 1.8f);
#if defined(__x86_64__) && JUCE_MAC
            const float tapeDrive = tapeLevel * modeDrive;
            const float recordedSignal = delayMode == 0 ? recordAndFeedback
                : std::tanh (toneState * tapeDrive) / tapeDrive;
#else
            const float saturatedRepeat = delayMode == 0 ? feedbackSource
                : std::tanh (feedbackSource * tapeLevel * modeDrive) / std::tanh (tapeLevel * modeDrive);
#endif
            auto& line = delayLines[static_cast<size_t> (ch)];
            int& writePos = delayWritePositions[static_cast<size_t> (ch)];
#if defined(__x86_64__) && JUCE_MAC
            line[static_cast<size_t> (writePos)] = recordedSignal;
#else
            line[static_cast<size_t> (writePos)] =
                drySamples[static_cast<size_t> (ch)] + saturatedRepeat * feedback;
#endif
            float duckGain = 1.0f;
            if (duckSelection == 1 || duckSelection == 3)
            {
                const float detector = std::abs (inputBuffer.getReadPointer (ch)[i]);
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

    dryBuffer.makeCopyOf (buffer, true); // Post-delay signal is the reverb's parallel dry path.
    if (spaceBypass->load() < 0.5f)
    {
        // NOCTURNE Vintage Hall: an eight-line, stereo feedback-delay network.
        // The exposed controls remain Size, Damping, Mix and Type; all time,
        // diffusion, modulation and voicing constants are internal design choices.
        static constexpr std::array<float, 8> baseDelayMs {
            29.7f, 37.1f, 41.1f, 43.7f, 53.1f, 59.3f, 67.1f, 71.3f
        };
        static constexpr std::array<float, 8> profileDecay {
            1.25f, 2.35f, 1.85f, 4.00f, 6.20f, 5.10f, 1.55f, 0.85f
        };
        static constexpr std::array<float, 8> profileSize {
            0.78f, 0.92f, 0.88f, 1.00f, 1.24f, 1.12f, 0.72f, 0.48f
        };
        static constexpr std::array<float, 8> profileDamping {
            0.72f, 0.56f, 0.30f, 0.52f, 0.42f, 0.84f, 0.24f, 0.78f
        };
        static constexpr std::array<float, 8> profileWidth {
            0.78f, 0.92f, 1.00f, 1.00f, 1.00f, 0.98f, 0.66f, 0.86f
        };
        const int reverbProfile = juce::jlimit (0, 7, juce::roundToInt (reverbType->load()));
        const auto profile = static_cast<size_t> (reverbProfile);
        const float sizeControl = juce::jlimit (0.0f, 1.0f, reverbSize->load());
        const float dampingControl = juce::jlimit (0.0f, 1.0f, reverbDamping->load());
        const float decaySeconds = profileDecay[profile] * (0.58f + sizeControl * 0.54f);
        const float sizeScale = profileSize[profile] * (0.72f + sizeControl * 0.56f);
        const float profileDamp = juce::jlimit (0.0f, 1.0f,
            dampingControl * 0.72f + profileDamping[profile] * 0.28f);
        const float dampingCutoff = 12500.0f * std::pow (1800.0f / 12500.0f, profileDamp);
        const float dampingCoeff = std::exp (-juce::MathConstants<float>::twoPi
            * dampingCutoff / static_cast<float> (currentSampleRate));
        const float reverbMotion = modToReverb && ! modulationBuffer.empty()
            ? modulationBuffer[static_cast<size_t> (numSamples - 1)] * modAmount
                * (modCharacter == 3 ? 0.24f : 0.12f) : 0.0f;
        const float modRate = 2.53f + reverbMotion * 0.35f;
        const float modDepthSamples = static_cast<float> (currentSampleRate) * 0.0012f
            * (0.38f + std::abs (reverbMotion) * 0.20f);
        const float feedbackScale = freezeEnabled->load() > 0.5f ? 0.9995f : 1.0f;
        const int reverbCapacity = static_cast<int> (vintageReverbLines[0][0].size());
        const float stereoWidth = profileWidth[profile];

        for (int i = 0; i < numSamples; ++i)
        {
            vintageReverbModPhase += static_cast<double> (modRate / currentSampleRate);
            if (vintageReverbModPhase >= 1.0)
                vintageReverbModPhase -= 1.0;
            std::array<float, 2> wetOut { 0.0f, 0.0f };

            for (int ch = 0; ch < numChannels; ++ch)
            {
                const auto channel = static_cast<size_t> (ch);
                std::array<float, 8> taps {};
                float tapSum = 0.0f;
                for (size_t lineIndex = 0; lineIndex < taps.size(); ++lineIndex)
                {
                    auto& line = vintageReverbLines[channel][lineIndex];
                    int& write = vintageReverbWritePositions[channel][lineIndex];
                    const float channelOffset = ch == 0 ? 0.0f : 0.37f;
                    const float delaySamples = juce::jlimit (8.0f,
                        static_cast<float> (reverbCapacity - 4),
                        static_cast<float> (currentSampleRate) * baseDelayMs[lineIndex]
                            * 0.001f * sizeScale
                            + std::sin (juce::MathConstants<float>::twoPi
                                * (static_cast<float> (vintageReverbModPhase) + channelOffset
                                    + static_cast<float> (lineIndex) * 0.113f))
                                * modDepthSamples);
                    float readPosition = static_cast<float> (write) - delaySamples;
                    while (readPosition < 0.0f)
                        readPosition += static_cast<float> (reverbCapacity);
                    const int readA = static_cast<int> (readPosition) % reverbCapacity;
                    const int readB = (readA + 1) % reverbCapacity;
                    const float fraction = readPosition - std::floor (readPosition);
                    const float delayed = line[static_cast<size_t> (readA)] * (1.0f - fraction)
                        + line[static_cast<size_t> (readB)] * fraction;
                    auto& damped = vintageReverbDampingState[channel][lineIndex];
                    damped = dampingCoeff * damped + (1.0f - dampingCoeff) * delayed;
                    taps[lineIndex] = damped;
                    tapSum += damped;
                }

                // A Householder-style feedback mix keeps energy circulating while
                // preventing the eight delay lines from collapsing into one echo.
                const float input = buffer.getReadPointer (ch)[i];
                float outputSum = 0.0f;
                for (size_t lineIndex = 0; lineIndex < taps.size(); ++lineIndex)
                {
                    auto& line = vintageReverbLines[channel][lineIndex];
                    int& write = vintageReverbWritePositions[channel][lineIndex];
                    const float delaySeconds = baseDelayMs[lineIndex] * 0.001f * sizeScale;
                    const float reverbFeedback = freezeEnabled->load() > 0.5f ? 0.9995f
                        : std::pow (10.0f, -3.0f * delaySeconds / juce::jmax (0.25f, decaySeconds));
                    const float householder = taps[lineIndex] - 0.25f * tapSum;
                    const float polarity = (lineIndex & 1u) == 0u ? 1.0f : -1.0f;
                    line[static_cast<size_t> (write)] = input * (0.105f * polarity)
                        + householder * reverbFeedback * feedbackScale;
                    write = (write + 1) % reverbCapacity;
                    outputSum += taps[lineIndex];
                }
                wetOut[channel] = outputSum * 0.105f;
            }

            if (numChannels == 2)
            {
                const float mid = 0.5f * (wetOut[0] + wetOut[1]);
                const float side = 0.5f * (wetOut[0] - wetOut[1]) * stereoWidth;
                wetOut[0] = mid + side;
                wetOut[1] = mid - side;
            }
            for (int ch = 0; ch < numChannels; ++ch)
                buffer.getWritePointer (ch)[i] = wetOut[static_cast<size_t> (ch)];
        }

        const int spaceMode = juce::roundToInt (spaceCharacter->load() * 3.0f);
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
                    const float detector = std::abs (inputBuffer.getReadPointer (ch)[i]);
                    const float coeff = detector > duckEnvelope[channel] ? duckAttackCoeff : duckReleaseCoeff;
                    duckEnvelope[channel] = coeff * duckEnvelope[channel] + (1.0f - coeff) * detector;
                    const float activity = juce::jlimit (0.0f, 1.0f,
                        (duckEnvelope[channel] - threshold) / juce::jmax (0.001f, threshold * 3.0f));
                    duckGain = 1.0f - duckAmount * activity;
                }
                float reverbWet = shifted * duckGain;
                const int tailMode = juce::roundToInt (spaceTailMode->load() * 2.0f);
                const float gateLevel = std::abs (inputBuffer.getReadPointer (ch)[i]);
                if (gateLevel > gateThreshold->load())
                    gateHoldSamples[channel] = static_cast<int> (currentSampleRate * gateHold->load() * 0.001f);
                else if (gateHoldSamples[channel] > 0)
                    --gateHoldSamples[channel];
                if (tailMode == 1)
                    reverbWet *= gateHoldSamples[channel] > 0 ? 1.0f : 0.0f;
                else if (tailMode == 2)
                {
                    const float coeff = reverbWet > gateEnvelope[channel] ? 0.9985f : 0.99995f;
                    gateEnvelope[channel] = coeff * gateEnvelope[channel] + (1.0f - coeff) * std::abs (reverbWet);
                    const float bloom = juce::jlimit (0.0f, 1.0f, gateEnvelope[channel] * 18.0f);
                    reverbWet *= bloom;
                }
                const float mix = *reverbMix;
                buffer.getWritePointer (ch)[i] = inputBuffer.getReadPointer (ch)[i] * (1.0f - mix)
                    + reverbWet * mix;
            }
        }
    }

    // Cassette output: soft compression, subtle modulated tape-time wobble and dark saturation.
    if (cassetteMode->load() > 0.5f)
        for (int ch = 0; ch < numChannels; ++ch)
        {
            auto* data = buffer.getWritePointer (ch);
            for (int i = 0; i < numSamples; ++i)
            {
                const auto c = static_cast<size_t> (ch);
                auto& line = cassetteLines[c]; int& wr = cassetteWrite[c];
                const float x = data[i];
                line[static_cast<size_t> (wr)] = x;
                const float wobble = std::sin (static_cast<float> (cassettePhase)) * static_cast<float> (currentSampleRate * 0.00022);
                const float delay = juce::jlimit (2.0f, static_cast<float> (line.size() - 2), static_cast<float> (currentSampleRate * 0.0025) + wobble);
                float pos = static_cast<float> (wr) - delay; while (pos < 0.0f) pos += static_cast<float> (line.size());
                const int a = static_cast<int> (pos) % static_cast<int> (line.size());
                const int b = (a + 1) % static_cast<int> (line.size()); const float f = pos - std::floor (pos);
                const float wow = line[static_cast<size_t> (a)] * (1.0f - f) + line[static_cast<size_t> (b)] * f;
                wr = (wr + 1) % static_cast<int> (line.size());
                const float compressed = (x * 0.78f + wow * 0.22f) / (1.0f + std::abs (x) * 1.8f);
                preampLowState[c] += 0.045f * (compressed - preampLowState[c]);
                data[i] = std::tanh (preampLowState[c] * 1.18f);
                cassettePhase += juce::MathConstants<double>::twoPi * 0.32 / currentSampleRate;
                if (cassettePhase >= juce::MathConstants<double>::twoPi) cassettePhase -= juce::MathConstants<double>::twoPi;
            }
        }

    // Post-effect cabinet voicings are filter models, not third-party measured IR captures.
    // Post-effect cabinet shaping: cascaded high-pass and low-pass stages.
    const int cabMode = juce::roundToInt (cabinetMode->load() * 3.0f);
    if (cabMode != 0)
    {
        const float filterMotion = modToFilter && ! modulationBuffer.empty()
            ? modulationBuffer[static_cast<size_t> (numSamples - 1)] * modAmount * (modCharacter == 3 ? 0.22f : 0.10f) : 0.0f;
        const float lowCutHz = (cabMode == 1 ? 75.0f : (cabMode == 2 ? 115.0f : 420.0f)) * (1.0f + filterMotion * 0.22f);
        const float highCutHz = (cabMode == 1 ? 6200.0f : (cabMode == 2 ? 4300.0f : 2800.0f)) * (1.0f - filterMotion * 0.30f);
        const float hpCoeff = std::exp (-juce::MathConstants<float>::twoPi * lowCutHz / static_cast<float> (currentSampleRate));
        const float lpCoeff = 1.0f - std::exp (-juce::MathConstants<float>::twoPi * highCutHz / static_cast<float> (currentSampleRate));
        for (int ch = 0; ch < numChannels; ++ch)
        {
            const auto channel = static_cast<size_t> (ch);
            auto* data = buffer.getWritePointer (ch);
            for (int i = 0; i < numSamples; ++i)
            {
                const float x = data[i];
                const float highPassed = hpCoeff * (cabinetHighState[channel] + x - cabinetHighInput[channel]);
                cabinetHighInput[channel] = x;
                cabinetHighState[channel] = highPassed;
                cabinetLowState[channel] = lpCoeff * highPassed + (1.0f - lpCoeff) * cabinetLowState[channel];
                data[i] = cabinetLowState[channel];
            }
        }
    }

    // Three-band EQ: broad low, mid and high bands with independent +/-12 dB gain.
    if (eqBypass->load() < 0.5f)
    {
        const float lowGain = juce::Decibels::decibelsToGain (eqLow->load());
        const float midGain = juce::Decibels::decibelsToGain (eqMid->load());
        const float highGain = juce::Decibels::decibelsToGain (eqHigh->load());
        const float lc = 1.0f - std::exp (-juce::MathConstants<float>::twoPi * 180.0f / static_cast<float> (currentSampleRate));
        const float mlc = 1.0f - std::exp (-juce::MathConstants<float>::twoPi * 450.0f / static_cast<float> (currentSampleRate));
        const float mhc = 1.0f - std::exp (-juce::MathConstants<float>::twoPi * 1800.0f / static_cast<float> (currentSampleRate));
        for (int ch = 0; ch < numChannels; ++ch)
        {
            const auto c = static_cast<size_t> (ch); auto* data = buffer.getWritePointer (ch);
            for (int i = 0; i < numSamples; ++i)
            {
                const float x = data[i];
                eqLowState[c] += lc * (x - eqLowState[c]);
                eqMidLowState[c] += mlc * (x - eqMidLowState[c]);
                eqMidHighState[c] += mhc * (x - eqMidHighState[c]);
                const float low = eqLowState[c];
                const float mid = eqMidHighState[c] - eqMidLowState[c];
                const float high = x - eqMidHighState[c];
                data[i] = x + low * (lowGain - 1.0f) + mid * (midGain - 1.0f) + high * (highGain - 1.0f);
            }
        }
    }
    if (heavyAfterEffects)
        processHeavyInsert();

    // A cabinet IR belongs to the Heavy cabinet stage. Do not let it color
    // unrelated signal paths or remain active when Heavy/cabinet is bypassed.
    if (heavyEnabled->load (std::memory_order_relaxed) >= 0.5f
        && heavyCabinetBypass->load (std::memory_order_relaxed) < 0.5f
        && cabinetIrEnabled->load (std::memory_order_relaxed) >= 0.5f)
    {
        const int copySamples = juce::jmin (numSamples, cabinetIrDryBuffer.getNumSamples());
        for (int ch = 0; ch < numChannels; ++ch)
            cabinetIrDryBuffer.copyFrom (ch, 0, buffer, ch, 0, copySamples);
        juce::dsp::AudioBlock<float> block (buffer);
        juce::dsp::ProcessContextReplacing<float> context (block);
        cabinetConvolution.process (context);

        // Keep a small amount of the un-convolved transient for pick attack and
        // presence. This avoids an overly dark/soft result from a strongly voiced IR.
        constexpr float irWet = 0.82f;
        for (int ch = 0; ch < numChannels; ++ch)
        {
            auto* out = buffer.getWritePointer (ch);
            const auto* dry = cabinetIrDryBuffer.getReadPointer (ch);
            for (int i = 0; i < copySamples; ++i)
                out[i] = dry[i] * (1.0f - irWet) + out[i] * irWet;
        }
    }

    buffer.applyGain (outputGain);

    // Measure the current output signal level after processing.
    std::array<double, 2> outputBlockEnergy { 0.0, 0.0 };
    for (int ch = 0; ch < numChannels; ++ch)
    {
        const auto* outputData = buffer.getReadPointer (ch);
        for (int i = 0; i < numSamples; ++i)
        {
            const double sample = static_cast<double> (outputData[i]);
            outputBlockEnergy[static_cast<size_t> (ch)] += sample * sample;
        }
    }
    std::array<float, 2> outputBlockLevels { 0.0f, 0.0f };
    if (numSamples > 0)
        for (int ch = 0; ch < 2; ++ch)
            outputBlockLevels[static_cast<size_t> (ch)] =
                static_cast<float> (std::sqrt (outputBlockEnergy[static_cast<size_t> (ch)] / numSamples));
    if (getTotalNumOutputChannels() == 1)
        outputBlockLevels[1] = outputBlockLevels[0];

    for (int ch = 0; ch < 2; ++ch)
        outputLevel[static_cast<size_t> (ch)].store (outputBlockLevels[static_cast<size_t> (ch)],
                                                    std::memory_order_relaxed);
    if (numSamples > 0 && numChannels > 0)
        for (int point = 0; point < 64; ++point)
        {
            const int sampleIndex = point * (numSamples - 1) / 63;
            float sample = 0.0f;
            for (int ch = 0; ch < numChannels; ++ch)
                sample += buffer.getReadPointer (ch)[sampleIndex];
            sample /= static_cast<float> (numChannels);
            outputWaveform[static_cast<size_t> (point)].store (
                juce::jlimit (-1.0f, 1.0f, sample), std::memory_order_relaxed);
        }
}

juce::AudioProcessorEditor* NOCTURNEFXAudioProcessor::createEditor()
{
    return new NOCTURNEFXAudioProcessorEditor (*this);
}

bool NOCTURNEFXAudioProcessor::loadCabinetImpulseResponse (const juce::File& file)
{
    if (! file.existsAsFile() || ! file.hasFileExtension ("wav"))
        return false;
    cabinetConvolution.loadImpulseResponse (file,
        juce::dsp::Convolution::Stereo::yes,
        juce::dsp::Convolution::Trim::yes,
        131072,
        juce::dsp::Convolution::Normalise::yes);
    cabinetIrPath = file.getFullPathName();
    parameters.state.setProperty ("cabinetIrPath", cabinetIrPath, nullptr);
    return true;
}

bool NOCTURNEFXAudioProcessor::loadFactoryCabinetImpulseResponse (int index)
{
    struct FactoryIR
    {
        const char* resource;
        const char* displayName;
    };
    static const std::array<FactoryIR, 5> factoryIRs {{
        { "NOCTURNE_Vintage_4x12_wav", "Vintage 4x12" },
        { "NOCTURNE_Modern_4x12_wav", "Modern 4x12" },
        { "NOCTURNE_Doom_4x12_wav", "Doom 4x12" },
        { "NOCTURNE_OpenBack_2x12_wav", "Open Back 2x12" },
        { "NOCTURNE_FuzzWall_wav", "Fuzz Wall" }
    }};
    if (! juce::isPositiveAndBelow (index, (int) factoryIRs.size()))
        return false;

    int dataSize = 0;
    const char* resourceName = nullptr;
    for (int resourceIndex = 0; resourceIndex < BinaryData::namedResourceListSize; ++resourceIndex)
    {
        const char* candidateName = BinaryData::namedResourceList[resourceIndex];
        if (juce::String (candidateName).endsWith (factoryIRs[(size_t) index].resource))
        {
            resourceName = candidateName;
            break;
        }
    }
    const auto* data = resourceName != nullptr ? BinaryData::getNamedResource (resourceName, dataSize) : nullptr;
    if (data == nullptr || dataSize <= 0)
        return false;

    juce::WavAudioFormat wavFormat;
    std::unique_ptr<juce::AudioFormatReader> reader (
        wavFormat.createReaderFor (new juce::MemoryInputStream (data, (size_t) dataSize, false), true));
    if (reader == nullptr || reader->lengthInSamples <= 0 || reader->numChannels < 1 || reader->numChannels > 2)
        return false;

    const auto boundedLength = juce::jmin (reader->lengthInSamples, static_cast<decltype (reader->lengthInSamples)> (131072));
    const int length = static_cast<int> (boundedLength);
    juce::AudioBuffer<float> impulse ((int) reader->numChannels, length);
    if (! reader->read (&impulse, 0, length, 0, true, true))
        return false;

    const double irSampleRate = reader->sampleRate;
    cabinetConvolution.loadImpulseResponse (std::move (impulse), irSampleRate,
        reader->numChannels == 1 ? juce::dsp::Convolution::Stereo::no : juce::dsp::Convolution::Stereo::yes,
        juce::dsp::Convolution::Trim::yes, juce::dsp::Convolution::Normalise::yes);
    cabinetIrPath = "factory:" + juce::String (index);
    parameters.state.setProperty ("cabinetIrPath", cabinetIrPath, nullptr);
    return true;
}

int NOCTURNEFXAudioProcessor::getFactoryCabinetImpulseResponseIndex() const
{
    return cabinetIrPath.startsWith ("factory:") ? cabinetIrPath.substring (8).getIntValue() : -1;
}

juce::String NOCTURNEFXAudioProcessor::getCabinetImpulseResponseName() const
{
    if (cabinetIrPath.startsWith ("factory:"))
    {
        const int index = cabinetIrPath.substring (8).getIntValue();
        const std::array<juce::String, 5> names { "Vintage 4x12", "Modern 4x12", "Doom 4x12", "Open Back 2x12", "Fuzz Wall" };
        return juce::isPositiveAndBelow (index, (int) names.size()) ? names[(size_t) index] : "Factory IR";
    }
    return cabinetIrPath.isNotEmpty() ? juce::File (cabinetIrPath).getFileName() : "No user IR loaded";
}

bool NOCTURNEFXAudioProcessor::loadNamModel (const juce::File& file)
{
    if (! namModelHost.load (file, currentSampleRate, currentMaxBlockSize))
        return false;
    namModelPath = file.getFullPathName();
    parameters.state.setProperty ("namModelPath", namModelPath, nullptr);
    return true;
}

juce::String NOCTURNEFXAudioProcessor::getNamModelName() const
{
    return namModelHost.getModelName();
}

juce::String NOCTURNEFXAudioProcessor::getNamModelLoadError() const
{
    return namModelHost.getLastError();
}

void NOCTURNEFXAudioProcessor::restoreAuxiliaryAssetsFromState()
{
    cabinetIrPath = parameters.state.getProperty ("cabinetIrPath").toString();
    namModelPath = parameters.state.getProperty ("namModelPath").toString();
    if (cabinetIrPath.startsWith ("factory:"))
        loadFactoryCabinetImpulseResponse (cabinetIrPath.substring (8).getIntValue());
    else if (cabinetIrPath.isNotEmpty() && juce::File (cabinetIrPath).existsAsFile())
        loadCabinetImpulseResponse (juce::File (cabinetIrPath));
    if (namModelPath.isNotEmpty() && juce::File (namModelPath).existsAsFile())
        loadNamModel (juce::File (namModelPath));
}

void NOCTURNEFXAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    state.setProperty ("cabinetIrPath", cabinetIrPath, nullptr);
    state.setProperty ("namModelPath", namModelPath, nullptr);
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void NOCTURNEFXAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName (parameters.state.getType()))
    {
        parameters.replaceState (juce::ValueTree::fromXml (*xml));
        cabinetIrPath = parameters.state.getProperty ("cabinetIrPath").toString();
        namModelPath = parameters.state.getProperty ("namModelPath").toString();
        if (currentSampleRate > 0.0)
            restoreAuxiliaryAssetsFromState();
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new NOCTURNEFXAudioProcessor();
}
