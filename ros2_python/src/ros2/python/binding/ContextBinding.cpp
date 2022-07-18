#include <ros2/flow/Context.h>
#include <ros2/python/Ros2Python.h>
#include <ros2/flow/components/RTScheduler.h>

namespace ros2::python::binding {

int bind_rootNode = Ros2Python::RegisterCommand()
.add<ros2::flow::Context>("getObject", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    std::string objectPath;
    if (! Ros2Python::getPy(objectPath,args)) return Ros2Python::error("the function takes one argument (string)");

    ros2::flow::Context * root = Ros2Python::reinterpret_self<ros2::flow::Context>(self);
    if (root == NULL) return Ros2Python::error("Error the root context is not initialized");

    ros2::flow::BaseObject * obj = root->getObject(objectPath);

    if (obj == NULL) return Ros2Python::error(std::string("ERROR the object ") + objectPath + std::string(" does not exists"));
    return Ros2Python::createPyObject(obj);
})
.add<ros2::flow::Context>("addObject", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    ros2::flow::Context * root = Ros2Python::reinterpret_self<ros2::flow::Context>(self);
    if (root == NULL) return Ros2Python::error("Error the root context is not initialized");

    std::string objectType;
    std::string templateType;
    if (! Ros2Python::getPy(objectType,templateType,args)) return Ros2Python::error("the function takes one argument (string)");

    flow::BaseObjectDescription arg;
    arg.className = objectType;
    arg.templateName = templateType;
    ros2::flow::BaseObject * obj = root->createObject(&arg);

    if (obj == NULL) return Ros2Python::error(std::string("ERROR the object ") + objectType + std::string(" is not in the factory"));
    return Ros2Python::createPyObject(obj);
})
;

int bind_object = Ros2Python::RegisterCommand()
.add<ros2::flow::BaseObject>("getData", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    std::string dataPath;
    if (! Ros2Python::getPy(dataPath,args)) return Ros2Python::error("the function takes one argument (string)");

    ros2::flow::BaseObject * object = Ros2Python::reinterpret_self<ros2::flow::BaseObject>(self);

    ros2::flow::BaseData * data = object->findData(dataPath);

    if (data == NULL)
        return Ros2Python::error(std::string("ERROR the object ") + object->getName() + std::string(" does not have data name") + dataPath);

    return Ros2Python::createPyObject(data);
});

int bind_data = Ros2Python::RegisterCommand()
.add<ros2::flow::BaseData>("print", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    ros2::flow::BaseData * data = Ros2Python::reinterpret_self<ros2::flow::BaseData>(self);
    std::cout << data->getValueString() << std::endl;
    return Ros2Python::returnNone();
});


struct RegisterDataCommand {

    template<class T>
    RegisterDataCommand & add() {
        Ros2Python::RegisterCommand()
        .add<ros2::flow::Data<T> >("getValue", "Get an object from the graph",
        [] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
            ros2::flow::Data<T> * data = Ros2Python::reinterpret_self<ros2::flow::Data<T> >(self);
            return Ros2Python::makePy(data->getValue());
        });

        return *this;
    }

    operator int() { return 0; }
};

int bind_dataTyped = RegisterDataCommand()
.add<int>()
.add<double>()
.add<unsigned>()
.add<std::string>()
.add<Vec6d>()
.add<Vec6f>()
.add<Vec3d>()
.add<Rigid3dTypes>()
.add<Rigid3fTypes>()
;


struct RegisterDataVecCommand {

    template<class T>
    RegisterDataVecCommand & add() {
        Ros2Python::RegisterCommand()
        .add<ros2::flow::Data<std::vector<T> > >("getValue", "Get an object from the graph",
        [] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
            ros2::flow::Data<std::vector<T> > * data = Ros2Python::reinterpret_self<ros2::flow::Data<std::vector<T> > >(self);
            return Ros2Python::vecToNumPy_Cpy(data->getValue().size(), data->getValue().data());
        });

        return *this;
    }

    operator int() { return 0; }
};

int bind_dataVecTyped = RegisterDataVecCommand()
.add<Rigid3dTypes>()
.add<Rigid3fTypes>()
;

}
