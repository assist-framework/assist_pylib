#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include <assist/pylib/BlenderModule.h>
#include <assist/pylib/BlenderBackend.h>

namespace assist::python {

PyObject * PyModule_blender::blender_modal(PyObject */*self*/, PyObject * args) {
    PyObject * ev = NULL;
    if (! PyArg_ParseTuple(args,"O",&ev)) return AssistPython::returnError("Module bpy is not initialized");
    if (ev == NULL) return AssistPython::returnError("Module bpy is not initialized");

    bool res = blender::BlenderBackend::getBlenderBackend()->blender_modal(args);

    Py_XDECREF(ev);

    return python::AssistPython::makePy<bool>(res);
}

PyObject * PyModule_blender::init_blender(PyObject */*self*/, PyObject * args) {
    PyObject * bpy = NULL;

    if (! PyArg_ParseTuple(args,"O",&bpy)) return AssistPython::returnError("Module bpy is not initialized");
    if (bpy == NULL) return AssistPython::returnError("Module bpy is not initialized");

    blender::BlenderBackend::getBlenderBackend()->init_blender(bpy);

    Py_XDECREF(bpy);

    return AssistPython::returnNone();
}

PyObject * PyModule_blender::stop(PyObject */*self*/, PyObject * /*args*/) {
    blender::BlenderBackend::getBlenderBackend()->stop();

    return AssistPython::returnNone();
}


PyObject * PyModule_blender::redraw_console(PyObject */*self*/, PyObject * /*args*/) {
    float freq_to_redraw = blender::BlenderBackend::getBlenderBackend()->redraw_console();
    return python::AssistPython::makePy<float>(freq_to_redraw);
}

PyObject * PyModule_blender::redraw_blender(PyObject */*self*/, PyObject * /*args*/) {
    float freq_to_redraw = blender::BlenderBackend::getBlenderBackend()->redraw_blender();
    return python::AssistPython::makePy<float>(freq_to_redraw);
}

PyObject * PyModule_blender::redraw_assist(PyObject */*self*/, PyObject * /*args*/) {
    blender::BlenderBackend::getBlenderBackend()->redraw_assist();
    return python::AssistPython::returnNone();
}

PyObject * PyModule_blender::draw_menu(PyObject */*self*/, PyObject * args) {
    PyObject * menu = NULL;
    if (! PyArg_ParseTuple(args,"O",&menu)) return AssistPython::returnError("Menu is not initialized");
    if (menu == NULL) return AssistPython::returnError("Module bpy is not initialized");

    blender::BlenderBackend::getBlenderBackend()->draw_menu(menu);

    Py_XDECREF(menu);

    return python::AssistPython::returnNone();
}

PyObject * PyModule_blender::execute_menu(PyObject */*self*/, PyObject * args) {
    PyObject * func_param = NULL;
    if (! PyArg_ParseTuple(args,"O",&func_param)) return AssistPython::returnError("Menu is not initialized");

    PyObject * backend = AssistPython::makePyPtr(blender::BlenderBackend::getBlenderBackend());
    PyObject * func_to_call = PyObject_GetAttr(backend, func_param);

//    Py_XDECREF(func_param);
//    Py_XDECREF(backend);

    if (func_to_call == NULL) return AssistPython::returnError("Backend has not menu function associated");
    PyObject_CallNoArgs(func_to_call);

//    Py_XDECREF(func_to_call);

    return python::AssistPython::returnNone();
}


}
