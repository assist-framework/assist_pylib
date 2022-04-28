#pragma once

#include <ros2/python/Ros2PythonTypes.h>
#include <ros2/python/module/Ros2PythonModule.h>
#include <SofaSimulationGraph/DAGSimulation.h>
#include <sofa/simulation/Node.h>

namespace ros2::pyhton {

class Ros2Python {
public:
    typedef std::function<PyObject * (PyObject * ,PyObject *,PyObject * )> Function;
//    typedef PyObject * Function(PyObject * ,PyObject * );

    struct FunctionBinding {
        std::string help;
        Function command;

        FunctionBinding() {}

        FunctionBinding(std::string h, Function c) : help(h), command(c) {}
    };

    struct MapCommand {
        typedef std::map<std::string,FunctionBinding> Map;
        std::string name;
        Map map; // list of commands with their respective <help msg, functions>
    };

    typedef bool (*CastFunc)(core::objectmodel::Base::SPtr &);
    typedef std::unordered_map<CastFunc,MapCommand> FactoryType; // bind cast function with list of commands


    template<class T>
    inline static NPY_TYPES getNpyType() { return NPY_VOID; }

    template<class T>
    static bool castRegisteredObject(core::objectmodel::Base::SPtr & base) {
        return dynamic_cast<T*>(base.get()) != NULL;
    }

    static sofa::simulation::Node::SPtr & getRootContext() {
        static sofa::simulation::Node::SPtr s_root = NULL;
        return s_root;
    }

    template<class T>
    static T * reinterpret_self(PyObject * self) {
        core::objectmodel::Base::SPtr * base = sofaterminal::SofaPythonModule::reinterpret_base(self);
        if (base) return dynamic_cast<T*>(base->get());
        else return NULL;
    }

    static bool executePyFile(const char * filename) {
        if (!isInitialized()) {
            std::cerr << "Error cannot initialize python context" << std::endl;
            return false;
        }

        //Load the file and define all the function in the python environement
        FILE* fp = fopen(filename, "r");
        if (! fp) {
            msg_error(std::string("CANNOT OPEN ").append(filename));
            return false;
        }

        PyErr_Clear();
        PyRun_SimpleFile(fp, filename);
        if (PyErr_Occurred()) PyErr_Print();

        fclose(fp);

        PyRun_SimpleString("sys.stdout.flush()");
        PyRun_SimpleString("sys.stderr.flush()");

        return true;
    }

    static PyObject *buildArguments(const char *format,...) {
        if (!isInitialized()) {
            std::cerr << "Error cannot initialize python context" << std::endl;
            return NULL;
        }

        va_list va;
        va_start( va, format );

        PyObject* pArgs = Py_VaBuildValue( (char*)format, va );
        va_end( va );

        if ( ! pArgs ) {
            PyErr_Print();
            return NULL;
        }

        if ( ! PyTuple_Check( pArgs ) ) {    // if only one arg ...
            PyObject* t = PyTuple_New( 1 );
            PyTuple_SET_ITEM( t, 0, pArgs );
            pArgs = t;
        }

        return pArgs;
    }

    static PyObject *executePyFunction(const char * fctName, PyObject *args) {
    //    std::string command;
    //    command.append("if (\"").append(fctName).append("\" in dir()):\n");
    //    command.append("    ").append(fctName).append("()\n");
    //    PyRun_SimpleString(command.c_str());
    //    if (PyErr_Occurred()) PyErr_Print();
    //    PyRun_SimpleString("sys.stdout.flush()");
    //    PyRun_SimpleString("sys.stderr.flush()");

        if (!isInitialized()) {
            std::cerr << "Error cannot initialize python context" << std::endl;
            return NULL;
        }

        PyObject *pName = PyUnicode_FromString("__main__");
        if (pName == NULL) return NULL;

        PyObject *pModule = PyImport_Import(pName);
        Py_XDECREF(pName);
        if (pModule == NULL) return NULL;

        PyObject * pFunc = PyObject_GetAttrString(pModule, fctName);
        Py_XDECREF(pModule);
        if (pFunc == NULL) return NULL;

        PyObject * pReturn = PyObject_CallObject(pFunc, args);
        Py_XDECREF(pFunc);

        PyRun_SimpleString("sys.stdout.flush()");
        PyRun_SimpleString("sys.stderr.flush()");

        return pReturn;
    }

