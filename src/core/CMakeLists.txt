# The core library: all the logic that doesn't need the VST3 SDK.
# Keeping it SDK-free means it can be unit-tested as plain C++.
add_library(vsp_core STATIC
    audio_buffer.cpp
)

# Consumers write #include "core/audio_buffer.h".
target_include_directories(vsp_core PUBLIC ${PROJECT_SOURCE_DIR}/src)
target_compile_features(vsp_core PUBLIC cxx_std_20)

# The plug-in is a shared library, so code linked into it must be position
# independent (relevant on Linux; harmless elsewhere).
set_target_properties(vsp_core PROPERTIES POSITION_INDEPENDENT_CODE ON)

if(MSVC)
    target_compile_options(vsp_core PRIVATE /W4)
else()
    target_compile_options(vsp_core PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
endif()
