cmake_minimum_required(VERSION 3.22)

project(NOCTURNEFX VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_OSX_DEPLOYMENT_TARGET "13.0" CACHE STRING "Minimum macOS version")

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.4
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(NOCTURNEFX
    COMPANY_NAME "NOCTURNE FX"
    BUNDLE_ID "com.offthecuffreviews.nocturnefx"
    PLUGIN_MANUFACTURER_CODE OTCF
    PLUGIN_CODE NTFX
    PRODUCT_NAME "NOCTURNE FX"
    FORMATS VST3 Standalone
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

juce_generate_juce_header(NOCTURNEFX)

juce_add_binary_data(NOCTURNEFXArtwork
    SOURCES
        Assets/Background.jpeg
        Assets/NocturneBackground.svg
        Assets/NocturneSigil.svg
        Assets/NocturneWordmark.svg
        Assets/NocturneKnob.svg
        Assets/NocturneSwitch.svg
        Assets/NocturnePanelTexture.svg
        Assets/NocturneVoiceTexture.svg
        Assets/Knob-On.PNG
        Assets/Knob-Off.PNG
        Assets/drop-down.PNG
        Assets/Buttons.PNG
        Assets/Logo1.PNG
        Assets/Logo2.PNG
        Assets/Settings.PNG
        Assets/SavePreset.PNG
)

target_sources(NOCTURNEFX PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
)

target_compile_definitions(NOCTURNEFX PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(NOCTURNEFX PRIVATE
    NOCTURNEFXArtwork
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
