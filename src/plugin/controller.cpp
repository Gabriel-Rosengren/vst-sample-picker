#include "controller.h"

using namespace Steinberg;

namespace vsp {

tresult PLUGIN_API Controller::initialize(FUnknown* context)
{
    tresult result = EditController::initialize(context);
    if (result != kResultOk)
        return result;

    // Parameters get registered here with parameters.addParameter(...).

    return kResultOk;
}

tresult PLUGIN_API Controller::setComponentState(IBStream* state)
{
    // Nothing to mirror yet.
    return state != nullptr ? kResultOk : kResultFalse;
}

} // namespace vsp
