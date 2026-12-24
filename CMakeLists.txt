cmake_minimum_required(VERSION 3.15)
project(AccessitCompressor VERSION 1.0.0)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

add_subdirectory(JUCE)

if(APPLE)
    set(APP_ICON "${CMAKE_CURRENT_SOURCE_DIR}/assets/icon.icns")
else()
    set(APP_ICON "${CMAKE_CURRENT_SOURCE_DIR}/assets/icon.ico")
endif()

juce_add_plugin(AccessitCompressor
    COMPANY_NAME "BandiveReplica"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    MICROPHONE_PERMISSION_ENABLED TRUE
    MICROPHONE_PERMISSION_TEXT "Accessit Compressor nécessite l'accès à l'entrée audio pour traiter le signal."
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE Bdvr
    PLUGIN_CODE Accs
    FORMATS AU VST3 Standalone
    PRODUCT_NAME "Accessit Compressor"
    ICON_BIG "${APP_ICON}"
    ICON_SMALL "${APP_ICON}"
)

juce_generate_juce_header(AccessitCompressor)
target_sources(AccessitCompressor PRIVATE Source/PluginProcessor.cpp Source/PluginEditor.cpp)
target_compile_definitions(AccessitCompressor PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(AccessitCompressor PRIVATE juce::juce_audio_utils juce::juce_dsp PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags juce::juce_recommended_warning_flags)
