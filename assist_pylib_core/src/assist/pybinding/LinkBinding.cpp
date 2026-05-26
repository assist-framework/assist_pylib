#include "assist/core/model/BaseData.h"
#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/DataNode.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/type/vector.h>
#include <vector>
#include <assist/pybinding/TypeConversion.h>
#include <assist/core/model/Base.h>

namespace assist::pylib::binding {

//int bind_link = AssistPython::RegisterPyBinding()

//.add<assist::core::BaseLink>("register", "Register the link to another container",
//[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
//    auto pargs = AssistPython::parseArguments<core::TaskNode>(args);
//    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

//    core::TaskNode * task = pargs->get<0>();
//    if (task == NULL) return AssistPython::returnError("Error the task doesn't exist");


//    assist::core::BaseLink * link = AssistPython::reinterpret_self<assist::core::BaseLink>(self);
//    if (assist::core::BaseDataLinkIn* in = dynamic_cast<assist::core::BaseDataLinkIn*>(link)) task->registerInputLink(in);
//    else if (assist::core::BaseDataLinkOut* out = dynamic_cast<assist::core::BaseDataLinkOut*>(link)) task->registerOutputLink(out);
//    else return AssistPython::returnError("Error the type of the link is unknown");

////    assist::core::BaseParameter::SPtr obj = task->getParam(*objectPath).lock();

////    if (obj == NULL)
////        return AssistPython::returnError(std::string("ERROR the param ") + *objectPath + std::string(" does not exists"));

////    return AssistPython::makePyPtr(obj.get());
//    return AssistPython::returnNone();
//})



//;


struct RegisterDataCommand {

template<typename LINK>
RegisterDataCommand & add() {
    AssistPython::RegisterPyBinding()

    .add<LINK>("connect", "Register the link to another container",
    [] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
        auto pargs = AssistPython::parseArguments<core::BaseConnectable>(args);
        if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

        LINK * link = AssistPython::reinterpret_self<LINK>(self);
        if (link==NULL) return AssistPython::returnError("Cannot cast self pointer to BaseDataLink");

        if(core::BaseDataSignal* data = dynamic_cast<core::BaseDataSignal*>(pargs->get<0>()))
            link->connect(data);
        else 
            return AssistPython::returnError("Error the task doesn't exist");

        return AssistPython::returnNone();
    })
    .template add<LINK>("print", "Print the value of the associated data",
    [] (PyObject * self, PyObject * /*args*/, PyObject * /*kwds*/) -> PyObject * {
        LINK * link = AssistPython::reinterpret_self<LINK>(self);
        if (link==NULL) return AssistPython::returnError("Cannot cast self pointer to BaseDataLink");

        std::cout << link->getLinked()->getValueString() << std::endl;

        return AssistPython::returnNone();
    });

    ;

    return *this;
}

operator int() { return 0; }

};

int bind_links = RegisterDataCommand()
.add<assist::core::BaseDataLinkIn>()
.add<assist::core::BaseDataLinkOut>()
;

int bind_links_inout = AssistPython::RegisterPyBinding()
.add<assist::core::BaseDataLinkInOut>("connect", "Register the link to another container",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<core::BaseConnectable>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    core::BaseDataLinkInOut * link = AssistPython::reinterpret_self<core::BaseDataLinkInOut>(self);
    if (link==NULL) return AssistPython::returnError("Cannot cast self pointer to BaseDataLink");

    if(core::BaseDataNode* data = dynamic_cast<core::BaseDataNode*>(pargs->get<0>()))
        data->connect(link);
    else 
        return AssistPython::returnError("Error the task doesn't exist");

    return AssistPython::returnNone();
});

}
