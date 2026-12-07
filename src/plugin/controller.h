#pragma once

#include "public.sdk/source/vst/vsteditcontroller.h"

namespace vsp {

// The UI half of the plug-in. It owns the parameter list that the host's
// generic editor displays. There are no parameters yet: milestone 3 adds
// the step grid, and milestone 4 adds the reroll triggers.
class Controller : public Steinberg::Vst::EditController {
public:
    static Steinberg::FUnknown* createInstance(void* /*context*/)
    {
        return static_cast<Steinberg::Vst::IEditController*>(new Controller);
    }

    Steinberg::tresult PLUGIN_API initialize(Steinberg::FUnknown* context) override;

    // The host passes the processor's saved state here too, so the
    // controller can sync its parameters to it.
    Steinberg::tresult PLUGIN_API setComponentState(Steinberg::IBStream* state) override;
};

} // namespace vsp
