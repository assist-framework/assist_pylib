#include <assist/pylib/Ros2PythonTypes.h>

namespace assist::python {

static int typ_conv_int = Ros2PythonTypeFactory::add_factory<int>();
static int typ_conv_double = Ros2PythonTypeFactory::add_factory<double>();




static NPY_TYPES default_getNpyType() { return NPY_VOID; }
static char default_getNpyChar() { return 0; }
static bool default_getPy(PyObject * /*obj*/,void * /*val*/) { return false; }
static PyObject * default_makePy(const void * /*obj*/) { return NULL; }

std::map<std::size_t, Ros2PythonTypeFactory> & Ros2PythonTypeFactory::getMap() {
    static std::map<std::size_t, Ros2PythonTypeFactory> * s_map = NULL;
    if (s_map == NULL) {
        s_map = new std::map<std::size_t, Ros2PythonTypeFactory>();
    }
    return *s_map;
}

const Ros2PythonTypeFactory & Ros2PythonTypeFactory::getDefault() {
    static Ros2PythonTypeFactory * s_default = NULL;
    if (s_default == NULL) {
        s_default = new Ros2PythonTypeFactory((GetPyFUNC) &default_getPy,
                                              (MakePyFUNC) &default_makePy,
                                              (GetNpyType) &default_getNpyType,
                                              (GetNpyChar) &default_getNpyChar);
    }

    return *s_default;
}

}
