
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
});

int bind_node = AssistPython::RegisterPyAttribute()
.add<assist::core::BaseNode>(&set_attribute_basenode);

}
