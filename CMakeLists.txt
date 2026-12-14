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

# Neural Amp Modeler Core (pinned release). Build only the DSP library sources;
# the upstream tools/tests are intentionally not added to the plugin build.
FetchContent_Declare(
    NAMCore
    GIT_REPOSITORY https://github.com/sdatkinson/NeuralAmpModelerCore.git
    GIT_TAG v0.6.0
    GIT_SHALLOW TRUE
    GIT_SUBMODULES Dependencies/eigen
    GIT_SUBMODULES_RECURSE TRUE
)
FetchContent_GetProperties(NAMCore)
if(NOT namcore_POPULATED)
    FetchContent_Populate(NAMCore)
endif()

file(GLOB_RECURSE NAM_CORE_SOURCES CONFIGURE_DEPENDS
    "${namcore_SOURCE_DIR}/NAM/*.cpp"
)
# Ensure the NAM 0.6.0 SlimmableContainer parser is part of the build.
# Its only purpose is static registration, so it must be linked into every
# consumer rather than hidden in an unreferenced static-archive object.
list(APPEND NAM_CORE_SOURCES "${namcore_SOURCE_DIR}/NAM/container.cpp")
list(REMOVE_DUPLICATES NAM_CORE_SOURCES)
add_library(NAMCoreDSP OBJECT ${NAM_CORE_SOURCES})
target_compile_features(NAMCoreDSP PUBLIC cxx_std_20)
target_compile_definitions(NAMCoreDSP PUBLIC NAM_SAMPLE_FLOAT)
target_include_directories(NAMCoreDSP SYSTEM PUBLIC
    "${namcore_SOURCE_DIR}/NAM"
    "${namcore_SOURCE_DIR}/Dependencies/eigen"
    "${namcore_SOURCE_DIR}/Dependencies/nlohmann"
)
set_target_properties(NAMCoreDSP PROPERTIES POSITION_INDEPENDENT_CODE ON)

include(CTest)

if(BUILD_TESTING)
    add_executable(NAMCaptureSmokeTest Tests/NAMCaptureSmokeTest.cpp)
    target_compile_features(NAMCaptureSmokeTest PRIVATE cxx_std_20)
    target_link_libraries(NAMCaptureSmokeTest PRIVATE NAMCoreDSP)
    add_test(NAME NAMCaptureSmokeTest
        COMMAND NAMCaptureSmokeTest "${CMAKE_CURRENT_SOURCE_DIR}/Assets/HT100 - OD1 - GAIN 1.nam")
endif()

if(APPLE)
    set(NOCTURNE_PLUGIN_FORMATS VST3 AU Standalone)
else()
    set(NOCTURNE_PLUGIN_FORMATS VST3 Standalone)
endif()

juce_add_plugin(NOCTURNEFX
    COMPANY_NAME "NOCTURNE FX"
    BUNDLE_ID "com.offthecuffreviews.nocturnefx"
    PLUGIN_MANUFACTURER_CODE OTCF
    PLUGIN_CODE NTFX
    PRODUCT_NAME "NOCTURNE FX"
    FORMATS ${NOCTURNE_PLUGIN_FORMATS}
    # The VST3 manifest helper is a host executable. CircleCI builds the plugin
    # for Intel x86_64 on Apple Silicon, so disable JUCE's cross-architecture
    # helper invocation; moduleinfo.json is optional for VST3 hosts.
    VST3_AUTO_MANIFEST FALSE
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/Assets/AppIcon.PNG"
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
        Assets/NamLoader.PNG
        Assets/IRs/NOCTURNE_Vintage_4x12.wav
        Assets/IRs/NOCTURNE_Modern_4x12.wav
        Assets/IRs/NOCTURNE_Doom_4x12.wav
        Assets/IRs/NOCTURNE_OpenBack_2x12.wav
        Assets/IRs/NOCTURNE_FuzzWall.wav
)

target_sources(NOCTURNEFX PRIVATE
    Source/NamModelHost.cpp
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
    NAMCoreDSP
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
