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

//int bind_link = AssistPython::RegisterCommand()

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
AssistPython::RegisterCommand()

.add<LINK>("connect", "Register the link to another container",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<core::BaseDataContainer>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    core::BaseDataContainer * data = pargs->get<0>();
    if (data == NULL) return AssistPython::returnError("Error the task doesn't exist");

//    std::cout << "PARAMS = " << data << std::endl;
//    std::cout << typeid(data).name() << std::endl;
//    std::cout << data->getValueString() << std::endl;

    LINK * link = AssistPython::reinterpret_self<LINK>(self);
    if (link==NULL)
        return AssistPython::returnError("Cannot cast self pointer to BaseDataLink");

    link->addOutput(data);
//    if (assist::core::BaseDataLinkIn* in = dynamic_cast<assist::core::BaseDataLinkIn*>(link)) task->registerInputLink(in);
//    else if (assist::core::BaseDataLinkOut* out = dynamic_cast<assist::core::BaseDataLinkOut*>(link)) task->registerOutputLink(out);
//    else return AssistPython::returnError("Error the type of the link is unknown");

//    assist::core::BaseParameter::SPtr obj = task->getParam(*objectPath).lock();

//    if (obj == NULL)
//        return AssistPython::returnError(std::string("ERROR the param ") + *objectPath + std::string(" does not exists"));

//    return AssistPython::makePyPtr(obj.get());
    return AssistPython::returnNone();
})

;

return *this;
}

operator int() { return 0; }

};

int bind_links = RegisterDataCommand()
.add<assist::core::BaseLink>()
.add<assist::core::BaseSignalIn>()
.add<assist::core::BaseSignalOut>()
;

}
