#include <assist/core/model/Context.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/model/BaseLinks.h>
#include <assist/core/model/links/Signals.h>
#include <assist/core/model/nodes/BaseNodeContext.h>
#include <assist/core/model/links/ProxyLink.h>

namespace assist::pylib::binding {

static core::BaseConnectable *find_endpoint(core::BaseNode *node,const std::string &name) {
    if(!node)return nullptr;
    for(auto *endpoint:node->getConnectable())if(endpoint && name==endpoint->getName())return endpoint;
    if(auto *context=dynamic_cast<core::BaseNodeContext*>(node)) {
        for(auto *endpoint:context->inputProxies())if(endpoint && name==endpoint->getName())return endpoint->getConnectable();
        for(auto *endpoint:context->outputProxies())if(endpoint && name==endpoint->getName())return endpoint->getConnectable();
    }
    return nullptr;
}

static bool connect_endpoints(core::BaseConnectable *destination,core::BaseConnectable *source,std::string &message) {
    std::stringstream error;
    if(auto *sourceData=dynamic_cast<core::BaseDataSignal*>(source)) {
        if(auto *input=dynamic_cast<core::TaskInput_BaseConnectable*>(destination)) {
            if(!sourceData->canConnect(input,&error)){message=error.str();return false;} sourceData->connect(input);return true;
        }
        if(auto *input=dynamic_cast<core::BaseDataLinkIn*>(destination)) {
            if(!input->canConnect(sourceData,&error)){message=error.str();return false;} input->connect(sourceData);return true;
        }
        if(auto *output=dynamic_cast<core::BaseDataLinkOut*>(destination)) {
            if(!output->canConnect(sourceData,&error)){message=error.str();return false;} output->connect(sourceData);return true;
        }
        if(auto *input=dynamic_cast<core::BaseDataListInput*>(destination)) {
            if(!input->canConnect(sourceData,&error)){message=error.str();return false;} input->connect(sourceData);return true;
        }
        if(auto *input=dynamic_cast<core::BaseDataSignal*>(destination)) {
            if(!input->canConnect(sourceData,&error)){message=error.str();return false;} input->connect(sourceData);return true;
        }
    }
    if(auto *signal=dynamic_cast<core::BaseSignalOut*>(source))if(auto *input=dynamic_cast<core::TaskInput_BaseConnectable*>(destination)) {
        if(!signal->canConnect(input,&error)){message=error.str();return false;} signal->connect(input);return true;
    }
    message="Endpoints are not a compatible data or signal pair";return false;
}

int bind_rootNode = AssistPython::RegisterPyBinding()
.add<assist::core::RootContext>("initialize", "Initialize every node in the current graph after construction and connection.",
[] (PyObject *self,PyObject *,PyObject *) -> PyObject * {
    auto *context=AssistPython::reinterpret_self<assist::core::RootContext>(self);
    if(!context)return AssistPython::returnError("Root context is not initialized");
    try {context->initContext();return AssistPython::returnNone();}
    catch(const std::exception &error){return AssistPython::returnError(error.what());}
})
.add<assist::core::RootContext>("connect", "connect(destination_path, destination_pin, source_path, source_pin): connect graph endpoints without converting backend objects to Python.",
[] (PyObject *self,PyObject *args,PyObject *) -> PyObject * {
    auto parsed=AssistPython::parseArguments<std::string,std::string,std::string,std::string>(args);
    if(!parsed->isValid())return AssistPython::returnError(parsed->error());
    auto *context=AssistPython::reinterpret_self<assist::core::RootContext>(self);
    if(!context)return AssistPython::returnError("Root context is not initialized");
    auto *destinationNode=context->getNode(*parsed->get<0>());
    auto *sourceNode=context->getNode(*parsed->get<2>());
    if(!destinationNode)return AssistPython::returnError("Unknown destination node: "+*parsed->get<0>());
    if(!sourceNode)return AssistPython::returnError("Unknown source node: "+*parsed->get<2>());
    auto *destination=find_endpoint(destinationNode,*parsed->get<1>());
    auto *source=find_endpoint(sourceNode,*parsed->get<3>());
    if(!destination)return AssistPython::returnError("Unknown destination pin: "+*parsed->get<1>());
    if(!source)return AssistPython::returnError("Unknown source pin: "+*parsed->get<3>());
    std::string message;
    if(!connect_endpoints(destination,source,message))return AssistPython::returnError(message);
    return AssistPython::returnNone();
})
.add<assist::core::RootContext>("get_node", "Get a node from the context by path",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string * objectPath = pargs->get<0>();

    assist::core::RootContext * root = AssistPython::reinterpret_self<assist::core::RootContext>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    assist::core::BaseNode * task = root->getNode(*objectPath);
    if (! task)
        return AssistPython::returnError(std::string("ERROR the object ") + *objectPath + std::string(" does not exist"));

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
            return AssistPython::returnError(std::string("ERROR the object ") + *objectPath + std::string(" does not exist"));

        return AssistPython::makePyPtr(task);
    })
