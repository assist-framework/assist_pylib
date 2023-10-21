#include <assist/pylib/task/PyExecuteFunction.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/ObjectFactory.h>

namespace assist::python {

int PyExecuteFunctionClass = core::RegisterObject("Component to load a python file in the python interpretor")
.add_task<PyExecuteFunction>();

int conv1 = core::TypeConvFactory::RegisterConversion("Python")
.add<bool,PyObject*>([](const bool * in,PyObject* * out) {
    *out = AssistPython::makePy<bool>(*in);
})
.add<int,PyObject*>([](const int * in,PyObject* * out) {
    *out = AssistPython::makePy<int>(*in);
})
.add<std::vector<int>,PyObject*>([](const std::vector<int> * in,PyObject* * out) {
    *out = AssistPython::makePy<std::vector<int>>(*in);
})





.add<PyObject*,bool>([](PyObject * const * in,bool * out) {
    if(! AssistPythonType::getPy<bool>(*out,*in)) PyErr_Print();
})
.add<PyObject*,int>([](PyObject * const * in,int * out) {
    if(!AssistPythonType::getPy<int>(*out,*in)) PyErr_Print();
})
.add<PyObject*,std::vector<int>>([](PyObject* const * in, std::vector<int> * out) {
    if(!AssistPythonType::getPy<std::vector<int>>(*out,*in)) PyErr_Print();
})
;

}
