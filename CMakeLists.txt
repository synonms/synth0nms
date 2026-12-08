cmake_minimum_required(VERSION 4.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(TARGET "synth0nms")
set(CURRENT_VERSION "0.0.1")
set(PRODUCT_NAME "synth0nms")
set(COMPANY_NAME "Candidate Studio")
set(BUNDLE_ID "studio.candidate.synth0nms")
set(FORMATS Standalone AU VST3)

project(${TARGET} VERSION ${CURRENT_VERSION})

# Add JUCE as a subdirectory
add_subdirectory(modules/JUCE)

# Add the JUCE plugin - this creates preprocessor macros e.g. JucePlugin_Name
juce_add_plugin(${TARGET}
    COMPANY_NAME ${COMPANY_NAME}
    PRODUCT_NAME ${PRODUCT_NAME}
    VERSION ${CURRENT_VERSION}
    BUNDLE_ID ${BUNDLE_ID}
    FORMATS ${FORMATS}
    IS_SYNTH TRUE                          # Tells hosts this is an instrument, not an effect
    NEEDS_MIDI_INPUT TRUE                  # Enables MIDI input for the synth
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
)

target_compile_definitions(${TARGET} PUBLIC JUCE_VST3_CAN_REPLACE_VST2=0)

# Add all source files
file(GLOB_RECURSE SOURCE_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/source/*.h"
)

target_sources(${TARGET} PRIVATE ${SOURCE_FILES})

# Link standard JUCE modules 
target_link_libraries(${TARGET} PRIVATE
    juce::juce_audio_basics
    juce::juce_audio_devices
    juce::juce_audio_formats
    juce::juce_audio_plugin_client
    juce::juce_audio_processors
    juce::juce_audio_utils
    juce::juce_core
    juce::juce_data_structures
    juce::juce_dsp
    juce::juce_events
    juce::juce_graphics
    juce::juce_gui_basics
    juce::juce_gui_extra

    # Recommended: Link static runtime for easier distribution
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)

## Add assets
juce_add_binary_data(Assets SOURCES
    assets/images/candidate-rosette.charcoal.png
    assets/images/candidate-text.charcoal.png
)
target_link_libraries(${TARGET} PRIVATE Assets)

# Include JUCE modules for CLion IDE indexing
target_include_directories(${TARGET} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/modules/JUCE/modules
)

set(SYNTH0NMS_DEPLOY_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/deploy" CACHE PATH
    "Root directory for release deployment artefacts")

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    set(SYNTH0NMS_DEPLOY_OS "windows")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    set(SYNTH0NMS_DEPLOY_OS "macos")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(SYNTH0NMS_DEPLOY_OS "linux")
else()
    string(TOLOWER "${CMAKE_SYSTEM_NAME}" SYNTH0NMS_DEPLOY_OS)
endif()

foreach(FORMAT IN LISTS FORMATS)
    set(FORMAT_TARGET "${TARGET}_${FORMAT}")

    if(TARGET "${FORMAT_TARGET}")
        string(TOLOWER "${FORMAT}" DEPLOY_FORMAT)
        get_target_property(ARTEFACT "${FORMAT_TARGET}" JUCE_PLUGIN_ARTEFACT_FILE)

        if(NOT ARTEFACT)
            message(FATAL_ERROR "JUCE did not set an artefact path for ${FORMAT_TARGET}")
        endif()

        add_custom_command(TARGET "${FORMAT_TARGET}" POST_BUILD
            COMMAND "${CMAKE_COMMAND}"
                "-DSOURCE=${ARTEFACT}"
                "-DDESTINATION=${SYNTH0NMS_DEPLOY_ROOT}/${CURRENT_VERSION}/${SYNTH0NMS_DEPLOY_OS}/${DEPLOY_FORMAT}"
                "-DBUILD_CONFIG=$<CONFIG>"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/DeployArtifact.cmake"
            COMMENT "Deploying ${FORMAT} artefact for ${SYNTH0NMS_DEPLOY_OS} (${CURRENT_VERSION})"
            VERBATIM)
    endif()
endforeach()

option(SYNTH0NMS_BUILD_TESTS "Build regression tests" OFF)
if(SYNTH0NMS_BUILD_TESTS)
    enable_testing()
    add_executable(TptFilterTests tests/TptFilterTests.cpp source/processing/modifiers/TptFilter.cpp)
    target_include_directories(TptFilterTests PRIVATE source)
    target_link_libraries(TptFilterTests PRIVATE juce::juce_dsp juce::juce_recommended_config_flags)
    add_test(NAME TptFilterTests COMMAND TptFilterTests)

    add_executable(ParameterSmoothingTests
        tests/ParameterSmoothingTests.cpp
        source/processing/generators/OscillatorChannel.cpp
        source/processing/generators/PolyBlepOscillator.cpp
        source/processing/generators/ModEnvelope.cpp
        source/processing/modifiers/GainStage.cpp
        source/processing/modifiers/TptFilter.cpp)
    target_include_directories(ParameterSmoothingTests PRIVATE source)
    target_link_libraries(ParameterSmoothingTests PRIVATE juce::juce_dsp juce::juce_recommended_config_flags)
    add_test(NAME ParameterSmoothingTests COMMAND ParameterSmoothingTests)

    add_executable(GainStagingTests tests/GainStagingTests.cpp)
    target_include_directories(GainStagingTests PRIVATE source)
    target_link_libraries(GainStagingTests PRIVATE ${TARGET} juce::juce_audio_utils juce::juce_dsp juce::juce_recommended_config_flags)
    add_test(NAME GainStagingTests COMMAND GainStagingTests)

    add_executable(LfoModulationTests tests/LfoModulationTests.cpp)
    target_include_directories(LfoModulationTests PRIVATE source)
    target_link_libraries(LfoModulationTests PRIVATE ${TARGET} juce::juce_audio_utils juce::juce_dsp juce::juce_recommended_config_flags)
    add_test(NAME LfoModulationTests COMMAND LfoModulationTests)

    add_executable(LayoutTests tests/LayoutTests.cpp source/ui/Synth0nmsLookAndFeel.cpp)
    target_include_directories(LayoutTests PRIVATE source)
    target_compile_definitions(LayoutTests PRIVATE JUCE_DISABLE_ASSERTIONS=1)
    target_link_libraries(LayoutTests PRIVATE juce::juce_gui_basics juce::juce_recommended_config_flags)
    add_test(NAME LayoutTests COMMAND LayoutTests)

    add_executable(ReverbTests tests/ReverbTests.cpp)
    target_include_directories(ReverbTests PRIVATE source)
    target_link_libraries(ReverbTests PRIVATE ${TARGET} juce::juce_audio_utils juce::juce_dsp juce::juce_recommended_config_flags)
    add_test(NAME ReverbTests COMMAND ReverbTests)

    add_executable(DelayTests tests/DelayTests.cpp)
    target_include_directories(DelayTests PRIVATE source)
    target_link_libraries(DelayTests PRIVATE ${TARGET} juce::juce_audio_utils juce::juce_dsp juce::juce_recommended_config_flags)
    add_test(NAME DelayTests COMMAND DelayTests)

    add_executable(DistortionTests tests/DistortionTests.cpp)
    target_include_directories(DistortionTests PRIVATE source)
    target_link_libraries(DistortionTests PRIVATE ${TARGET} juce::juce_audio_utils juce::juce_dsp juce::juce_recommended_config_flags)
    add_test(NAME DistortionTests COMMAND DistortionTests)
endif()