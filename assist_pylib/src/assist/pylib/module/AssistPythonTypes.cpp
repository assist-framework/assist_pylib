#include <assist/pylib/module/AssistPythonTypes.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/factory/TypeConvFactory.h>
#include <assist/core/type/VectorGraph.h>


namespace assist::pylib {

//static std::map<std::size_t, AssistPythonTypeConv::SPtr> s_map_py_typconv;

//static NPY_TYPES default_getNpyType() { return NPY_OBJECT; }
//static char default_getNpyChar() { return 'O'; }
//static bool default_getPy(PyObject * /*obj*/,void * /*val*/) { return false; }
//static PyObject * default_makePy(const void * obj) {
//    return AssistPythonModule::createPyObject(PyWrapperInfo(typeid(PyWrapperInfo)),obj); }


//class AssistPythonTypeConvInFactory : public AssistPythonTypeConv {
//public:
//    typedef bool (*GetPyFUNC)(...);
//    typedef PyObject* (*MakePyFUNC)(...);
//    typedef NPY_TYPES (*GetNpyType)();
//    typedef char (*GetNpyChar)();

//    AssistPythonTypeConvInFactory(GetPyFUNC getPyFUNC,MakePyFUNC makePyFUNC,GetNpyType getNpyType,GetNpyChar getNpyChar)
//    : m_GetPyFUNC(getPyFUNC)
//    , m_MakePyFUNC(makePyFUNC)
//    , m_GetNpyType(getNpyType)
//    , m_GetNpyChar(getNpyChar) {}

//    inline PyObject * makePy(void * data) const override { return m_MakePyFUNC(data); }

//    inline bool getPy(PyObject *obj,void * data) const override { return m_GetPyFUNC(obj,data); }

//    inline NPY_TYPES getNpyType() const override { return m_GetNpyType(); }

//    inline char getNpyChar() const override { return m_GetNpyChar(); }

//private:
//    GetPyFUNC m_GetPyFUNC;
//    MakePyFUNC m_MakePyFUNC;
//    GetNpyType m_GetNpyType;
//    GetNpyChar m_GetNpyChar;
//};

//class AssistPythonTypeConvDefault : public AssistPythonTypeConv {
//public:
//    AssistPythonTypeConvDefault(const std::type_info& info)
//    : m_info(info) {}

//    inline PyObject * makePy(void * data) const override {
//        return AssistPythonModule::createPyObject(PyWrapper::SPtr(new PyWrapperInfo(m_info,data)));
//    }

//    inline bool getPy(PyObject */*obj*/,void * /*data*/) const override {
//        std::cerr << "NOT IMPLEMENTER" << std::endl;
//        return false;
//    }

//    inline NPY_TYPES getNpyType() const override { return NPY_OBJECT; }

//    inline char getNpyChar() const override { return 'O'; }

//private:
//    const std::type_info& m_info;
//};

//class DefaultAssistPythonTypeFactory : public AssistPythonTypeFactory {
//public:

//    DefaultAssistPythonTypeFactory(const std::type_info& info) : m_info(info) {}



//private:
//    const std::type_info& m_info;
//};


//void AssistPythonTypeFactory::addIntenral(const std::type_info& info,
//                                        GetPyFUNC getPyFUNC,
//                                        MakePyFUNC makePyFUNC,
//                                        GetNpyType getNpyType,
//                                        GetNpyChar getNpyChar) {

////    s_map_py_typconv[info.hash_code()] = AssistPythonTypeConv::SPtr(new AssistPythonTypeConvInFactory(getPyFUNC,makePyFUNC,getNpyType,getNpyChar));

//}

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

static void initOtherData(void) __attribute__((constructor));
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
