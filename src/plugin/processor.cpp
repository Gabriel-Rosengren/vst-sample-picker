#include "processor.h"

#include "ids.h"
#include "core/audio_buffer.h"

#include "base/source/fstreamer.h"
#include "pluginterfaces/base/ibstream.h"

using namespace Steinberg;
using namespace Steinberg::Vst;

namespace vsp {

namespace {
// Every saved state starts with this number. When the state layout changes
// (milestone 3 adds the grid), we bump it, and setState() can still read
// projects saved by older builds.
constexpr uint32 kStateVersion = 1;
} // namespace

Processor::Processor()
{
    // Tell the host which controller class belongs to this processor.
    setControllerClass(kControllerUID);
}

tresult PLUGIN_API Processor::initialize(FUnknown* context)
{
    // Always let the base class initialise first.
    tresult result = AudioEffect::initialize(context);
    if (result != kResultOk)
        return result;

    // One stereo audio output. No audio input: this is an instrument.
    addAudioOutput(STR16("Stereo Out"), SpeakerArr::kStereo);

    // One event (MIDI-like) input. The MVP ignores it, but instrument hosts
    // expect one, and it is where MIDI-triggered channels would arrive later.
    addEventInput(STR16("Event In"), 1);

    return kResultOk;
}

tresult PLUGIN_API Processor::setBusArrangements(SpeakerArrangement* inputs, int32 numIns,
                                                 SpeakerArrangement* outputs, int32 numOuts)
{
    if (numIns == 0 && numOuts == 1 && outputs[0] == SpeakerArr::kStereo)
        return AudioEffect::setBusArrangements(inputs, numIns, outputs, numOuts);
    return kResultFalse;
}

tresult PLUGIN_API Processor::canProcessSampleSize(int32 symbolicSampleSize)
{
    return symbolicSampleSize == kSample32 ? kResultTrue : kResultFalse;
}

tresult PLUGIN_API Processor::process(ProcessData& data)
{
    // Hosts may call process() with zero samples just to deliver parameter
    // changes, and may pass no output buses at all. Both are legal.
    if (data.numSamples <= 0 || data.numOutputs == 0)
        return kResultOk;

    AudioBusBuffers& out = data.outputs[0];

    clear(AudioBlock{out.channelBuffers32, out.numChannels, data.numSamples});

    // silenceFlags has one bit per channel. Setting them tells the host the
    // buffer is pure silence, so it can skip work further down the chain.
    out.silenceFlags = (uint64{1} << out.numChannels) - 1;

    return kResultOk;
}

tresult PLUGIN_API Processor::setState(IBStream* state)
{
    if (state == nullptr)
        return kResultFalse;

    // IBStreamer reads with a fixed byte order, so a project saved on one
    // machine loads on another.
    IBStreamer streamer(state, kLittleEndian);
    uint32 version = 0;
    if (!streamer.readInt32u(version))
        return kResultFalse;
    if (version > kStateVersion)
        return kResultFalse; // saved by a newer build than this one

    return kResultOk;
}

tresult PLUGIN_API Processor::getState(IBStream* state)
{
    if (state == nullptr)
        return kResultFalse;

    IBStreamer streamer(state, kLittleEndian);
    if (!streamer.writeInt32u(kStateVersion))
        return kResultFalse;

    return kResultOk;
}

} // namespace vsp
