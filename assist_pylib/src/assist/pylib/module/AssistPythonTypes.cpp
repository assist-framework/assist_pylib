#include <assist/pylib/module/AssistPythonTypes.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/factory/TypeConvFactory.h>
#include <assist/core/type/VectorGraph.h>

namespace assist::pylib {

static int typ_conv_int = RegisterPyTypeConversion("RegisterPyTypeConversion")
.add<int>()
.add<float>()
.add<double>()
.add<unsigned>()
.add<bool>()
.add<std::vector<int> >()
.add<std::vector<float> >()
.add<std::vector<double> >()
.add<std::vector<unsigned> >()
//.add<std::vector<bool> >() //-> not possible with the current implementation because std::vector<bool> is specialized and the method data() is deleted (the space is optimized to use only one bit per bool, which is not transcriptable to the usual way)
.add<std::string>()
.add<Vec3d>()
.add<Rigid3d>()
.add<std::vector<Vec3d>>()
.add<std::vector<Vec2i>>()
.add<std::vector<Vec2u>>()
.add<std::vector<Rigid3d>>();

static void initOtherData(void);
static const bool initOtherDataOnLoad = []() {
    initOtherData();
    return true;
}();
void initOtherData() {
    core::TypeConvFactory::RegisterConversion conv("OtherPythonConv");

    conv.add<PyObject*, core::VectorGraph>([](PyObject* const * in, core::VectorGraph * out) {
        PyObject* obj = *in;

        if (PyFloat_Check(obj)) {
            auto val = PyFloat_AsDouble(obj);
            out->insert("", val);
        }
        else if (PyLong_Check(obj)) {
            auto val = PyLong_AsLongLong(obj);
            out->insert("", val);
        }
        else if (PyBool_Check(obj)) {
            auto val = (obj == Py_True) ? 1.0 : 0.0;
            out->insert("", val);
        }
        else if (PyByteArray_Check(obj)) {
            throw std::runtime_error("ByteArray cannot be converted to double");
        }
        else if (PyUnicode_Check(obj)) {
            throw std::runtime_error("String cannot be converted to double");
        }
        else if (PyNumber_Check(obj)) {
            PyObject* f = PyNumber_Float(obj);
            if (!f) {
                throw std::runtime_error("PyNumber_Float conversion failed");
            }
            auto val = PyFloat_AsDouble(f);
            out->insert("", val);
            Py_DECREF(f);
        }
        else {
            throw std::runtime_error("Unsupported Python type for numeric conversion to double");
        }


    });

}

}
