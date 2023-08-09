#include <assist/core/model/Base.h>
#include <assist/core/model/DataNode.h>
#include <assist/core/model/TaskNode.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/type/vector.h>
#include <vector>
#include <assist/pybinding/TypeConversion.h>
#include <assist/core/model/Base.h>

namespace assist::python::binding {

int bind_task = AssistPython::RegisterCommand()
.add<assist::core::TaskNode>("get_param", "Get  a pointer to a parameter of the task",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string * objectPath = pargs->get<0>();

    assist::core::TaskNode * task = AssistPython::reinterpret_self<assist::core::TaskNode>(self);
    if (task == NULL) return AssistPython::returnError("Error the task doesn't exist");

    assist::core::BaseParameter::SPtr obj = task->getParam(*objectPath).lock();

    if (obj == NULL)
        return AssistPython::returnError(std::string("ERROR the param ") + *objectPath + std::string(" does not exists"));

    return AssistPython::makePyPtr(obj.get());
})


.add<assist::core::TaskNode>("get_input", "Get a pointer to an input link",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string * objectPath = pargs->get<0>();

    assist::core::TaskNode * task = AssistPython::reinterpret_self<assist::core::TaskNode>(self);
    if (task == NULL) return AssistPython::returnError("Error the task doesn't exist");

    assist::core::BaseDataLinkIn::SPtr obj = task->getInputLink(*objectPath).lock();

    if (obj == NULL)
        return AssistPython::returnError(std::string("ERROR the param ") + *objectPath + std::string(" does not exists"));

    return AssistPython::makePyPtr(obj.get());
})

.add<assist::core::TaskNode>("get_output", "Get a pointer to an output link",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string * objectPath = pargs->get<0>();

    assist::core::TaskNode * task = AssistPython::reinterpret_self<assist::core::TaskNode>(self);
    if (task == NULL) return AssistPython::returnError("Error the task doesn't exist");

    assist::core::BaseDataLinkOut::SPtr obj = task->getOutputLink(*objectPath).lock();

    if (obj == NULL)
        return AssistPython::returnError(std::string("ERROR the param ") + *objectPath + std::string(" does not exists"));

    return AssistPython::makePyPtr(obj.get());
})

.add<assist::core::TaskNode>("get_signal", "Get a pointer to an output link",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string * objectPath = pargs->get<0>();

    assist::core::TaskNode * task = AssistPython::reinterpret_self<assist::core::TaskNode>(self);
    if (task == NULL) return AssistPython::returnError("Error the task doesn't exist");

    assist::core::Signal::SPtr obj = task->getSignal(*objectPath).lock();

    if (obj == NULL)
        return AssistPython::returnError(std::string("ERROR the param ") + *objectPath + std::string(" does not exists"));

    return AssistPython::makePyPtr(obj.get());
})

;



}
