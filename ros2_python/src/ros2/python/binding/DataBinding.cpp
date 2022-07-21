#include <ros2/flow/Context.h>
#include <ros2/python/Ros2Python.h>
#include <ros2/flow/components/RTScheduler.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::python::binding {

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
