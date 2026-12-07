#include "core/audio_buffer.h"

#include <algorithm>

namespace vsp {

void clear(const AudioBlock& block)
{
    if (block.channels == nullptr || block.numFrames <= 0)
        return;

    for (int32_t ch = 0; ch < block.numChannels; ++ch) {
        float* samples = block.channels[ch];
        if (samples != nullptr)
            std::fill(samples, samples + block.numFrames, 0.0f);
    }
}

} // namespace vsp
