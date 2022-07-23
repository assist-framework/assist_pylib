#include <ros2/flow/Context.h>
#include <ros2/python/Ros2Python.h>
#include <ros2/flow/components/RTScheduler.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::python::binding {

int bind_data = Ros2Python::RegisterCommand()
.add<ros2::flow::BaseData>("print", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    ros2::flow::BaseData * data = Ros2Python::dynamic_py_cast<ros2::flow::BaseData>(self);
    std::cout << data->getValueString() << std::endl;
    return Ros2Python::returnNone();
})
.add<ros2::flow::BaseData>("connectTo", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
/*    std::string object_path;
    if (! Ros2Python::getFromKwd(object_path,"object",kwds))
        return Ros2Python::error("the function takes two keywords (object=string, data=string)");

    flow::BaseObject * object = flow::Context::getRootContext()->findObject(object_path);
    if (object == NULL)
        return Ros2Python::error(std::string("cannot find object with name ") + object_path);

    std::string data_path;
    if (! Ros2Python::getFromKwd(data_path,"object",kwds))
        return Ros2Python::error("the function takes two keywords (object=string, data=string)");

    flow::BaseData * data_dst = object->findData(data_path);
    if (data_dst == NULL)
        return Ros2Python::error(std::string ("rhe object ") + object_path + std::string(" has no data named ") + data_path);*/

    ros2::flow::BaseData * data_src = Ros2Python::dynamic_py_cast<ros2::flow::BaseData>(self);
    if (data_src == NULL) return Ros2Python::error("Error the self data used is not valid");

//    data_src->addOutput(data_dst);

    ros2::flow::BaseData * data_dst = Ros2Python::getPyObject<ros2::flow::BaseData>(args);

//    PyWrapper::SPtr base_data_dst;
    if (data_dst == NULL)
        return Ros2Python::error("the function requiers one parameter (BaseData)");

//    ros2::flow::BaseData * data_dst = Ros2Python::dynamic_py_cast<ros2::flow::BaseData>(args);
//    if (data_dst == NULL) return Ros2Python::error("Error the data used as parameter is not valid");

    data_src->addOutput(data_dst);

    return Ros2Python::returnNone();
});


struct RegisterDataCommand {

    template<class T>
    RegisterDataCommand & add() {
        Ros2Python::RegisterCommand()
        .add<ros2::flow::Data<T> >("getValue", "Get an object from the graph",
        [] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
            ros2::flow::Data<T> * data = Ros2Python::dynamic_py_cast<ros2::flow::Data<T> >(self);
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
            ros2::flow::Data<std::vector<T> > * data = Ros2Python::dynamic_py_cast<ros2::flow::Data<std::vector<T> > >(self);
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
