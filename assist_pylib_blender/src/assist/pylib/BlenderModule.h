#pragma once

#include <assist/pylib/AssistPython.h>

namespace assist::python {

class PyModule_blender {
public:

    static PyObject * create_window(PyObject */*self*/, PyObject */*args*/);

    static PyObject * update_imgui(PyObject */*self*/, PyObject */*args*/);

    static PyObject * get_draw_data(PyObject */*self*/, PyObject */*args*/);


    static PyModuleDef * getModule() {
        static PyMethodDef module_commands[] = {
            {"create_window",  create_window, METH_NOARGS, "Get the root context."},
            {"update_imgui",  update_imgui, METH_NOARGS, "Get the root context."},
            {"get_draw_data",  get_draw_data, METH_NOARGS, "Get the root context."},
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

};

}
