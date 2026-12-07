#pragma once

#include "pluginterfaces/base/funknown.h"
#include "pluginterfaces/vst/vsttypes.h"

namespace vsp {

// A VST3 plug-in is two separate classes that the host creates on its own:
//
//  - the processor (the "component"): runs on the audio thread, makes sound.
//  - the controller: owns parameters and the editor, runs on the UI thread.
//
// The host finds each class by a 128-bit ID (a FUID). These IDs are how a DAW
// recognises "the same plug-in" when it reopens a project, so once a build has
// been used in a saved project they must NEVER change.
static const Steinberg::FUID kProcessorUID(0x37185759, 0x137545A0, 0xB7E44754, 0x461A275E);
static const Steinberg::FUID kControllerUID(0xEC751E89, 0x629E48F6, 0xA92984FF, 0x89EF17FC);

// Subcategory string shown by hosts when they sort plug-ins.
#define VSP_VST3_CATEGORY Steinberg::Vst::PlugType::kInstrumentDrum

} // namespace vsp
