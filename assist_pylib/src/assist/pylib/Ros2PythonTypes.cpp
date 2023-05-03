#include <assist/pylib/Ros2PythonTypes.h>

namespace assist::python {

class RegisterPyTypeConversion {
public:

    RegisterPyTypeConversion(const std::string& /*description*/) {}

    template<class RealObject>
    RegisterPyTypeConversion& add() {
        Ros2PythonTypeFactory::add_factory<RealObject>();
        return *this;
    }

    operator int() { return 0; }

};

static int typ_conv_int = RegisterPyTypeConversion("RegisterPyTypeConversion")
.add<int>()
.add<float>()
.add<double>()
.add<unsigned>()
.add<bool>()
.add<std::string>();

static NPY_TYPES default_getNpyType() { return NPY_OBJECT; }
static char default_getNpyChar() { return 'O'; }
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

const Ros2PythonTypeFactory & Ros2PythonTypeFactory::get(const std::type_info& info) {
    auto it = getMap().find(info.hash_code());
    if (it==getMap().cend()) return getDefault();
    else return it->second;
}

}
