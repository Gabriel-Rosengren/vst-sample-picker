#pragma once

#include "public.sdk/source/vst/vstaudioeffect.h"

namespace vsp {

// The audio half of the plug-in. AudioEffect is an SDK helper base class that
// implements the boilerplate of IComponent and IAudioProcessor (bus lists,
// reference counting, ...). We only override what we need.
class Processor : public Steinberg::Vst::AudioEffect {
public:
    Processor();

    // Factory function: the plug-in entry (entry.cpp) hands this to the host.
    static Steinberg::FUnknown* createInstance(void* /*context*/)
    {
        return static_cast<Steinberg::Vst::IAudioProcessor*>(new Processor);
    }

    // Called once after creation: declare our inputs and outputs here.
    Steinberg::tresult PLUGIN_API initialize(Steinberg::FUnknown* context) override;

    // The host proposes speaker layouts. We only accept stereo out.
    Steinberg::tresult PLUGIN_API setBusArrangements(
        Steinberg::Vst::SpeakerArrangement* inputs, Steinberg::int32 numIns,
        Steinberg::Vst::SpeakerArrangement* outputs, Steinberg::int32 numOuts) override;

    // We only implement 32-bit float processing for now.
    Steinberg::tresult PLUGIN_API canProcessSampleSize(Steinberg::int32 symbolicSampleSize) override;

    // The audio callback. Runs on the real-time audio thread.
    Steinberg::tresult PLUGIN_API process(Steinberg::Vst::ProcessData& data) override;

    // Save/restore the plug-in's state into the host's project file.
    Steinberg::tresult PLUGIN_API setState(Steinberg::IBStream* state) override;
    Steinberg::tresult PLUGIN_API getState(Steinberg::IBStream* state) override;
};

} // namespace vsp
