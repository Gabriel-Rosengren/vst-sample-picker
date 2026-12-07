#pragma once

#include <cstdint>

namespace vsp {

// A non-owning view of a block of non-interleaved ("planar") audio.
//
// Hosts hand plug-ins audio as an array of channel pointers: channels[0]
// points at numFrames left samples, channels[1] at numFrames right samples.
// That is the layout VST3 uses (AudioBusBuffers::channelBuffers32), so the
// plug-in layer can wrap the host's buffers in this view without copying.
//
// A "frame" is one sample per channel at a single point in time.
struct AudioBlock {
    float* const* channels = nullptr;
    int32_t numChannels = 0;
    int32_t numFrames = 0;
};

// Write zeros into every sample of the block.
//
// Runs on the audio thread, so it must not allocate, lock, or do I/O.
void clear(const AudioBlock& block);

} // namespace vsp
