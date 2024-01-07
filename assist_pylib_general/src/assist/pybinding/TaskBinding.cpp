
#include <assist/pylib/AssistPython.h>

//////////////////////////////////////////////////////
/////Evil hack to access private members            //
/////Redefine all the private members as public !!! //
//////////////////////////////////////////////////////
#define private public
#define protected public

#include <assist/core/model/TaskNode.h>

#undef protected
#undef private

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

    assist::core::SignalIn::SPtr obj = task->getInputSignal(*objectPath).lock();

    if (obj == NULL)
        return AssistPython::returnError(std::string("ERROR the param ") + *objectPath + std::string(" does not exists"));

    return AssistPython::makePyPtr(obj.get());
})


.add<assist::core::TaskNode>("print_tasks", "Get a pointer to an output link",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {

    assist::core::TaskNode * task = AssistPython::reinterpret_self<assist::core::TaskNode>(self);
    if (task == NULL) return AssistPython::returnError("Error the task doesn't exist");


    for (unsigned i=0;i<task->m_tasks.size();i++) {
        std::cout << "-" << task->m_tasks[i]->getName() << std::endl;
    }

    return AssistPython::returnNone();
})

.add<assist::core::TaskNode>("print_requirements", "Get a pointer to an output link",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {

    assist::core::TaskNode * task = AssistPython::reinterpret_self<assist::core::TaskNode>(self);
    if (task == NULL) return AssistPython::returnError("Error the task doesn't exist");

    for (auto it=task->getOutputSignals().cbegin();it!=task->getOutputSignals().cend();it++) {
        std::cout << "*" << it->second->getName() << std::endl;
        for (auto it2=it->second->getRequirements().cbegin();it2!=it->second->getRequirements().cend();it2++) {
            std::cout << "-" << (*it2)->getClassName() << std::endl;
        }
    }

    return AssistPython::returnNone();
})

.add<assist::core::TaskNode>("print_tasks_exec", "Get a pointer to an output link",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {

    assist::core::TaskNode * task = AssistPython::reinterpret_self<assist::core::TaskNode>(self);
    if (task == NULL) return AssistPython::returnError("Error the task doesn't exist");


    for (auto it=task->getOutputSignals().cbegin();it!=task->getOutputSignals().cend();it++) {
        std::cout << "*" << it->second->getName() << std::endl;
        for (auto it2=it->second->getExecMap().cbegin();it2!=it->second->getExecMap().cend();it2++) {
            std::cout << "==" << core::helper::NameDecoder::decodeClassName(it2->first->getTypeInfo()) << std::endl;

            for (auto it3=it2->second.cbegin();it3!=it2->second.cend();it3++) {
                std::cout << "-----" << (*it3)->getName() << std::endl;
            }
        }
    }

    return AssistPython::returnNone();
})

;



}
