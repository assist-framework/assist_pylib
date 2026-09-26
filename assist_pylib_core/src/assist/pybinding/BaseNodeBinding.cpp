#if defined(__clang__)
#pragma clang diagnostic ignored "-Wkeyword-macro"
#endif

#include <assist/pylib/AssistPython.h>

//////////////////////////////////////////////////////
/////Evil hack to access private members            //
/////Redefine all the private members as public !!! //
//////////////////////////////////////////////////////
#define private public
#define protected public

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/nodes/BaseNodeContext.h>
#include <assist/core/model/links/ProxyLink.h>
#include <assist/core/model/BaseLinks.h>
#include <assist/core/model/links/Signals.h>

#undef protected
#undef private

namespace assist::pylib::binding {

static core::BaseConnectable *find_pin(core::BaseNode *node,const std::string &name) {
    if(!node)return nullptr;
    for(auto *pin:node->getConnectable())if(pin && name==pin->getName())return pin;
    if(auto *context=dynamic_cast<core::BaseNodeContext*>(node)) {
        for(auto *pin:context->inputProxies())if(pin && name==pin->getName())return pin->getConnectable();
        for(auto *pin:context->outputProxies())if(pin && name==pin->getName())return pin->getConnectable();
    }
    return nullptr;
}


inline PyObject * get_attr(assist::core::BaseNode * node,const char * name) {
    auto param = node->getParam(name);
    if (param) return AssistPythonType::makePyPtr(param);
    else return AssistPython::returnError(std::string("Parameter ") + std::string(name) + " does not exists");

}

static void set_attribute_basenode(PyWrapper::SPtr wrapper, AssistPythonModule::AttributeBuilder & builder) {
    assist::core::BaseNode * node = wrapper->doCast<assist::core::BaseNode>();

    for (auto param : node->getParams()) {
        builder.addAttribute(param->getName(),param->getHelp(),
          [](PyObject * self,const char * name) -> PyObject* {
              assist::core::BaseNode * node = AssistPython::reinterpret_self<assist::core::BaseNode>(self);
              if (node == NULL) return AssistPython::returnError("Self is no a Node");

              return get_attr(node,name);
          });
    }
}

int bind_node_debug = AssistPython::RegisterPyBinding()
.add<assist::core::BaseNode>("describe", "Return name, class and help for this node.",
[](PyObject *self, PyObject *, PyObject *) -> PyObject * {
    auto *node = AssistPython::reinterpret_self<assist::core::BaseNode>(self);
    if (!node) return AssistPython::returnError("Expected a graph node");
    return Py_BuildValue("{s:s,s:s,s:s}", "name", node->getName(),
        "class", node->getClassName().c_str(), "help", node->getDescription() ? node->getDescription() : "");
})
.add<assist::core::BaseNode>("list_pins", "Return this node's connectable pins as a Python list.",
[](PyObject *self, PyObject *, PyObject *) -> PyObject * {
    auto *node = AssistPython::reinterpret_self<assist::core::BaseNode>(self);
    if (!node) return AssistPython::returnError("Expected a graph node");
    auto pins = node->getConnectable();
    return AssistPython::makePyList(pins.begin(), pins.end());
})
.add<assist::core::BaseNode>("get_pin", "get_pin(name): return a connectable pin; raise if absent.",
[](PyObject *self, PyObject *args, PyObject *) -> PyObject * {
    auto parsed = AssistPython::parseArguments<std::string>(args);
    if (!parsed->isValid()) return AssistPython::returnError(parsed->error());
    auto *node = AssistPython::reinterpret_self<assist::core::BaseNode>(self);
    if (!node) return AssistPython::returnError("Expected a graph node");
    for (auto *pin : node->getConnectable())
        if (*parsed->get<0>() == pin->getName()) return AssistPython::makePyPtr(pin);
    return AssistPython::returnError("Unknown pin: " + *parsed->get<0>());
})
.add<assist::core::BaseNode>("get_param_str", "get_param_str(name): return a parameter's textual value.",
[](PyObject *self,PyObject *args,PyObject *) -> PyObject * {
    auto parsed=AssistPython::parseArguments<std::string>(args);
    if(!parsed->isValid()) return AssistPython::returnError(parsed->error());
    auto *node=AssistPython::reinterpret_self<assist::core::BaseNode>(self);
    if(!node) return AssistPython::returnError("Expected a graph node");
    auto *data=node->getParam(*parsed->get<0>());
    if(!data) return AssistPython::returnError("Unknown configurable field: "+*parsed->get<0>());
    return AssistPython::makePy<std::string>(data->getValueString());
})
.add<assist::core::BaseNode>("set", "set(name, value): configure a parameter or data field from its textual representation.",
[](PyObject *self,PyObject *args,PyObject *) -> PyObject * {
    auto parsed=AssistPython::parseArguments<std::string,std::string>(args);
    if(!parsed->isValid())return AssistPython::returnError(parsed->error());
    auto *node=AssistPython::reinterpret_self<assist::core::BaseNode>(self);
    if(!node)return AssistPython::returnError("Expected a graph node");
    auto *data=node->getParam(*parsed->get<0>());
    if(!data)return AssistPython::returnError("Unknown configurable field: "+*parsed->get<0>());
    data->setValueString(*parsed->get<1>());
    return AssistPython::returnNone();
})
.add<assist::core::BaseNode>("connect", "connect(input_name, source_node, output_name): connect data or signal endpoints with validation.",
[](PyObject *self,PyObject *args,PyObject *) -> PyObject * {
    auto parsed=AssistPython::parseArguments<std::string,core::BaseNode,std::string>(args);
    if(!parsed->isValid())return AssistPython::returnError(parsed->error());
    auto *destinationNode=AssistPython::reinterpret_self<assist::core::BaseNode>(self);
    auto *sourceNode=parsed->get<1>();
    auto *destination=find_pin(destinationNode,*parsed->get<0>());
    auto *source=find_pin(sourceNode,*parsed->get<2>());
    if(!destination)return AssistPython::returnError("Unknown input pin: "+*parsed->get<0>());
    if(!source)return AssistPython::returnError("Unknown output pin: "+*parsed->get<2>());
    std::stringstream error;
    if(auto *sourceData=dynamic_cast<core::BaseDataSignal*>(source)) {
        if(auto *input=dynamic_cast<core::BaseDataLinkIn*>(destination)) {
            if(!input->canConnect(sourceData,&error))return AssistPython::returnError(error.str());
            input->connect(sourceData);return AssistPython::returnNone();
        }
        if(auto *input=dynamic_cast<core::BaseDataListInput*>(destination)) {
            if(!input->canConnect(sourceData,&error))return AssistPython::returnError(error.str());
            input->connect(sourceData);return AssistPython::returnNone();
        }
        if(auto *input=dynamic_cast<core::BaseDataSignal*>(destination)) {
            if(!input->canConnect(sourceData,&error))return AssistPython::returnError(error.str());
            input->connect(sourceData);return AssistPython::returnNone();
        }
    }
    if(auto *signal=dynamic_cast<core::BaseSignalOut*>(source)) {
        if(auto *input=dynamic_cast<core::TaskInput_BaseConnectable*>(destination)) {
            if(!signal->canConnect(input,&error))return AssistPython::returnError(error.str());
            signal->connect(input);return AssistPython::returnNone();
        }
    }
    return AssistPython::returnError("Pins are not a compatible data or signal pair");
});

int bind_node = AssistPython::RegisterPyAttribute()
.add<assist::core::BaseNode>(&set_attribute_basenode);

}
