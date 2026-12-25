# Unit tests for the core. They link only vsp_core, never the SDK.
include(FetchContent)
FetchContent_Declare(Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.8.1
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(Catch2)

# The VST3 SDK defines _UNICODE for everything on Windows, which makes Catch2
# provide wmain(). The linker looks for main(), so ask Catch2 for that instead.
target_compile_definitions(Catch2WithMain PRIVATE DO_NOT_USE_WMAIN)

add_executable(vsp_core_tests
    audio_buffer_tests.cpp
)
target_link_libraries(vsp_core_tests PRIVATE vsp_core Catch2::Catch2WithMain)

# Registers each TEST_CASE with CTest, so `ctest` runs them individually.
list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(vsp_core_tests)
