#include <ros2/python/module/sofa_commands.h>
#include <SofaSimulationGraph/DAGSimulation.h>
#include <SofaSimulationCommon/init.h>
//#include <SofaCommon/initSofaCommon.h>
//#include <SofaGeneral/initSofaGeneral.h>
#include <SofaBase/initSofaBase.h>

namespace sofa {

namespace sofaterminal {

PyObject * sofa_open(PyObject */*self*/, PyObject *args) {
    std::string filename;
    if (!SofaPython::getPy(filename,args)) return SofaPython::error("Error the function takes one argument (filename)");

    sofa::simulation::Simulation * simu = sofa::simulation::getSimulation();

    sofa::simulation::Node::SPtr root = simu->load(filename);
    if (root == NULL) return SofaPython::error("Cannot create root");

    SofaPython::getRootContext() = root;
    simu->init(root.get());
    return SofaPython::createPyObject(root);
}

}

}
