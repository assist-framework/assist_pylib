#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include <assist/pylib/BlenderModule.h>
#include <assist/pylib/BlenderBackend.h>

namespace assist::python {

PyObject * PyModule_blender::blender_modal(PyObject */*self*/, PyObject * args) {
    if (blender::BlenderBackend::getBlenderBackend()->blender_modal(args)) return Py_True;
    else return Py_False;
}

PyObject * PyModule_blender::init_blender(PyObject */*self*/, PyObject * args) {
    PyObject * bpy = NULL;
    PyArg_ParseTuple(args,"O",&bpy);

    if (bpy == NULL) return AssistPython::returnError("Module bpy is not initialized");

    blender::BlenderBackend::init_blender(bpy);

    return AssistPython::returnNone();
}

}
