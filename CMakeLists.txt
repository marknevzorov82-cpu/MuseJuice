cmake_minimum_required(VERSION 3.22)
project(MuseJuice VERSION 0.1.0)

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/JUCE/CMakeLists.txt")
    message(FATAL_ERROR "JUCE checkout missing. The GitHub Actions workflow downloads JUCE automatically.")
endif()
add_subdirectory(JUCE)

juce_add_plugin(MuseJuice
    COMPANY_NAME "MuseJuice"
    BUNDLE_ID "com.musejuice.midigenerator"
    PLUGIN_MANUFACTURER_CODE MsJu
    PLUGIN_CODE MsJc
    FORMATS VST3
    PRODUCT_NAME "MuseJuice"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT TRUE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

juce_generate_juce_header(MuseJuice)
target_sources(MuseJuice PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)
target_compile_features(MuseJuice PRIVATE cxx_std_17)
target_compile_definitions(MuseJuice PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)
target_link_libraries(MuseJuice PRIVATE
    juce::juce_audio_utils
    juce::juce_audio_processors
    juce::juce_gui_extra
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
