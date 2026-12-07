#include "core/audio_buffer.h"

#include <catch2/catch_test_macros.hpp>

#include <array>

TEST_CASE("clear writes zeros to every channel")
{
    std::array<float, 4> left{0.5f, -1.0f, 0.25f, 1.0f};
    std::array<float, 4> right{0.1f, 0.2f, 0.3f, 0.4f};
    float* channels[] = {left.data(), right.data()};

    vsp::clear(vsp::AudioBlock{channels, 2, 4});

    for (float s : left) CHECK(s == 0.0f);
    for (float s : right) CHECK(s == 0.0f);
}

TEST_CASE("clear only touches numFrames samples")
{
    std::array<float, 4> mono{1.0f, 1.0f, 1.0f, 1.0f};
    float* channels[] = {mono.data()};

    vsp::clear(vsp::AudioBlock{channels, 1, 2});

    CHECK(mono[0] == 0.0f);
    CHECK(mono[1] == 0.0f);
    CHECK(mono[2] == 1.0f);
    CHECK(mono[3] == 1.0f);
}

TEST_CASE("clear tolerates empty and null blocks")
{
    vsp::clear(vsp::AudioBlock{});                 // no channels at all
    float* channels[] = {nullptr};
    vsp::clear(vsp::AudioBlock{channels, 1, 64});  // host gave a null channel
    SUCCEED();
}
