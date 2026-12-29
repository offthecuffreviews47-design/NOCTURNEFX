#pragma once

#include <JuceHeader.h>
#include "NamModelHost.h"
#include <array>
#include <cstdint>
#include <vector>

class NOCTURNEFXAudioProcessor final : public juce::AudioProcessor
{
public:
    NOCTURNEFXAudioProcessor();
    ~NOCTURNEFXAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 8.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;
    bool loadCabinetImpulseResponse (const juce::File& file);
    bool loadFactoryCabinetImpulseResponse (int index);
    int getFactoryCabinetImpulseResponseIndex() const;
    juce::String getCabinetImpulseResponseName() const;
    bool loadNamModel (const juce::File& file);
    juce::String getNamModelName() const;
    juce::String getNamModelLoadError() const;
    void restoreAuxiliaryAssetsFromState();

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    juce::AudioProcessorValueTreeState parameters;

    // Current per-block signal levels published atomically for the editor meters.
    std::array<std::atomic<float>, 2> inputLevel { 0.0f, 0.0f };
    std::array<std::atomic<float>, 2> outputLevel { 0.0f, 0.0f };
    std::array<std::atomic<float>, 64> inputWaveform {};
    std::array<std::atomic<float>, 64> outputWaveform {};
    std::array<std::atomic<float>, 64> voiceWaveform {};
#if defined(__x86_64__) && JUCE_MAC
    std::array<std::atomic<float>, 64> processedVoiceWaveform {};
#endif
    // Shared tuner state is available to every platform's editor. The current
    // pitch-analysis implementation remains platform-gated in PluginProcessor.cpp.
    std::atomic<float> tunerFrequencyHz { 0.0f };
    std::atomic<bool> tunerAnalysisEnabled { false };
    std::atomic<float> compressorGainReductionDb { 0.0f };

private:
    juce::dsp::Chorus<float> chorus; // Retained for state/layout compatibility; the CE-2W-style engine below is used for processing.
    std::array<std::vector<float>, 2> chorusDelayLines;
    std::array<int, 2> chorusWritePositions { 0, 0 };
    std::array<float, 2> chorusToneState { 0.0f, 0.0f };
    double chorusPhase = 0.0;
    juce::dsp::Compressor<float> compressor;
    juce::dsp::Reverb reverb; // Retained for compatibility; the vintage FDN engine below performs reverb processing.
    std::array<std::array<std::vector<float>, 8>, 2> vintageReverbLines;
    std::array<std::array<int, 8>, 2> vintageReverbWritePositions {};
    std::array<std::array<float, 8>, 2> vintageReverbDampingState {};
    double vintageReverbModPhase = 0.0;
    juce::dsp::Convolution cabinetConvolution;
    juce::AudioBuffer<float> cabinetIrDryBuffer;
    NamModelHost namModelHost;
    juce::AudioBuffer<float> namModelBuffer;
    juce::String namModelPath;
    int currentMaxBlockSize = 512;
    std::atomic<float>* namModelEnabled = nullptr;
    std::atomic<float>* cabinetIrEnabled = nullptr;
    juce::String cabinetIrPath;
    juce::dsp::Reverb::Parameters reverbParameters;