    static void executeCommand(const std::string & command) {
        if (!isInitialized()) {
            std::cerr << "Error cannot initialize python context" << std::endl;
            return;
        }

        PyErr_Clear();
        PyRun_SimpleString(command.c_str());
        if (PyErr_Occurred()) PyErr_Print();

        PyRun_SimpleString("sys.stdout.flush()");
        PyRun_SimpleString("sys.stderr.flush()");
    }

    static bool isInitialized() {
        return getRootContext() != NULL;
    }

    static void initPythonContext(sofa::core::objectmodel::BaseContext * ctx) {
        if (isInitialized()) return; // fast quit if the context is already initialized

        if (! Py_IsInitialized()) sofaterminal::SofaPythonModule::initModule();

        if (Py_IsInitialized())
            getRootContext() = dynamic_cast<sofa::simulation::Node*>(ctx->getRootContext());
    }

    static PyObject * returnNone() {
        Py_RETURN_NONE;
    }

    static PyObject * getAttribute(PyObject * res,const char * name) {
        return PyObject_GetAttrString(res,name);
    }

    static unsigned size(PyObject * args) {
        return Py_SIZE(args);
    }

    static PyObject * error(std::string msg) {
        PyErr_SetString(PyExc_RuntimeError,msg.c_str());
        return NULL;
    }

    static PyObject * error(PyObject * self,const char * msg) {
        PyErr_SetString(self,msg);
        return NULL;
    }


    template<class T, class VecType>
    static bool vecFromNumPy(VecType & res,PyObject * object) {
        _import_array();
        PyArrayObject * array;
        if (!PyArg_Parse(object, "O!", &PyArray_Type, &array)) return false;
        return sofaterminal::SofaPythonTypes::vecFromNumPy<T>(res,array);
    }

    template<class T, class VecType>
    static PyObject * vecToNumPy_Cpy(VecType & res) {
        _import_array();
        return sofaterminal::SofaPythonTypes::vecToNumPy_Cpy<T>(res);
    }

    template<class T>
    static PyObject * vecToNumPy_Cpy(int size,const T * data_ptr) {
        _import_array();
        return sofaterminal::SofaPythonTypes::vecToNumPy_Cpy<T>(size,data_ptr);
    }

    template<class T>
    static PyObject * vecToNumPy_Raw(int size,const T * data_ptr) {
        _import_array();
        return sofaterminal::SofaPythonTypes::vecToNumPy_Raw<T>(size,data_ptr);
    }

    template<class T, class MatType>
    static bool matFromNumPy(MatType & res,PyObject * object) {
        _import_array();
        PyArrayObject * array;
        if (!PyArg_Parse(object, "O!", &PyArray_Type, &array)) return false;
        return sofaterminal::SofaPythonTypes::matFromNumPy<T>(res,array);
    }

    template<class T, class MatType>
    static PyObject * matToNumPy_Cpy(MatType & res) {
        _import_array();
        return sofaterminal::SofaPythonTypes::matToNumPy_Cpy<T>(res);
    }


    template<class T>
    static bool getFromKwd(T & v,std::string kw,PyObject * kwds) {
        if (kwds != NULL && Py_SIZE(kwds)>0) {
            PyObject *PyKey, *PyValue;
            Py_ssize_t PyPos = 0;
            while (PyDict_Next(kwds, &PyPos, &PyKey, &PyValue)) {
                PyObject * key_bytes = PyUnicode_AsEncodedString(PyKey, "UTF-8", "strict");
                std::string key (PyBytes_AS_STRING(key_bytes));
                if (key == kw) return sofaterminal::SofaPythonTypes::getPy(v,PyValue);
            }
        }

        return false;

    }

    static std::string getType(PyObject * args) {
        return std::string(Py_TYPE(args)->tp_name);
    }

