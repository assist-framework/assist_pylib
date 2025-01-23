#include <assist/core/Context.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/helper/XmlLoader.h>

namespace assist::pylib::binding {

int bind_rootNode_attr = AssistPython::RegisterAttribute()
.add<assist::core::Context>(
[](PyWrapper * wrapper) {
    wrapper->addAttribute("internalData","Access to internal data",
    [](PyObject * self,const char*) -> PyObject* {
        assist::core::Context * root = AssistPython::reinterpret_self<assist::core::Context>(self);
        if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");
        return AssistPython::makePyPtr(&root->internalData());
    });

});


int bind_rootNode = AssistPython::RegisterCommand()
.add<assist::core::Context>("get_task", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string * objectPath = pargs->get<0>();

    assist::core::Context * root = AssistPython::reinterpret_self<assist::core::Context>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    assist::core::TaskNode::WPtr obj = root->getTask(*objectPath);
    auto task = obj.lock();
    if (! task)
        return AssistPython::returnError(std::string("ERROR the object ") + *objectPath + std::string(" does not exists"));

    return AssistPython::makePyPtr(task.get());
}).add<assist::core::Context>("get_data", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string * objectPath = pargs->get<0>();

    assist::core::Context * root = AssistPython::reinterpret_self<assist::core::Context>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    assist::core::BaseDataNode::WPtr obj = root->getData(*objectPath);
    auto data = obj.lock();
    if (! data)
        return AssistPython::returnError(std::string("ERROR the object ") + *objectPath + std::string(" does not exists"));

    return AssistPython::makePyPtr(data.get(),data->getDerivedTypeInfo());
})
.add<assist::core::Context>("create_data", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * kwds) -> PyObject * {
    assist::core::Context * root = AssistPython::reinterpret_self<assist::core::Context>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string * cn = pargs->get<0>();

    core::BaseObjectDescription arg;
    arg.className = *cn;

    std::map<std::string,std::string> py_args;

    if (kwds != NULL && Py_SIZE(kwds)>0) {
        PyObject *PyKey, *PyValue;
        Py_ssize_t PyPos = 0;

        while (PyDict_Next(kwds, &PyPos, &PyKey, &PyValue)) {
            PyObject * key_bytes = PyUnicode_AsEncodedString(PyKey, "UTF-8", "strict");
            std::string key (PyBytes_AS_STRING(key_bytes));

            std::string parse_string ;
            if (! AssistPythonType::getPy(parse_string,PyValue)) continue;

            if (key=="template") arg.templateName = parse_string;
            else py_args[key] = parse_string;
        }
    }

    auto obj = root->createNode(&arg);
    auto data = std::dynamic_pointer_cast<core::BaseDataNode>(obj);
    if (! data) {
        return AssistPython::returnError(std::string("ERROR the object ") + arg.className + std::string(" is not in the factory"));
    }

    for (auto it=py_args.cbegin();it!=py_args.cend();it++) {
        obj->setAttribute(it->first,it->second);
    }

    root->addNode(obj);

    return AssistPython::makePyPtr(data.get(),data->getDerivedTypeInfo());
})

.add<assist::core::Context>("create_task", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * kwds) -> PyObject * {
    assist::core::Context * root = AssistPython::reinterpret_self<assist::core::Context>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string * cn = pargs->get<0>();

    core::BaseObjectDescription arg;
    arg.className = *cn;

    std::map<std::string,std::string> py_args;

    if (kwds != NULL && Py_SIZE(kwds)>0) {
        PyObject *PyKey, *PyValue;
        Py_ssize_t PyPos = 0;
        while (PyDict_Next(kwds, &PyPos, &PyKey, &PyValue)) {
            PyObject * key_bytes = PyUnicode_AsEncodedString(PyKey, "UTF-8", "strict");
            std::string key (PyBytes_AS_STRING(key_bytes));

            std::string parse_string ;
            if (! AssistPythonType::getPy(parse_string,PyValue)) continue;

            if (key=="template") arg.templateName = parse_string;
            else py_args[key] = parse_string;
        }
    }

    auto obj = root->createNode(&arg);
    if (! obj) {
        return AssistPython::returnError(std::string("ERROR the object ") + arg.className + std::string(" is not in the factory"));
    }

    for (auto it=py_args.cbegin();it!=py_args.cend();it++) {
        obj->setAttribute(it->first,it->second);
    }

    root->addNode(obj);

    return AssistPython::makePyPtr(obj.get());
})

.add<assist::core::Context>("del_object", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    assist::core::Context * root = AssistPython::reinterpret_self<assist::core::Context>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    auto pargs = AssistPython::parseArguments<core::BaseNode>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    core::BaseNode * object = pargs->get<0>();
    if (! object) {
        return AssistPython::returnError(std::string("The parameter is not an object of the graph"));
    }

    root->delNode(object);

    return AssistPython::returnNone();
})

.add<assist::core::Context>("list_task", "List the objects in the context",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    assist::core::Context * root = AssistPython::reinterpret_self<assist::core::Context>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    const std::set<core::TaskNode::SPtr> & objects = root->getTasks();
    std::cout << "Objects in the context are : " << std::endl;
    for (auto it=objects.cbegin();it!=objects.cend();it++) {
        std::cout << "  - " << (*it)->getName() << "(" << (*it)->getClassName() << ")" << std::endl;
    }

    return AssistPython::returnNone();
})

.add<assist::core::Context>("list_data", "List the objects in the context",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    assist::core::Context * root = AssistPython::reinterpret_self<assist::core::Context>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    const std::set<core::BaseDataNode::SPtr> & objects = root->getDatas();
    std::cout << "Objects in the context are : " << std::endl;
    for (auto it=objects.cbegin();it!=objects.cend();it++) {
        std::cout << "  - " << (*it)->getName() << "(" << (*it)->getClassName() << ")" << std::endl;
    }

    return AssistPython::returnNone();
})

.add<assist::core::Context>("load_scene", "Load a XML file",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());
    std::string * filename = pargs->get<0>();

    assist::core::Context * root = AssistPython::reinterpret_self<assist::core::Context>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    root->loadXML(*filename);

    return AssistPython::returnNone();
})

.add<assist::core::Context>("clear", "Clear the graph",
[] (PyObject * self, PyObject * ,PyObject * /*kwds*/) -> PyObject * {
    assist::core::Context * root = AssistPython::reinterpret_self<assist::core::Context>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    root->clear();

    return AssistPython::returnNone();
})


.add_args<assist::core::Context,std::string>("test_string", "Clear the graph",
[] (assist::core::Context * self, AssistPythonModule::ParsedArguments<std::string> * args) -> PyObject * {
    std::cout << "Arg : " << *args->get<0>() << std::endl;
    return AssistPython::returnNone();
})
;

}
