#include <assist/pylib/AssistPython.h>
#include <assist/visual/imgui.h>

namespace assist::python::imgui::binding {

int data_drawcmd = AssistPython::RegisterCommand()
.add<ImDrawCmd>("clip_rect", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    ImDrawCmd * data = AssistPython::reinterpret_self<ImDrawCmd>(self);
    if (data == NULL) return AssistPython::returnError("Error the root context is not initialized");
    return Py_BuildValue("ffff",data->ClipRect.x,data->ClipRect.y,data->ClipRect.z,data->ClipRect.w);
})
.add<ImDrawCmd>("elem_count", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    ImDrawCmd * data = AssistPython::reinterpret_self<ImDrawCmd>(self);
    if (data == NULL) return AssistPython::returnError("Error the root context is not initialized");
    return AssistPython::makePy(data->ElemCount);
})
.add<ImDrawCmd>("texture_id", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    ImDrawCmd * data = AssistPython::reinterpret_self<ImDrawCmd>(self);
    if (data == NULL) return AssistPython::returnError("Error the root context is not initialized");
    return AssistPython::makePy<unsigned>(*((unsigned*) &data->TextureId));
})
;

}