.add<assist::core::RootContext>("create_data", "Create a new data node in the context",
[] (PyObject * self, PyObject * args,PyObject * kwds) -> PyObject * {
    assist::core::RootContext * root = AssistPython::reinterpret_self<assist::core::RootContext>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    if(PyTuple_Size(args)<1 || PyTuple_Size(args)>2)return AssistPython::returnError("create_data(class_name[, name], **parameters)");
    const char *class_text=PyUnicode_AsUTF8(PyTuple_GetItem(args,0));
    if(!class_text)return nullptr;
    std::string cn(class_text);

    core::BaseObjectDescription arg;
    arg.className = cn;

    std::map<std::string,std::string> py_args;
    if(PyTuple_Size(args)==2) {
        const char *name=PyUnicode_AsUTF8(PyTuple_GetItem(args,1));
        if(!name)return nullptr;
        py_args["name"]=name;
    }

    if (kwds != NULL && Py_SIZE(kwds)>0) {
        PyObject *PyKey, *PyValue;
        Py_ssize_t PyPos = 0;

        while (PyDict_Next(kwds, &PyPos, &PyKey, &PyValue)) {
            const char *key_text = PyUnicode_AsUTF8(PyKey);
            if (!key_text) return nullptr;
            std::string key(key_text);

            if (key=="name" || key=="template") {
                const char *value_text=PyUnicode_AsUTF8(PyValue);
                if(!value_text)return AssistPython::returnError(key+" must be a string");
                if(key=="template")arg.templateName=value_text;
                else py_args[key]=value_text;
                continue;
            }

            std::string parse_string ;
            if (! AssistPythonType::getPy(parse_string,PyValue)) continue;

            if (key=="template") arg.templateName = parse_string;
            else py_args[key] = parse_string;
        }
    }

    auto obj = core::ObjectFactoryBase::create(&arg);
    auto data = std::dynamic_pointer_cast<core::BaseDataNode>(obj);
    if (! data) {
        return AssistPython::returnError(std::string("ERROR the object ") + arg.className + std::string(" is not in the factory"));
    }

    root->moveNode(obj);
    for (auto it=py_args.cbegin();it!=py_args.cend();it++) {
        if (it->first=="name") { obj->setName(it->second); continue; }
        auto p = obj->getParam(it->first);
        if (p != NULL) p->setValueString(it->second.c_str());
    }

    return AssistPython::makePyPtr(data.get());
})

.add<assist::core::RootContext>("create_node", "Create a new node in the context",
[] (PyObject * self, PyObject * args,PyObject * kwds) -> PyObject * {
    assist::core::RootContext * root = AssistPython::reinterpret_self<assist::core::RootContext>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    if(PyTuple_Size(args)<1 || PyTuple_Size(args)>2)return AssistPython::returnError("create_node(class_name[, name], **parameters)");
    const char *class_text=PyUnicode_AsUTF8(PyTuple_GetItem(args,0));
    if(!class_text)return nullptr;
    std::string cn(class_text);

    core::BaseObjectDescription arg;
    arg.className = cn;

    std::map<std::string,std::string> py_args;
    if(PyTuple_Size(args)==2) {
        const char *name=PyUnicode_AsUTF8(PyTuple_GetItem(args,1));
        if(!name)return nullptr;
        py_args["name"]=name;
    }

    if (kwds != NULL && Py_SIZE(kwds)>0) {
        PyObject *PyKey, *PyValue;
        Py_ssize_t PyPos = 0;
        while (PyDict_Next(kwds, &PyPos, &PyKey, &PyValue)) {
            const char *key_text = PyUnicode_AsUTF8(PyKey);
            if (!key_text) return nullptr;
            std::string key(key_text);

            if (key=="name" || key=="template") {
                const char *value_text=PyUnicode_AsUTF8(PyValue);
                if(!value_text)return AssistPython::returnError(key+" must be a string");
                if(key=="template")arg.templateName=value_text;
                else py_args[key]=value_text;
                continue;
            }

            std::string parse_string ;
            if (! AssistPythonType::getPy(parse_string,PyValue)) continue;

            if (key=="template") arg.templateName = parse_string;
            else py_args[key] = parse_string;
        }
    }

    auto obj = core::ObjectFactoryBase::create(&arg);
    if (! obj) {
        return AssistPython::returnError(std::string("ERROR the object ") + arg.className + std::string(" is not in the factory"));
    }

    root->moveNode(obj);
    for (auto it=py_args.cbegin();it!=py_args.cend();it++) {
        if (it->first=="name") { obj->setName(it->second); continue; }
        auto p = obj->getParam(it->first);
        if (p != NULL) p->setValueString(it->second.c_str());
    }

    return AssistPython::makePyPtr(obj.get());
})

.add<assist::core::RootContext>("delete_node", "delete_node(path_or_node): detach a node from the graph.",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    assist::core::RootContext * root = AssistPython::reinterpret_self<assist::core::RootContext>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    core::BaseNode * node = NULL;

    auto pargs_name = AssistPython::parseArguments<std::string>(args);
    if (pargs_name->isValid()) {
        std::string name = *pargs_name->get<0>();
        node = core::RootContext::getRootContext()->getNode(name);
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

.add<assist::core::RootContext>("list_nodes", "Return the immediate child nodes as a Python list.",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    assist::core::RootContext * root = AssistPython::reinterpret_self<assist::core::RootContext>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    auto nodes = root->getNodes();
    return AssistPython::makePyList(nodes.begin(), nodes.end());
})

.add<assist::core::RootContext>("clear", "Clear the graph",
[] (PyObject * self, PyObject * ,PyObject * /*kwds*/) -> PyObject * {
    assist::core::RootContext * root = AssistPython::reinterpret_self<assist::core::RootContext>(self);
    if (root == NULL) return AssistPython::returnError("Error the root context is not initialized");

    root->clear();

    return AssistPython::returnNone();
})


.add_args<assist::core::RootContext, std::string>("test_string", "Clear the graph",
[] (assist::core::RootContext * /*self*/, std::string & args) -> PyObject * {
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

.add<assist::core::BaseNodeContext>("get_exported_outputs", "Return the exported output pins of this context.",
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