    std::array<std::vector<float>, 2> delayLines;
#if defined(__x86_64__) && JUCE_MAC
    std::array<float, 2> delayToneState { 0.0f, 0.0f };
    float smoothedDelayTimeSamples = 0.0f;
    struct FormantBiquadState { float x1 = 0.0f, x2 = 0.0f, y1 = 0.0f, y2 = 0.0f; };
    std::array<std::array<FormantBiquadState, 3>, 2> voiceFormantStates {};
    std::array<float, 2> voiceHoldSamples { 0.0f, 0.0f };
    std::array<float, 2> voiceGateEnvelope { 1.0f, 1.0f };
    double voiceHoldPhase = 0.0;
    double voiceStutterPhase = 0.0;
#endif
    std::array<std::vector<float>, 2> flangerLines;
    std::array<int, 2> flangerWritePositions { 0, 0 };
    double flangerPhase = 0.0;
    double tremoloPhase = 0.0;
    std::array<float, 2> eqLowState { 0.0f, 0.0f }, eqMidLowState { 0.0f, 0.0f }, eqMidHighState { 0.0f, 0.0f }, overdriveToneState { 0.0f, 0.0f };
    std::array<std::vector<float>, 2> pitchLines;
#if defined(__x86_64__) && JUCE_MAC
    std::array<std::vector<float>, 2> transposeLines;
    std::array<int, 2> transposeWritePositions { 0, 0 };
    std::array<double, 2> transposePhases { 0.0, 0.0 };
    std::vector<float> tunerHistory;
    int tunerHistoryWrite = 0;
    int tunerHistoryCount = 0;
    int tunerAnalysisCountdown = 0;
#endif
    std::array<std::vector<float>, 2> subLines;
    std::array<std::vector<float>, 2> combLines;
    std::array<int, 2> subWrite { 0, 0 };
    std::array<double, 2> subPhases { 0.0, 0.0 };
    std::array<float, 2> bassLowState { 0.0f, 0.0f };
    std::array<float, 2> bassHighState { 0.0f, 0.0f };
    std::array<float, 2> bassHighInput { 0.0f, 0.0f };
    std::array<std::vector<float>, 2> cassetteLines;
    std::array<int, 2> cassetteWrite { 0, 0 };
    double cassettePhase = 0.0;
    std::array<int, 2> combWrite { 0, 0 };
    std::array<float, 2> gateEnvelope { 0.0f, 0.0f };
    std::array<int, 2> gateHoldSamples { 0, 0 };
    std::array<float, 2> noiseState { 0.0f, 0.0f };
    std::array<float, 2> preampLowState { 0.0f, 0.0f };
    std::array<float, 2> transientEnvelope { 0.0f, 0.0f };
    std::uint32_t noiseSeed = 0x1234567u;
    std::array<int, 2> pitchWritePositions { 0, 0 };
    std::array<double, 2> pitchPhases { 0.0, 0.0 };
    std::array<float, 2> duckEnvelope { 0.0f, 0.0f };
    std::array<float, 2> cabinetLowState { 0.0f, 0.0f };
    std::array<float, 2> cabinetHighInput { 0.0f, 0.0f };
    std::array<float, 2> cabinetHighState { 0.0f, 0.0f };
    std::array<float, 2> heavyAmpToneState { 0.0f, 0.0f };
    std::array<float, 2> heavyBlackstarLowState { 0.0f, 0.0f };
    std::array<float, 2> heavyBlackstarMidLowState { 0.0f, 0.0f };
    std::array<float, 2> heavyBlackstarMidHighState { 0.0f, 0.0f };
    std::array<float, 2> heavyBlackstarTopState { 0.0f, 0.0f };
    std::array<float, 2> heavyCabinetInputState { 0.0f, 0.0f };
    std::array<float, 2> heavyCabinetHighState { 0.0f, 0.0f };
    std::array<float, 2> heavyCabinetLowState { 0.0f, 0.0f };
    std::array<float, 2> heavyDoomLowState { 0.0f, 0.0f };
    std::array<float, 2> heavyGateEnvelope { 0.0f, 0.0f };
    std::array<float, 2> heavyFuzzPreInput { 0.0f, 0.0f };
    std::array<float, 2> heavyFuzzPreHighpass { 0.0f, 0.0f };
    std::array<float, 2> heavyFuzzPostLowpass { 0.0f, 0.0f };
    std::array<float, 2> heavyFuzzPrevious { 0.0f, 0.0f };
    juce::AudioBuffer<float> dryBuffer;
    juce::AudioBuffer<float> inputBuffer;
    std::array<int, 2> delayWritePositions { 0, 0 };
    double currentSampleRate = 44100.0;
    double tapeWowPhase = 0.0;
    double tapeFlutterPhase = 0.0;
    double modulationPhase = 0.0;
    double modulationSecondaryPhase = 0.0;
    float modulationRandom = 0.0f;
    std::uint32_t modulationRandomSeed = 0x6d2b79f5u;
    std::vector<float> modulationBuffer;
    std::array<double, 2> synthPhases { 0.0, 0.0 };
    double synthLfoPhase = 0.0;
    float synthEnvelope = 0.0f;

