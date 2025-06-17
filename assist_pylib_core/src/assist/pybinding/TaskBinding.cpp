
#include <assist/pylib/AssistPython.h>

//////////////////////////////////////////////////////
/////Evil hack to access private members            //
/////Redefine all the private members as public !!! //
//////////////////////////////////////////////////////
#define private public
#define protected public

#include <assist/core/model/nodes/TaskNode.h>

#undef protected
#undef private

namespace assist::pylib::binding {

static void set_attribute_tasknode(PyWrapper::SPtr wrapper, AssistPythonModule::AttributeBuilder & builder) {
    assist::core::TaskNode * task = wrapper->doCast<assist::core::TaskNode>();

    for (auto it=task->getInputLinks().cbegin();it!=task->getInputLinks().cend();it++) {
        auto * link = (*it).get();
        builder.addAttribute(link->getName(),link->getHelp(),
        [](PyObject * self,const char * name) -> PyObject* {
            assist::core::TaskNode * node = AssistPython::reinterpret_self<assist::core::TaskNode>(self);
            if (node == NULL) return AssistPython::returnError("Self is no a TaskNode");

            auto link = node->getInputLink(name).lock();

            if (link) return AssistPythonType::makePyPtr(link.get());
            else return AssistPython::returnError(std::string("InputLink ") + std::string(name) + " does not exists");
        });
    }

    for (auto it=task->getOutputLinks().cbegin();it!=task->getOutputLinks().cend();it++) {
        auto * link = (*it).get();
        builder.addAttribute(link->getName(),link->getHelp(),
        [](PyObject * self,const char * name) -> PyObject* {
            assist::core::TaskNode * node = AssistPython::reinterpret_self<assist::core::TaskNode>(self);
            if (node == NULL) return AssistPython::returnError("Self is no a TaskNode");

            auto link = node->getOutputLink(name).lock();

            if (link) return AssistPythonType::makePyPtr(link.get());
            else return AssistPython::returnError(std::string("OutputLink ") + std::string(name) + " does not exists");
        });
    }

    for (auto it=task->getOutputSignals().cbegin();it!=task->getOutputSignals().cend();it++) {
        auto * link = (*it).get();
        builder.addAttribute(link->getName(),link->getHelp(),
        [](PyObject * self,const char * name) -> PyObject* {
          assist::core::TaskNode * node = AssistPython::reinterpret_self<assist::core::TaskNode>(self);
          if (node == NULL) return AssistPython::returnError("Self is no a TaskNode");

          auto link = node->getOutputSignal(name).lock();

          if (link) return AssistPythonType::makePyPtr(link.get());
          else return AssistPython::returnError(std::string("SignalOut ") + std::string(name) + " does not exists");
        });
    }
}

int bind_task_attribute = AssistPython::RegisterAttribute()
.add<assist::core::TaskNode>(&set_attribute_tasknode);

int bind_task = AssistPython::RegisterCommand()
.add<assist::core::TaskNode>("get_param", "Get  a pointer to a parameter of the task",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string * objectPath = pargs->get<0>();

    assist::core::TaskNode * task = AssistPython::reinterpret_self<assist::core::TaskNode>(self);
    if (task == NULL) return AssistPython::returnError("Error the task doesn't exist");

    assist::core::BaseParams::SPtr obj = task->getParam(*objectPath).lock();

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

    assist::core::BaseSignalIn::SPtr obj = task->getInputSignal(*objectPath).lock();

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
        std::cout << "*" << (*it)->getName() << std::endl;
        for (auto it2=(*it)->getRequirements().cbegin();it2!=(*it)->getRequirements().cend();it2++) {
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
        std::cout << "*" << (*it)->getName() << std::endl;
        for (auto it2=(*it)->getExecMap().cbegin();it2!=(*it)->getExecMap().cend();it2++) {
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
