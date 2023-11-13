#pragma once

#include <assist/pylib/AssistPython.h>

namespace assist::python {

class PyModule_blender {
public:

    static PyObject * blender_modal(PyObject */*self*/, PyObject */*args*/);

    static PyObject * init_blender(PyObject */*self*/, PyObject */*args*/);

    static PyObject * stop(PyObject */*self*/, PyObject * /*args*/);

    static PyObject * redraw_handler(PyObject */*self*/, PyObject * /*args*/);

    static PyObject * redraw_blender(PyObject */*self*/, PyObject * /*args*/);

//    static PyObject * modal_key_invoke(PyObject */*self*/, PyObject * /*args*/);

    static PyObject * draw_menu(PyObject */*self*/, PyObject * /*args*/);

    static PyObject * execute_menu(PyObject */*self*/, PyObject * /*args*/);

    static PyModuleDef * getModuleDef() {
        static PyMethodDef module_commands[] = {
            {"blender_modal",  blender_modal, METH_VARARGS, "Get number of keyws in imgui."},
            {"init_blender",  init_blender, METH_VARARGS, "Initialize blender module."},
            {"stop",  stop, METH_NOARGS, "Initialize blender module."},
            {"redraw_handler",  redraw_handler, METH_NOARGS, "Initialize blender module."},
            {"redraw_blender",  redraw_blender, METH_NOARGS, "Initialize blender module."},
//            {"redraw_assist",  redraw_assist, METH_NOARGS, "Initialize blender module."},
            {"draw_menu",  draw_menu, METH_VARARGS, "Initialize blender module."},
            {"execute_menu",  execute_menu, METH_VARARGS, "Initialize blender module."},
//            {"modal_key_invoke",  modal_key_invoke, METH_VARARGS, "Initialize blender module."},
            {NULL, NULL, 0, NULL}        /* Sentinel */
        };

        static struct PyModuleDef libassist_pylib_blender_Module = {
            PyModuleDef_HEAD_INIT,
            "pylib_blender",   /* name of module */
            NULL, /* module documentation, may be NULL */
            -1,       /* size of per-interpreter state of the module,
                         or -1 if the module keeps state in global variables. */
            module_commands,
            NULL,
            NULL,
            NULL,
            NULL
        };

        return &libassist_pylib_blender_Module;
    }

    static PyObject * getModule();

};

}