    std::atomic<float>* drive = nullptr;
    std::atomic<float>* tone = nullptr;
    std::atomic<float>* chorusRate = nullptr;
    std::atomic<float>* chorusDepth = nullptr;
    std::atomic<float>* chorusMix = nullptr;
    std::atomic<float>* chorusMode = nullptr;
    std::atomic<float>* flangerRate = nullptr;
    std::atomic<float>* flangerDepth = nullptr;
    std::atomic<float>* flangerFeedback = nullptr;
    std::atomic<float>* flangerMix = nullptr;
    std::atomic<float>* flangerBypass = nullptr;
    std::atomic<float>* compressorAmount = nullptr;
    std::atomic<float>* compressorBypass = nullptr;
    std::atomic<float>* tremoloRate = nullptr;
    std::atomic<float>* tremoloDepth = nullptr;
    std::atomic<float>* tremoloBypass = nullptr;
    std::atomic<float>* eqLow = nullptr;
    std::atomic<float>* eqMid = nullptr;
    std::atomic<float>* eqHigh = nullptr;
    std::atomic<float>* eqBypass = nullptr;
    std::atomic<float>* overdriveGain = nullptr;
    std::atomic<float>* overdriveTone = nullptr;
    std::atomic<float>* overdriveBypass = nullptr;
    std::atomic<float>* delayTime = nullptr;
    std::atomic<float>* delayFeedback = nullptr;
    std::atomic<float>* delayMix = nullptr;
    std::atomic<float>* tapeSaturation = nullptr;
    std::atomic<float>* tapeWow = nullptr;
    std::atomic<float>* tapeFlutter = nullptr;
    std::atomic<float>* tapePingPong = nullptr;
    std::atomic<float>* reverbSize = nullptr;
    std::atomic<float>* reverbDamping = nullptr;
    std::atomic<float>* reverbMix = nullptr;
    std::atomic<float>* reverbType = nullptr;
    std::atomic<float>* output = nullptr;
    std::atomic<float>* preampBypass = nullptr;
    std::atomic<float>* voiceBypass = nullptr;
    std::atomic<float>* chorusBypass = nullptr;
    std::atomic<float>* delayBypass = nullptr;
    std::atomic<float>* spaceBypass = nullptr;
    std::atomic<float>* synthTune = nullptr;
    std::atomic<float>* synthShape = nullptr;
    std::atomic<float>* synthRate = nullptr;
    std::atomic<float>* synthDepth = nullptr;
    std::atomic<float>* synthMix = nullptr;
#if defined(__x86_64__) && JUCE_MAC
    std::atomic<float>* synthMode = nullptr;
    std::atomic<float>* synthOutputGain = nullptr;
#endif
    std::atomic<float>* delayCharacter = nullptr;
    std::atomic<float>* spaceCharacter = nullptr;
    std::atomic<float>* cabinetMode = nullptr;
    std::atomic<float>* duckMode = nullptr;
    std::atomic<float>* duckDepth = nullptr;
    std::atomic<float>* duckThreshold = nullptr;
    std::atomic<float>* duckRelease = nullptr;
    std::atomic<float>* bassMode = nullptr;
    std::atomic<float>* bassMix = nullptr;
    std::atomic<float>* bassDrive = nullptr;
    std::atomic<float>* combMode = nullptr;
    std::atomic<float>* combMix = nullptr;
    std::atomic<float>* combTune = nullptr;
    std::atomic<float>* spaceTailMode = nullptr;
    std::atomic<float>* gateThreshold = nullptr;
    std::atomic<float>* gateHold = nullptr;
    std::atomic<float>* preampVoice = nullptr;
    std::atomic<float>* transientAmount = nullptr;
    std::atomic<float>* freezeEnabled = nullptr;
    std::atomic<float>* modulationLink = nullptr;
    std::atomic<float>* modulationAmount = nullptr;
    std::atomic<float>* modulationSpeed = nullptr;
    std::atomic<float>* modulationCharacter = nullptr;
    std::atomic<float>* modulationTarget = nullptr;
    std::atomic<float>* cassetteMode = nullptr;
    std::atomic<float>* heavyAmpDrive = nullptr;
    std::atomic<float>* heavyAmpTone = nullptr;
    std::atomic<float>* heavyAmpCharacter = nullptr;
    std::atomic<float>* heavyFuzzDrive = nullptr;
    std::atomic<float>* heavyFuzzBlend = nullptr;
    std::atomic<float>* heavyFuzzCharacter = nullptr;
    std::atomic<float>* heavyFuzzModel = nullptr;
    std::atomic<float>* heavyFuzzTone = nullptr;
    std::atomic<float>* heavyFuzzTightness = nullptr;
    std::atomic<float>* heavyCabinetTone = nullptr;
    std::atomic<float>* heavyDoomWeight = nullptr;
    std::atomic<float>* heavyDoomDensity = nullptr;
    std::atomic<float>* heavyGateThreshold = nullptr;
    std::atomic<float>* heavyAmpBypass = nullptr;
    std::atomic<float>* heavyFuzzBypass = nullptr;
    std::atomic<float>* heavyCabinetBypass = nullptr;
    std::atomic<float>* heavyEnabled = nullptr;
    std::atomic<float>* heavyRouting = nullptr;
    std::atomic<float>* heavyMix = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NOCTURNEFXAudioProcessor)
};
