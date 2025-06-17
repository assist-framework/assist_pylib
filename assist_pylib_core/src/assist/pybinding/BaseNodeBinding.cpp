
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
    auto param = node->getParam(name).lock();
    if (param) return AssistPythonType::makePyPtr(param.get());
    else return AssistPython::returnError(std::string("Parameter ") + std::string(name) + " does not exists");

}

static void set_attribute_basenode(PyWrapper::SPtr wrapper, AssistPythonModule::AttributeBuilder & builder) {
    assist::core::BaseNode * node = wrapper->doCast<assist::core::BaseNode>();

    for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
        core::BaseParams * param = (*it).get();
        builder.addAttribute(param->getName(),param->getHelp(),
          [](PyObject * self,const char * name) -> PyObject* {
              assist::core::BaseNode * node = AssistPython::reinterpret_self<assist::core::BaseNode>(self);
              if (node == NULL) return AssistPython::returnError("Self is no a Node");

              return get_attr(node,name);
          });
    }
}

int bind_node = AssistPython::RegisterAttribute()
.add<assist::core::BaseNode>(&set_attribute_basenode);

}
