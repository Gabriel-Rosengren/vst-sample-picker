cmake_minimum_required(VERSION 3.25)

# --- SDK options -------------------------------------------------------------
# These must be set before the SDK is added, because the SDK's own
# CMakeLists.txt declares them with option() and would otherwise default to ON.
#
# - No SDK example plug-ins: we only want the libraries and tools.
# - Hosting examples OFF skips editorhost/audiohost (they pull in GUI deps).
#   The validator is built regardless, because it lives outside that option.
# - No VSTGUI until milestone 5 (the editor). The host's generic editor is used.
set(SMTG_ENABLE_VST3_PLUGIN_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SMTG_ENABLE_VST3_HOSTING_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SMTG_ENABLE_VSTGUI_SUPPORT OFF CACHE BOOL "" FORCE)
# Don't symlink the built plug-in into ~/.vst3 (or Program Files on Windows).
set(SMTG_CREATE_PLUGIN_LINK OFF CACHE BOOL "" FORCE)

project(VSTSamplePicker
    VERSION 0.1.0
    DESCRIPTION "FL-style step sequencer that picks random drum samples"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(VSP_BUILD_TESTS "Build the core unit tests" ON)

# --- Core: pure C++, no SDK ---------------------------------------------------
add_subdirectory(src/core)

# --- VST3 SDK + plug-in -------------------------------------------------------
set(vst3sdk_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/vst3sdk")
if(NOT EXISTS "${vst3sdk_SOURCE_DIR}/CMakeLists.txt")
    message(FATAL_ERROR
        "VST3 SDK not found. Run: git submodule update --init --recursive")
endif()
add_subdirectory(${vst3sdk_SOURCE_DIR} ${PROJECT_BINARY_DIR}/vst3sdk)
smtg_enable_vst3_sdk()

add_subdirectory(src/plugin)

# --- Tests --------------------------------------------------------------------
if(VSP_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
