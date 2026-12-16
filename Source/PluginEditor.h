#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include <array>
#include <memory>
#include <vector>

class NocturneLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    explicit NocturneLookAndFeel (juce::AudioProcessorValueTreeState&);
    void drawRotarySlider (juce::Graphics&, int, int, int, int, float,
                           float, float, juce::Slider&) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool, bool) override;
    void drawToggleButton (juce::Graphics&, juce::ToggleButton&, bool, bool) override;
    void drawButtonText (juce::Graphics&, juce::TextButton&, bool, bool) override;
    juce::Font getComboBoxFont (juce::ComboBox&) override;
    void positionComboBoxText (juce::ComboBox&, juce::Label&) override;
    void drawComboBox (juce::Graphics&, int, int, bool, int, int, int, int, juce::ComboBox&) override;
    void drawPopupMenuBackground (juce::Graphics&, int, int) override;
    void drawPopupMenuItem (juce::Graphics&, const juce::Rectangle<int>&, bool, bool, bool,
                            bool, bool, const juce::String&, const juce::String&,
                            const juce::Drawable*, const juce::Colour*) override;
private:
    juce::AudioProcessorValueTreeState& parameterState;
    juce::Image knobOnImage, knobOffImage, dropDownImage, pageButtonImage, settingsImage, savePresetImage, namLoaderImage;
    std::shared_ptr<juce::Drawable> switchArtwork;
};

class NOCTURNEFXAudioProcessorEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit NOCTURNEFXAudioProcessorEditor (NOCTURNEFXAudioProcessor&);
    ~NOCTURNEFXAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;
#if JucePlugin_Build_Standalone
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
#endif
    void timerCallback() override;
    void refreshKnobArtworkForBypass (const juce::String& bypassID);
    void loadFactoryPreset (int index);
    void loadBassPreset (int index);
    void refreshPresetList();
    void saveUserPreset();

private:
    NOCTURNEFXAudioProcessor& audioProcessor;
    NocturneLookAndFeel nocturneLookAndFeel;
    juce::TooltipWindow tooltipWindow;
    juce::Image mainBackgroundImage, crescentLogoImage, nocturneWordmarkImage;
    std::shared_ptr<juce::Drawable> backgroundArtwork;
    std::shared_ptr<juce::Drawable> sigilArtwork;
    std::shared_ptr<juce::Drawable> wordmarkArtwork;
    std::shared_ptr<juce::Drawable> panelTextureArtwork;
    std::shared_ptr<juce::Drawable> voiceTextureArtwork;

    static constexpr int parameterCount = 39;
    std::array<std::unique_ptr<juce::Slider>, parameterCount> sliders;
    std::array<std::unique_ptr<juce::Label>, parameterCount> labels;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, parameterCount> attachments;
    std::array<std::unique_ptr<juce::ToggleButton>, 8> bypassButtons;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>, 8> bypassAttachments;
    juce::ToggleButton pingPongButton { "PING-PONG" };
    juce::ToggleButton compressorButton { "COMP OFF" };
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> compressorAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> pingPongAttachment;
#if JucePlugin_Build_Standalone
    juce::TextButton exitStandaloneButton { "EXIT" };
    juce::Point<int> standaloneWindowDragOffset;
    bool draggingStandaloneWindow = false;
#endif
    juce::ComboBox presetSelector;
    juce::ComboBox factoryIrSelector;
    juce::TextButton importCabinetIrButton { "LOAD CABINET IR" };
    juce::ToggleButton cabinetIrEnabledButton { "USER IR OFF" };
    juce::Label cabinetIrNameLabel;
    juce::TextButton importNamModelButton { "LOAD NAM MODEL" };
    juce::ToggleButton namModelEnabledButton { "NAM AMP OFF" };
    juce::Label namModelNameLabel;
    juce::TextButton namLoaderArtworkButton { "" };
    juce::Label namLoaderLinkLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> namModelEnabledAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> cabinetIrEnabledAttachment;
    juce::TextButton savePresetButton;
    juce::TextButton settingsPageButton { "" };
    juce::TextButton effectsPageButton { "EFFECTS" };
    juce::TextButton voicePageButton { "MODULATION" };
    juce::TextButton tonePageButton { "TONE" };
    juce::TextButton heavyPageButton { "HEAVY" };
    juce::TextButton tunerButton { "OPEN TUNER" };
    bool tunerOpen = false;
    int currentPage = 0; // 0 = Effects, 1 = Modular Voice, 2 = Tone, 3 = Settings, 4 = Heavy
    std::array<std::unique_ptr<juce::Slider>, 11> heavySliders;
    std::array<std::unique_ptr<juce::Label>, 11> heavyLabels;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, 11> heavyAttachments;
    std::array<std::unique_ptr<juce::ToggleButton>, 3> heavyBypassButtons;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>, 3> heavyBypassAttachments;
    std::array<std::unique_ptr<juce::ComboBox>, 4> heavySelectors;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>, 4> heavySelectorAttachments;
    juce::ToggleButton heavyMasterButton { "HEAVY OFF" };
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> heavyMasterAttachment;
    void setPage (int page);
    std::array<std::unique_ptr<juce::ComboBox>, 6> modeSelectors;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>, 6> modeAttachments;
    juce::ComboBox reverbTypeSelector;
    juce::Label reverbTypeLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> reverbTypeAttachment;
    juce::ToggleButton freezeButton { "FREEZE" };
    juce::ToggleButton cassetteButton { "CASSETTE" };
    juce::ToggleButton voiceBypassButton { "VOICE OFF" };
    juce::ToggleButton modulationGlobalBypassButton { "VOICE OFF" };
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> modulationGlobalBypassAttachment;
    std::array<juce::ToggleButton, 6> modulationModuleButtons;
    std::array<std::array<std::unique_ptr<juce::Slider>, 2>, 6> modulationModuleSliders;
    std::array<std::array<std::unique_ptr<juce::Label>, 2>, 6> modulationModuleLabels;
    std::array<std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, 2>, 6> modulationModuleAttachments;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>, 6> modulationModuleButtonAttachments;
#if defined(__x86_64__) && JUCE_MAC
    juce::ComboBox voiceModeSelector;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> voiceModeAttachment;
    std::array<std::unique_ptr<juce::ComboBox>, 3> voiceTextureModeSelectors;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>, 3> voiceTextureModeAttachments;
#else
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> voiceBypassAttachment;
#endif
    juce::ComboBox modulationCharacterSelector;
    juce::ComboBox modulationTargetSelector;
    juce::Label modulationCharacterLabel;
    juce::Label modulationTargetLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> modulationCharacterAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> modulationTargetAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> freezeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> cassetteAttachment;
    juce::File presetFolder;
    std::vector<juce::File> presetFiles;
    bool changingPresetList = false;
    std::array<float, 2> displayedInputLevel { 0.0f, 0.0f };
    std::array<float, 2> displayedOutputLevel { 0.0f, 0.0f };
    std::array<float, 64> displayedVoiceWaveform {};
#if defined(__x86_64__) && JUCE_MAC
    std::array<float, 64> displayedProcessedVoiceWaveform {};
    juce::ComboBox voicePresetSelector;
    int displayedVoiceMode = -1;
    juce::Slider voiceOutputSlider;
    juce::Label voiceOutputLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> voiceOutputAttachment;
#endif
#if defined(__x86_64__) && JUCE_MAC
    juce::Slider transposeSlider;
    juce::Label transposeLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> transposeAttachment;
#endif
    int visualizerFrame = 0;
    bool layoutReady = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NOCTURNEFXAudioProcessorEditor)
};
