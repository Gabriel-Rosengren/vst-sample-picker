# The VST3 plug-in: a thin layer that adapts the core to the VST3 API.
#
# smtg_add_vst3plugin() comes from the SDK's CMake modules. It builds a shared
# library and packages it as a .vst3 bundle (a folder with a fixed layout:
# Contents/x86_64-linux/<name>.so on Linux, Contents/x86_64-win/<name>.vst3
# on Windows). It also runs the SDK's validator on the result after every
# build, so a broken plug-in fails the build.
smtg_add_vst3plugin(VSTSamplePicker
    entry.cpp
    ids.h
    processor.cpp
    processor.h
    controller.cpp
    controller.h
)

target_link_libraries(VSTSamplePicker
    PRIVATE
        sdk        # the SDK's helper classes (AudioEffect, EditController, ...)
        vsp_core   # our own logic
)

target_compile_definitions(VSTSamplePicker
    PRIVATE VSP_VERSION_STR="${PROJECT_VERSION}"
)

# No .def file is needed on Windows: GetPluginFactory() is marked
# SMTG_EXPORT_SYMBOL by the factory macros, which exports it.
