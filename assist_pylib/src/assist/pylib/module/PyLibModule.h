#pragma once

#include <assist/pylib/Ros2Python.h>

namespace assist::python {


class PyLibModule {
public:

    static PyObject * ros2_root(PyObject */*self*/, PyObject */*args*/);

    static PyObject * ros2_load_plugin(PyObject */*self*/, PyObject */*args*/);

//    static PyObject * ros2_load_gl(PyObject */*self*/, PyObject */*args*/);
//
//    static PyObject * ros2_load_qt(PyObject */*self*/, PyObject */*args*/);

    static PyObject * ros2_list_plugins(PyObject */*self*/, PyObject */*args*/);

    static PyObject * ros2_start(PyObject */*self*/, PyObject */*args*/);

    static PyModuleDef * getModule() {
        static PyMethodDef module_commands[] = {
            {"root",  ros2_root, METH_NOARGS, "Get the root context."},
            {"load_plugin",  ros2_load_plugin, METH_VARARGS, "Load a plugin."},
//            {"load_gl",  ros2_load_gl, METH_VARARGS, "Activate/Desactivate gl loading."},
//            {"load_qt",  ros2_load_qt, METH_VARARGS, "Activate/Desactivate qt loading."},
            {"list_plugins",  ros2_list_plugins, METH_VARARGS, "List plugins."},
            {"start",  ros2_start, METH_VARARGS, "Start scheduler."},
            {NULL, NULL, 0, NULL}        /* Sentinel */
        };

        static struct PyModuleDef libros2_pylibModule = {
            PyModuleDef_HEAD_INIT,
            "libros2_pylib",   /* name of module */
            NULL, /* module documentation, may be NULL */
            -1,       /* size of per-interpreter state of the module,
                         or -1 if the module keeps state in global variables. */
            module_commands,
            NULL,
            NULL,
            NULL,
            NULL
        };

        return &libros2_pylibModule;
    }
};



}
