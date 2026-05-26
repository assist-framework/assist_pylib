#include <assist/core/model/Context.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/core/ObjectFactory.h>

namespace assist::pylib::binding {

int bind_rootNode = AssistPython::RegisterPyBinding()
.add<assist::core::Context>("get_node", "Get a node from the context by path",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string * objectPath = pargs->get<0>();

    assist::core::Context * root = AssistPython::reinterpret_self<assist::core::Context>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    assist::core::BaseNode * task = root->getNode(*objectPath);
    if (! task)
        return AssistPython::returnError(std::string("ERROR the object ") + *objectPath + std::string(" does not exists"));

    return AssistPython::makePyPtr(task);
})
.add<assist::core::BaseNodeContext>("get_node", "Get a node from BaseNodeContext by path",
    [] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
        auto pargs = AssistPython::parseArguments<std::string>(args);
        if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

        std::string * objectPath = pargs->get<0>();

        assist::core::BaseNodeContext * root = AssistPython::reinterpret_self<assist::core::BaseNodeContext>(self);
        if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

        assist::core::BaseNode * task = root->getNode(*objectPath);
        if (! task)
            return AssistPython::returnError(std::string("ERROR the object ") + *objectPath + std::string(" does not exists"));

        return AssistPython::makePyPtr(task);
    })
.add<assist::core::Context>("create_data", "Create a new data node in the context",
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

    auto obj = core::ObjectFactory::create(&arg);
    auto data = std::dynamic_pointer_cast<core::BaseDataNode>(obj);
    if (! data) {
        return AssistPython::returnError(std::string("ERROR the object ") + arg.className + std::string(" is not in the factory"));
    }

    for (auto it=py_args.cbegin();it!=py_args.cend();it++) {
        auto p = obj->getParam(it->first);
        if (p != NULL) p->setValueString(it->second.c_str());
    }

    root->moveNode(obj);

    return AssistPython::makePyPtr(data.get());
})

.add<assist::core::Context>("create_node", "Create a new node in the context",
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

    auto obj = core::ObjectFactory::create(&arg);
    if (! obj) {
        return AssistPython::returnError(std::string("ERROR the object ") + arg.className + std::string(" is not in the factory"));
    }

    for (auto it=py_args.cbegin();it!=py_args.cend();it++) {
        auto p = obj->getParam(it->first);
        if (p != NULL) p->setValueString(it->second.c_str());
    }

    root->moveNode(obj);

    return AssistPython::makePyPtr(obj.get());
})

.add<assist::core::Context>("delete_node", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    assist::core::Context * root = AssistPython::reinterpret_self<assist::core::Context>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    core::BaseNode * node = NULL;

    auto pargs_name = AssistPython::parseArguments<std::string>(args);
    if (pargs_name->isValid()) {
        std::string name = *pargs_name->get<0>();
        node = core::Context::getRootContext()->getNode(name);
    } else {
        PyErr_Clear();  // ← Très important ici pour effacer l’erreur de parseArguments<std::string>

        auto pargs_ptr = AssistPython::parseArguments<core::BaseNode>(args);
        if (!pargs_ptr->isValid()) return AssistPython::returnError(pargs_ptr->error());

        node = pargs_ptr->get<0>();
    }

    if (! node) {
        return AssistPython::returnError(std::string("The parameter is not an object of the graph"));
    }

    node->setContainerContext(NULL);

    return AssistPython::returnNone();
})

.add<assist::core::Context>("list_nodes", "List the objects in the context",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    assist::core::Context * root = AssistPython::reinterpret_self<assist::core::Context>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    std::cout << "Objects in the context are : " << std::endl;
    for (auto n : root->getNodes()) {
        std::cout << "  - " << n->getName() << "(" << n->getClassName() << ")" << std::endl;
    }

    return AssistPython::returnNone();
})

.add<assist::core::Context>("clear", "Clear the graph",
[] (PyObject * self, PyObject * ,PyObject * /*kwds*/) -> PyObject * {
    assist::core::Context * root = AssistPython::reinterpret_self<assist::core::Context>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    root->clear();

    return AssistPython::returnNone();
})


.add_args<assist::core::Context, std::string>("test_string", "Clear the graph",
[] (assist::core::Context * /*self*/, std::string & args) -> PyObject * {
    std::cout << "Arg : " << args << std::endl;
    return AssistPython::returnNone();
})


.add<assist::core::BaseNodeContext>("get_exported_inputs", "Returns all exported inputs",
[] (PyObject * self, PyObject * ,PyObject * /*kwds*/) -> PyObject * {
    assist::core::BaseNodeContext * root = AssistPython::reinterpret_self<assist::core::BaseNodeContext>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    auto connectables = core::makeFilterIterable<core::BaseConnectable>(root->getConnectable(), [](core::BaseConnectable* connectable) -> core::BaseConnectable* {
        if(connectable && connectable->isInputConnectable()) return connectable;
        return nullptr;
    });

    return AssistPython::makePyList(connectables.begin(), connectables.end());
    
})

.add<assist::core::BaseNodeContext>("get_exported_outputs", "Returns all exported inputs",
[] (PyObject * self, PyObject * ,PyObject * /*kwds*/) -> PyObject * {
    assist::core::BaseNodeContext * root = AssistPython::reinterpret_self<assist::core::BaseNodeContext>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    auto connectables = core::makeFilterIterable<core::BaseConnectable>(root->getConnectable(), [](core::BaseConnectable* connectable) -> core::BaseConnectable* {
        if(connectable && connectable->isOutputConnectable()) return connectable;
        return nullptr;
    });

    return AssistPython::makePyList(connectables.begin(), connectables.end());
    
})

;

}
