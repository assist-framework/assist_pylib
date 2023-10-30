#pragma once

#include <assist/pylib/AssistPython.h>

namespace assist::python {

class PyModule_imgui {
public:

    static PyObject * get_io(PyObject */*self*/, PyObject */*args*/);

    static PyObject * get_draw_data(PyObject */*self*/, PyObject */*args*/);

    static PyObject * INDEX_SIZE(PyObject */*self*/, PyObject * /*args*/);

    static PyObject * VERTEX_SIZE(PyObject */*self*/, PyObject */*args*/);

    static PyModuleDef * getModule() {
        static PyMethodDef module_commands[] = {
            {"get_io",  get_io, METH_NOARGS, "Open a gui"},
            {"get_draw_data",  get_draw_data, METH_NOARGS, "Open a gui"},
            {"INDEX_SIZE",  INDEX_SIZE, METH_NOARGS, "Open a gui"},
            {"VERTEX_SIZE",  VERTEX_SIZE, METH_NOARGS, "Open a gui"},
            {NULL, NULL, 0, NULL}        /* Sentinel */
        };

        static struct PyModuleDef libassist_pylib_imgui_Module = {
            PyModuleDef_HEAD_INIT,
            "pylib_imgui",   /* name of module */
            NULL, /* module documentation, may be NULL */
            -1,       /* size of per-interpreter state of the module,
                         or -1 if the module keeps state in global variables. */
            module_commands,
            NULL,
            NULL,
            NULL,
            NULL
        };

        return &libassist_pylib_imgui_Module;
    }

};

}