    template<class T>
    static PyObject * makePy(T v) {
        return sofaterminal::SofaPythonTypes::makePy<T>(v);
    }

    template<class T>
    static bool getPy(T & val1, PyObject * args) {
        PyObject * args1;
        if (! PyArg_ParseTuple(args, "O", &args1)) return false;

        return sofaterminal::SofaPythonTypes::getPy<T>(val1,args1);
    }

    template<class T1,class T2>
    static bool getPy(T1 & val1, T2 & val2, PyObject * args) {
        PyObject * args1;
        PyObject * args2;
        if (! PyArg_ParseTuple(args, "OO", &args1,&args2)) return false;

        if (! sofaterminal::SofaPythonTypes::getPy<T1>(val1,args1)) return false;
        if (! sofaterminal::SofaPythonTypes::getPy<T2>(val2,args2)) return false;
        return true;
    }

    template<class T1,class T2,class T3>
    static bool getPy(T1 & val1, T2 & val2,T2 & val3, PyObject * args) {
        PyObject * args1;
        PyObject * args2;
        PyObject * args3;
        if (! PyArg_ParseTuple(args, "OOO", &args1,&args2,&args3)) return false;

        if (! sofaterminal::SofaPythonTypes::getPy<T1>(val1,args1)) return false;
        if (! sofaterminal::SofaPythonTypes::getPy<T2>(val2,args2)) return false;
        if (! sofaterminal::SofaPythonTypes::getPy<T3>(val3,args3)) return false;
        return true;
    }

    static PyObject * makeTuple(std::initializer_list<PyObject*> pyobjects) {
        PyObject* pArgs = PyTuple_New(pyobjects.size());

        unsigned i=0;
        for(auto it=pyobjects.begin();it!=pyobjects.end();it++) {
            PyTuple_SetItem(pArgs, i, *it);
            i++;
        }

        return pArgs;
    }

    static FactoryType & getFactory() {
        static FactoryType * s_factory = NULL;
        if (s_factory == NULL) s_factory = new FactoryType();
        return *s_factory;
    }

    static void getCommands(core::objectmodel::Base::SPtr obj, MapCommand::Map & res) {
        const FactoryType & factory = getFactory();

        for (auto it=factory.cbegin();it!=factory.cend();it++) {
            //first is the cast function
            if (it->first(obj)) {
                //If the cast function is ok then we append all the command (in the second) to the object

                const MapCommand & cast_commands = it->second;
                for (auto it2=cast_commands.map.cbegin();it2!=cast_commands.map.cend();it2++) {
                    const std::string & command_name = it2->first;

                    if (res.find(command_name) != res.end()) {
                        std::cerr << "Warning the command " << command_name << " is registered several times for the object" << std::endl;
                    }

                    res[command_name] = it2->second;
                }
            }
        }
    }

    static PyObject* createPyObject(const core::objectmodel::Base::SPtr & sptr) {
        return sofaterminal::SofaPythonModule::createPyObject(sptr);
    }

    template<typename T, typename... Args >
    static PyObject* createNewPyObject(Args&&... args) {
        return createPyObject(typename T::SPtr(new T(args...)));
    }

    class RegisterCommand {
    public:

        RegisterCommand() {}

        template<class T>
        RegisterCommand & add(const char * command, const char * help, Function f) {
            FactoryType & factory = getFactory();

            MapCommand & command_factory = factory[&castRegisteredObject<T>];
            std::string typeName = sofa::helper::NameDecoder::decodeTypeName(typeid(T));

            if (command_factory.map.find(command) != command_factory.map.cend()) {
//                std::string type = sofa::core::objectmodel::BaseClass::decodeClassName(typeid(T));
//                std::string templateName = sofa::core::objectmodel::BaseClass::decodeTemplateName(typeid(T));
                std::cerr << "Error, this command " << command << " is already registered for type " << typeName << std::endl;
                return *this;
            }

            command_factory.name = typeName;
            command_factory.map[command] = FunctionBinding(help,f);;

            return *this;
        }

        operator int() { return 0; }
    };

};

}
