#include <ros2/python/module/sofa_commands.h>

namespace sofa {

namespace sofaterminal {

PyObject* sofa_clear(PyObject */*self*/, PyObject */*args*/) {
    PyRun_SimpleString("gl = globals().copy()\n"
                       "for var in gl:\n"
                       "    if var[0] == '_': continue\n"
//                     "    if 'func' in str(globals()[var]): continue\n"
                       "    if 'module' in str(globals()[var]): continue\n"
                       "    del globals()[var]\n");

    if (PyErr_Occurred()) PyErr_Print();
    PyRun_SimpleString("sys.stdout.flush()");
    PyRun_SimpleString("sys.stderr.flush()");

    return SofaPython::returnNone();
}

}

}
