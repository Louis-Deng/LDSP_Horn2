cmake_minimum_required(VERSION 3.22)

include(ProjectVersion.cmake)

project(LDSP_Horn2 VERSION ${LDSP_HORN2_VERSION} LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

get_property(is_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(NOT is_multi_config AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build configuration" FORCE)
endif()

set(LDSP_HORN2_FORMATS "VST3" CACHE STRING "Formats to build (AU, VST3, Standalone)")
if(NOT LDSP_HORN2_FORMATS)
    message(FATAL_ERROR "Select at least one format (AU, VST3, or Standalone).")
endif()
foreach(format IN LISTS LDSP_HORN2_FORMATS)
    if(NOT format MATCHES "^(AU|VST3|Standalone)$")
        message(FATAL_ERROR "Unsupported format: ${format}")
    endif()
    if(format STREQUAL "AU" AND NOT CMAKE_SYSTEM_NAME STREQUAL "Darwin")
        message(FATAL_ERROR "Audio Unit builds require macOS. Use the vst3-debug or vst3-release preset on this platform.")
    endif()
endforeach()

if(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    enable_language(OBJC OBJCXX)
endif()

set(JUCE_DIR "" CACHE PATH "Optional path to a local JUCE checkout")

if(JUCE_DIR AND EXISTS "${JUCE_DIR}/CMakeLists.txt")
    add_subdirectory("${JUCE_DIR}" JUCE EXCLUDE_FROM_ALL)
elseif(JUCE_DIR)
    find_package(JUCE CONFIG REQUIRED)
elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/JUCE/CMakeLists.txt")
    add_subdirectory(external/JUCE JUCE EXCLUDE_FROM_ALL)
elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../JUCE/CMakeLists.txt")
    add_subdirectory(../JUCE JUCE EXCLUDE_FROM_ALL)
else()
    find_package(JUCE CONFIG QUIET)

    if(NOT JUCE_FOUND)
        include(FetchContent)

        FetchContent_Declare(JUCE
            GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
            GIT_TAG 8.0.13
            GIT_SHALLOW TRUE)

        FetchContent_MakeAvailable(JUCE)
    endif()
endif()

juce_add_plugin(LDSP_Horn2
    VERSION ${PROJECT_VERSION}
    COMPANY_NAME "LDSP"
    BUNDLE_ID "com.ldsp.LDSP_Horn2"
    PLUGIN_NAME "TootYourOwnHorn"
    PLUGIN_MANUFACTURER_CODE LDSP
    PLUGIN_CODE Hrn2
    AU_MAIN_TYPE kAudioUnitType_Generator
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    VST_NUM_MIDI_INS 1
    VST3_CATEGORIES Instrument
    FORMATS ${LDSP_HORN2_FORMATS}
    PRODUCT_NAME "LDSP_Horn2")

set(LDSP_HORN2_OUTPUT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Output/$<CONFIG>")

set_target_properties(LDSP_Horn2 PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${LDSP_HORN2_OUTPUT_DIR}"
    LIBRARY_OUTPUT_DIRECTORY "${LDSP_HORN2_OUTPUT_DIR}"
    RUNTIME_OUTPUT_DIRECTORY "${LDSP_HORN2_OUTPUT_DIR}")

juce_generate_juce_header(LDSP_Horn2)

if(TARGET LDSP_Horn2_AU)
    install(DIRECTORY "$<TARGET_BUNDLE_DIR:LDSP_Horn2_AU>" DESTINATION .
        USE_SOURCE_PERMISSIONS COMPONENT AudioUnit)
endif()

target_sources(LDSP_Horn2
    PRIVATE
        Source/PluginEditor.cpp
        Source/PluginProcessor.cpp)

target_compile_definitions(LDSP_Horn2
    PUBLIC
        JUCE_STRICT_REFCOUNTEDPOINTER=1
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_WEB_BROWSER=0)

target_link_libraries(LDSP_Horn2
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
        juce::juce_opengl
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)

include(CTest)
if(BUILD_TESTING AND TARGET LDSP_Horn2_VST3)
    find_program(PLUGINVAL_EXECUTABLE NAMES pluginval
        HINTS "/Applications/pluginval.app/Contents/MacOS")
    if(PLUGINVAL_EXECUTABLE)
        get_target_property(vst3_bundle LDSP_Horn2_VST3 JUCE_PLUGIN_ARTEFACT_FILE)
        add_test(NAME vst3-pluginval COMMAND "${PLUGINVAL_EXECUTABLE}"
            --strictness-level 5 --skip-gui-tests
            --sample-rates 44100,48000 --block-sizes 128,512
            --timeout-ms 120000 --validate "${vst3_bundle}")
    endif()
endif()
