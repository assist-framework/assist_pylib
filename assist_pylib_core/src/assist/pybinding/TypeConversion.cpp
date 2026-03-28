#include <assist/core/model/Context.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/type/TextFile.h>

namespace assist::pylib::binding {

struct RegisterVecSimpleCommand {

    template<typename T>
    RegisterVecSimpleCommand & add() {
        AssistPython::RegisterPyBinding()
        .add<std::vector<T> >("from_numpy", "Get an object from the graph",
        [] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
            _import_array();

            auto pargs = AssistPython::parseArguments<PyArrayObject>(args);
            if (!pargs->isValid()) return AssistPython::returnError(pargs->error());

            PyArrayObject * array = pargs->get<0>();

            NPY_TYPES type = (NPY_TYPES) PyArray_TYPE(array);
            if (type != AssistPythonType::getNpyType<T>()) {
                std::stringstream err;
                err << "Type " << type << " is incompatible with the vector" << core::helper::NameDecoder::decodeFullName(typeid(T));
                return AssistPython::returnError(err.str());
            }

            std::vector<T> * vec = AssistPython::reinterpret_self<std::vector<T>>(self);
            if (vec==NULL) return AssistPython::returnError("The calling object is not a vec<T>");

            unsigned totalSize = PyArray_SIZE(array);
            vec->resize(totalSize);

            void * data = PyArray_DATA(array);

            memcpy(vec->data(),data,totalSize*sizeof(T));

            return AssistPython::returnNone();
        });

        AssistPython::RegisterPyBinding()
        .add<std::vector<T> >("to_numpy", "Get an object from the graph",
        [] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
            _import_array();

            std::vector<T> * vec = AssistPython::reinterpret_self<std::vector<T>>(self);
            if (vec==NULL) return AssistPython::returnError("The calling object is not a vec<T>");

            const int ND{ 1 };
            npy_intp npysize = vec->size();

            PyObject * obj = PyArray_SimpleNew(ND,&npysize,AssistPythonType::getNpyType<T>());
            void * data = PyArray_DATA((PyArrayObject*) obj);

            memcpy(data,vec->data(),vec->size()*sizeof(T));

            return obj;
        });

        return *this;
    }

    operator int() { return 0; }
};


int reg_vec_simple = RegisterVecSimpleCommand()
.add<double>()
.add<int>()
.add<float>()
.add<unsigned>()
.add<char>();



struct TextFileCommand {

    template<typename T>
    TextFileCommand & add() {
        AssistPython::RegisterPyBinding()
        .add<assist::core::TextFile>("print", "print the text",
        [] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {

            assist::core::TextFile * text = AssistPython::reinterpret_self<assist::core::TextFile>(self);
            if (text == NULL) return AssistPython::returnError("Error the text doesn't exist");

            std::cout << text->getText() << std::endl;

            return AssistPython::returnNone();
        });

        return *this;
    }

    operator int() { return 0; }
};

int reg_textfile = TextFileCommand()
.add<assist::core::TextFile>();

}
