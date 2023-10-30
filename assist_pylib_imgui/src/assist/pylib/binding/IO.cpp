#include <assist/pylib/AssistPython.h>
#include <assist/visual/imgui.h>

namespace assist::python::imgui::binding {

int bind_io = AssistPython::RegisterCommand()
.add<ImGuiIO>("display_size", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    ImGuiIO * io = AssistPython::reinterpret_self<ImGuiIO>(self);
    if (io == NULL) return AssistPython::returnError("Error the root context is not initialized");

    int width = io->DisplaySize.x;
    int height = io->DisplaySize.y;

    return Py_BuildValue("II",width,height);
})
.add<ImGuiIO>("set_display_size", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<int,int>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    ImGuiIO * io = AssistPython::reinterpret_self<ImGuiIO>(self);
    if (io == NULL) return AssistPython::returnError("Error io is not initialized");

    int * width = pargs->template get<0>();
    int * height = pargs->template get<1>();

    io->DisplaySize.x = *width;
    io->DisplaySize.y = *height;

    return AssistPython::returnNone();
})
.add<ImGuiIO>("display_fb_scale", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    ImGuiIO * io = AssistPython::reinterpret_self<ImGuiIO>(self);
    if (io == NULL) return AssistPython::returnError("Error the root context is not initialized");

    int width = io->DisplayFramebufferScale.x;
    int height = io->DisplayFramebufferScale.y;

    return Py_BuildValue("II",width,height);
})
.add<ImGuiIO>("set_font_global_scale", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<float>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    ImGuiIO * io = AssistPython::reinterpret_self<ImGuiIO>(self);
    if (io == NULL) return AssistPython::returnError("Error io is not initialized");

    float * scale = pargs->template get<0>();

    io->FontGlobalScale = *scale;

    return AssistPython::returnNone();
})
.add<ImGuiIO>("set_mouse_pos", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<int,int>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    ImGuiIO * io = AssistPython::reinterpret_self<ImGuiIO>(self);
    if (io == NULL) return AssistPython::returnError("Error io is not initialized");

    int * x = pargs->template get<0>();
    int * y = pargs->template get<1>();

    io->MousePos = ImVec2(*x,*y);

    return AssistPython::returnNone();
})
.add<ImGuiIO>("left_pressed", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<bool>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    ImGuiIO * io = AssistPython::reinterpret_self<ImGuiIO>(self);
    if (io == NULL) return AssistPython::returnError("Error io is not initialized");

    bool * pressed = pargs->template get<0>();

    io->MouseDown[0] = *pressed;

    return AssistPython::returnNone();
})
;

}
