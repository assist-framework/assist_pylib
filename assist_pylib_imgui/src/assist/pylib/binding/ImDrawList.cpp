#include <assist/pylib/AssistPython.h>
#include <assist/visual/imgui.h>

namespace assist::python::imgui::binding {

int data_drawlist = AssistPython::RegisterCommand()
.add<ImDrawList>("idx_buffer_size", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    ImDrawList * data = AssistPython::reinterpret_self<ImDrawList>(self);
    if (data == NULL) return AssistPython::returnError("Error the root context is not initialized");

    return AssistPython::makePy(data->IdxBuffer.size());
})
.add<ImDrawList>("idx_buffer", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    ImDrawList * data = AssistPython::reinterpret_self<ImDrawList>(self);
    if (data == NULL) return AssistPython::returnError("Error the root context is not initialized");

    unsigned SIZEOF = sizeof(ImDrawIdx);

    _import_array();
    const int ND{ 1 };
    npy_intp npysize = data->IdxBuffer.size();//*data->CmdLists vec->size();
    NPY_TYPES type = NPY_INT;
    PyObject * obj = PyArray_SimpleNew(ND,&npysize,type);
    void * pyData = PyArray_DATA((PyArrayObject*) obj);

    memcpy(pyData,&data->IdxBuffer[0],data->IdxBuffer.size());

    return obj;
})
.add<ImDrawList>("idx_buffer_data", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    ImDrawList * data = AssistPython::reinterpret_self<ImDrawList>(self);
    if (data == NULL) return AssistPython::returnError("Error the root context is not initialized");

    unsigned SIZEOF = sizeof(ImDrawIdx);

    _import_array();
    const int ND{ 1 };
    npy_intp npysize = data->IdxBuffer.size() * SIZEOF;
    NPY_TYPES type = (NPY_TYPES)26;
    PyObject * obj = PyArray_SimpleNew(ND,&npysize,type);
    void * pyData = PyArray_DATA((PyArrayObject*) obj);

    memcpy(pyData,&data->IdxBuffer[0],data->IdxBuffer.size()*SIZEOF);

    return obj;
})
.add<ImDrawList>("vtx_buffer", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    ImDrawList * data = AssistPython::reinterpret_self<ImDrawList>(self);
    if (data == NULL) return AssistPython::returnError("Error the root context is not initialized");

    unsigned SIZEOF = sizeof(ImDrawVert);

    _import_array();
    const int ND{ 1 };
    npy_intp npysize = data->VtxBuffer.size();//*data->CmdLists vec->size();
    NPY_TYPES type = NPY_INT;
    PyObject * obj = PyArray_SimpleNew(ND,&npysize,type);
    void * pyData = PyArray_DATA((PyArrayObject*) obj);

    memcpy(pyData,&data->VtxBuffer[0],data->VtxBuffer.size()*SIZEOF);

    return obj;
})
.add<ImDrawList>("vtx_buffer_data", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    ImDrawList * data = AssistPython::reinterpret_self<ImDrawList>(self);
    if (data == NULL) return AssistPython::returnError("Error the root context is not initialized");

    unsigned SIZEOF = sizeof(ImDrawVert);

    _import_array();
    const int ND{ 1 };
    npy_intp npysize = data->VtxBuffer.size()*SIZEOF;
    NPY_TYPES type = (NPY_TYPES)26;
    PyObject * obj = PyArray_SimpleNew(ND,&npysize,type);
    void * pyData = PyArray_DATA((PyArrayObject*) obj);

    memcpy(pyData,&data->VtxBuffer[0],data->VtxBuffer.size()*SIZEOF);

    return obj;
})
.add<ImDrawList>("commands", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    ImDrawList * data = AssistPython::reinterpret_self<ImDrawList>(self);
    if (data == NULL) return AssistPython::returnError("Error the root context is not initialized");

    _import_array();
    const int ND{ 1 };
    npy_intp npysize = data->CmdBuffer.size();
    NPY_TYPES type = NPY_OBJECT;
    PyObject * obj = PyArray_SimpleNew(ND,&npysize,type);
    PyObject ** pyData = (PyObject **) PyArray_DATA((PyArrayObject*) obj);

    for (int i=0;i<data->CmdBuffer.size();i++) {
        pyData[i] = AssistPython::makePyPtr(&data->CmdBuffer[i]);
    }

    return obj;
})
;

}

