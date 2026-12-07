// The plug-in's entry point.
//
// A .vst3 is a shared library that exports one function, GetPluginFactory().
// The host calls it, gets back a factory object, and asks the factory which
// classes it can create. The macros below build that factory for us: each
// DEF_CLASS2 registers one class (its ID, kind, name and a create function).

#include "controller.h"
#include "ids.h"
#include "processor.h"

#include "public.sdk/source/main/pluginfactory.h"

#define VSP_PLUGIN_NAME "VST Sample Picker"

using namespace Steinberg;
using namespace Steinberg::Vst;

BEGIN_FACTORY_DEF("Gabriel Rosengren", "", "")

    DEF_CLASS2(INLINE_UID_FROM_FUID(vsp::kProcessorUID),
               PClassInfo::kManyInstances, // a project may load many instances
               kVstAudioEffectClass,       // "this is the audio component"
               VSP_PLUGIN_NAME,
               Vst::kDistributable,        // processor and controller may live in different processes
               VSP_VST3_CATEGORY,
               VSP_VERSION_STR,
               kVstVersionString,          // SDK version this was built with
               vsp::Processor::createInstance)

    DEF_CLASS2(INLINE_UID_FROM_FUID(vsp::kControllerUID),
               PClassInfo::kManyInstances,
               kVstComponentControllerClass, // "this is the controller"
               VSP_PLUGIN_NAME " Controller",
               0, "",                        // unused for controllers
               VSP_VERSION_STR,
               kVstVersionString,
               vsp::Controller::createInstance)

END_FACTORY

// Note: InitModule()/DeinitModule(), which the platform glue calls when the
// library loads, come from the SDK's moduleinit.cpp.
