cmake_minimum_required(VERSION 3.22)
project(SantoyiDAR VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------------------------------------------------------------------------
# Core model (plain C++, no JUCE): transport state machine, reel physics,
# in-memory multitrack tape. Built as its own library so it can be unit tested.
# ---------------------------------------------------------------------------
add_library(santoyi_core STATIC
    Source/core/TapeTransport.cpp
    Source/core/TapeStore.cpp)
target_include_directories(santoyi_core PUBLIC Source)
if(MSVC)
    target_compile_options(santoyi_core PRIVATE /W4)
else()
    target_compile_options(santoyi_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()
add_executable(santoyi_core_tests tests/CoreTests.cpp)
target_link_libraries(santoyi_core_tests PRIVATE santoyi_core)
add_test(NAME core_tests COMMAND santoyi_core_tests)

option(SANTOYI_BUILD_APP "Build the JUCE desktop app" ON)
if(NOT SANTOYI_BUILD_APP)
    return()
endif()

# ---------------------------------------------------------------------------
# JUCE (fetched at configure time). Point FETCHCONTENT_SOURCE_DIR_JUCE at a
# local checkout to build offline.
# ---------------------------------------------------------------------------
include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        8.0.15
    GIT_SHALLOW    TRUE)
FetchContent_MakeAvailable(JUCE)

juce_add_gui_app(SantoyiDAR
    PRODUCT_NAME "Santoyi DAR"
    COMPANY_NAME "Santoyi"
    VERSION 0.1.0
    # His drawing. The build turns this into the macOS app icon.
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/Resources/AppIcon.png"
    MICROPHONE_PERMISSION_ENABLED TRUE
    MICROPHONE_PERMISSION_TEXT "Santoyi DAR records from the microphone.")

target_sources(SantoyiDAR PRIVATE
    Source/Main.cpp
    Source/engine/TapeMachineEngine.cpp
    Source/ui/MachineView.cpp
    Source/ui/MainComponent.cpp)

if(APPLE)
    target_sources(SantoyiDAR PRIVATE Source/ui/MicPermission.mm)
    target_link_libraries(SantoyiDAR PRIVATE "-framework AVFoundation")
else()
    target_sources(SantoyiDAR PRIVATE Source/ui/MicPermission.cpp)
endif()

target_compile_definitions(SantoyiDAR PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_APPLICATION_NAME_STRING="$<TARGET_PROPERTY:SantoyiDAR,JUCE_PRODUCT_NAME>"
    JUCE_APPLICATION_VERSION_STRING="$<TARGET_PROPERTY:SantoyiDAR,JUCE_VERSION>")

# JACK and ALSA are the Linux sound paths. This Mac uses Core Audio.
# Turning JACK on here fails the build, because JACK is not installed.
if(UNIX AND NOT APPLE)
    target_compile_definitions(SantoyiDAR PRIVATE JUCE_ALSA=1 JUCE_JACK=1)
else()
    target_compile_definitions(SantoyiDAR PRIVATE JUCE_ALSA=0 JUCE_JACK=0)
endif()

target_link_libraries(SantoyiDAR
    PRIVATE
        santoyi_core
        juce::juce_audio_utils
        juce::juce_audio_devices
        juce::juce_gui_basics
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)
