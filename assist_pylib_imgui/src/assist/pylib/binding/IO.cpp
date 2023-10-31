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
.add<ImGuiIO>("mouse_state", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<bool,bool,bool>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    ImGuiIO * io = AssistPython::reinterpret_self<ImGuiIO>(self);
    if (io == NULL) return AssistPython::returnError("Error io is not initialized");

    bool * pressed_left = pargs->template get<0>();
    bool * pressed_right = pargs->template get<1>();
    bool * pressed_middle = pargs->template get<2>();

    io->MouseDown[0] = *pressed_left;
    io->MouseDown[1] = *pressed_right;
    io->MouseDown[2] = *pressed_middle;

    return AssistPython::returnNone();
})
.add<ImGuiIO>("mouse_wheel", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<int>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    ImGuiIO * io = AssistPython::reinterpret_self<ImGuiIO>(self);
    if (io == NULL) return AssistPython::returnError("Error io is not initialized");

    int * wheel = pargs->template get<0>();

    io->MouseWheel = *wheel;

    return AssistPython::returnNone();
})
.add<ImGuiIO>("set_keys", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
//    _import_array();

//    PyObject * obj;
//    if (!PyArg_ParseTuple(args, "O", &obj)) return AssistPython::returnError("Cannot parse array");

////    std::cout << AssistPython::type(obj) << std::endl;
//    PyArrayObject * array = (PyArrayObject*) obj;

//    NPY_TYPES type = (NPY_TYPES) PyArray_TYPE(array);
//    if (type != NPY_INT)
//        return AssistPython::returnError("Wrong type of keys");

//    unsigned totalSize = PyArray_SIZE(array);
//    if (totalSize != ImGuiKey_COUNT)
//        return AssistPython::returnError("Wrong size of keys");

//    int * data = (int*) PyArray_DATA(array);

//    ImGuiIO * io = AssistPython::reinterpret_self<ImGuiIO>(self);
//    if (io == NULL) return AssistPython::returnError("Error io is not initialized");

//    io->WantCaptureKeyboard = true;
//    io->WantTextInput = true;

//    for (unsigned i=0;i<ImGuiKey_COUNT;i++) {
//        if (data[i]) io->AddKeyEvent((ImGuiKey) i,data[i]);
//    }

    return AssistPython::returnNone();
})
;

}
