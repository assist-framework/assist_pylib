
#include "assist/core/model/Base.h"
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

//The function is given as template !
template <auto MethodPtr>
static PyObject * getTaskAttribute(PyObject * self,const char * name) {
    assist::core::TaskNode * node = AssistPython::reinterpret_self<assist::core::TaskNode>(self);
    if (node == NULL) return AssistPython::returnError("Self is no a TaskNode");

    auto link = (node->*MethodPtr)(name);

    if (link) return AssistPythonType::makePyPtr(link);
    else return AssistPython::returnError(std::string("Attribute ") + std::string(name) + " does not exists");
}

//The function is given as template !
template <auto MethodListPtr,auto MethodPtr>
static void registerAttribute(AssistPythonModule::AttributeBuilder & builder,assist::core::TaskNode * task) {
    auto& links = (task->*MethodListPtr)();

    for (auto it=links.cbegin();it!=links.cend();it++) {
        auto * link = (*it);
        builder.addAttribute(link->getName(),link->getHelp(),&getTaskAttribute<MethodPtr>);
    }
}

static void set_attribute_tasknode(PyWrapper::SPtr wrapper, AssistPythonModule::AttributeBuilder & builder) {
    assist::core::TaskNode * task = wrapper->doCast<assist::core::TaskNode>();

    registerAttribute<&assist::core::TaskNode::getInputLinks,&assist::core::TaskNode::getInputLink>(builder,task);
    registerAttribute<&assist::core::TaskNode::getOutputLinks,&assist::core::TaskNode::getOutputLink>(builder,task);
    registerAttribute<&assist::core::TaskNode::getInOutputLinks,&assist::core::TaskNode::getInOutputLink>(builder,task);
//    registerAttribute<&assist::core::TaskNode::getOutputSignals,&assist::core::TaskNode::getOutputSignal>(builder,task);
    registerAttribute<&assist::core::TaskNode::getDataOuts,&assist::core::TaskNode::getDataOut>(builder,task);
    registerAttribute<&assist::core::TaskNode::getDataListInputs,&assist::core::TaskNode::getDataListInput>(builder,task);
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

    assist::core::BaseData * obj = task->getParam(*objectPath);

    if (obj == NULL)
        return AssistPython::returnError(std::string("ERROR the param ") + *objectPath + std::string(" does not exists"));

    return AssistPython::makePyPtr(obj);
})


.add<assist::core::TaskNode>("get_input", "Get a pointer to an input link",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string * objectPath = pargs->get<0>();

    assist::core::TaskNode * task = AssistPython::reinterpret_self<assist::core::TaskNode>(self);
    if (task == NULL) return AssistPython::returnError("Error the task doesn't exist");

    assist::core::BaseDataLinkIn * obj = task->getInputLink(*objectPath);

    if (obj == NULL)
        return AssistPython::returnError(std::string("ERROR the param ") + *objectPath + std::string(" does not exists"));

    return AssistPython::makePyPtr(obj);
})

.add<assist::core::TaskNode>("get_output", "Get a pointer to an output link",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string * objectPath = pargs->get<0>();

    assist::core::TaskNode * task = AssistPython::reinterpret_self<assist::core::TaskNode>(self);
    if (task == NULL) return AssistPython::returnError("Error the task doesn't exist");

    assist::core::BaseDataLinkOut * obj = task->getOutputLink(*objectPath);

    if (obj == NULL)
        return AssistPython::returnError(std::string("ERROR the param ") + *objectPath + std::string(" does not exists"));

    return AssistPython::makePyPtr(obj);
})

.add<assist::core::TaskNode>("get_inoutput", "Get a pointer to an inoutput link",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string * objectPath = pargs->get<0>();

    assist::core::TaskNode * task = AssistPython::reinterpret_self<assist::core::TaskNode>(self);
    if (task == NULL) return AssistPython::returnError("Error the task doesn't exist");

    assist::core::BaseDataLinkInOut * obj = task->getInOutputLink(*objectPath);

    if (obj == NULL)
        return AssistPython::returnError(std::string("ERROR the param ") + *objectPath + std::string(" does not exists"));

    return AssistPython::makePyPtr(obj);
})

.add<assist::core::TaskNode>("print_tasks", "Get a pointer to an output link",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {

    assist::core::TaskNode * task = AssistPython::reinterpret_self<assist::core::TaskNode>(self);
    if (task == NULL) return AssistPython::returnError("Error the task doesn't exist");

    for (core::BaseLocalTask* t : task->getTasks()) {
        std::cout << "-" << t->getName() << std::endl;
    }

    return AssistPython::returnNone();
})

//.add<assist::core::TaskNode>("print_requirements", "Get a pointer to an output link",
//[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {

//    assist::core::TaskNode * task = AssistPython::reinterpret_self<assist::core::TaskNode>(self);
//    if (task == NULL) return AssistPython::returnError("Error the task doesn't exist");

//    for (auto it=task->getOutputSignals().cbegin();it!=task->getOutputSignals().cend();it++) {
//        std::cout << "*" << (*it)->getName() << std::endl;
//        const auto & req = (*it)->getSignal()->getInstalledRequirementsTasks();
//        for (auto it2=req.cbegin();it2!=req.cend();it2++) {
//            if (it2->requirement==NULL) {
//                std::cout << "== ???"<< std::endl;
//            } else {
//                std::cout << "==" << core::helper::NameDecoder::decodeClassName(it2->requirement->typeInfo()) << std::endl;
//                std::cout << "-----" << it2->requirement->getTask()->getName() << std::endl;
//            }
//        }
//    }

//    return AssistPython::returnNone();
//})

//.add<assist::core::TaskNode>("print_tasks_exec", "Get a pointer to an output link",
//[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {

//    assist::core::TaskNode * task = AssistPython::reinterpret_self<assist::core::TaskNode>(self);
//    if (task == NULL) return AssistPython::returnError("Error the task doesn't exist");


//    for (auto it=task->getOutputSignals().cbegin();it!=task->getOutputSignals().cend();it++) {
//        std::cout << "*" << (*it)->getName() << std::endl;
//        const auto & tasks = (*it)->getSignal()->getInstalledRequirementsTasks();
//        for (auto it2=tasks.cbegin();it2!=tasks.cend();it2++) {
//            if (it2->requirement==NULL) {
//                std::cout << "== ???"<< std::endl;
//            } else {
//                std::cout << "==" << core::helper::NameDecoder::decodeClassName(it2->requirement->typeInfo()) << std::endl;
//                std::cout << "-----" << it2->requirement->getTask()->getName() << std::endl;
//            }
//        }

//        const auto & tasks_input = (*it)->getSignal()->getInstalledInputsTasks();
//        for (auto it2=tasks_input.cbegin();it2!=tasks_input.cend();it2++) {
//            std::cout << "==" << core::helper::NameDecoder::decodeClassName(it2->input->typeInfo()) << std::endl;
//            std::cout << "-----" << it2->input->getTask()->getName() << std::endl;
//        }
//    }

//    return AssistPython::returnNone();
//})

;



}
