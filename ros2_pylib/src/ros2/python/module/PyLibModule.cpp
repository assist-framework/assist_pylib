#include <ros2/python/module/PyLibModule.h>
#include <ros2/flow/Context.h>
#include <ros2/flow/helper/PluginRepository.h>
//#include <ros2/flow/helper/XmlLoader.h>
#include <ros2/flow/helper/Scheduler.h>
#include <thread>

namespace ros2::python {

PyObject * PyLibModule::ros2_root(PyObject */*self*/, PyObject */*args*/) {
    ros2::flow::Context * root = ros2::flow::Context::getRootContext();
    if (root == NULL) return Ros2Python::returnError("Error the context is not initialized");

    return Ros2Python::makePyPtr(root);
}

PyObject * PyLibModule::ros2_load_plugin(PyObject */*self*/, PyObject * args) {
    auto pargs = Ros2Python::parseArguments<std::string>(args);
    if (! pargs->isValid()) return Ros2Python::returnError(pargs->error());

    std::string filename = *pargs->get<0>();

    ros2::flow::helper::PluginRepository::load_plugin(filename);
    return Ros2Python::returnNone();
}

PyObject * PyLibModule::ros2_load_gl(PyObject */*self*/, PyObject * args) {
    auto pargs = Ros2Python::parseArguments<bool>(args);
    if (! pargs->isValid()) return Ros2Python::returnError(pargs->error());

    bool val = *pargs->get<0>();

    ros2::flow::helper::PluginRepository::load_gl_plugins(val);
    return Ros2Python::returnNone();
}

PyObject * PyLibModule::ros2_load_qt(PyObject */*self*/, PyObject * args) {
    auto pargs = Ros2Python::parseArguments<bool>(args);
    bool val = *pargs->get<0>();

    ros2::flow::helper::PluginRepository::load_qt_plugins(val);
    return Ros2Python::returnNone();
}

//PyObject * ros2_load_scene(PyObject */*self*/, PyObject * args) {
//    ros2::flow::Context * root = ros2::flow::Context::getRootContext();
//    if (root == NULL) return Ros2Python::returnError("Error the context is not initialized");

//    std::string filename;
//    if (!Ros2Python::getPy(filename,args)) {
//        return Ros2Python::returnError("The function needs one argument (string)");
//    }

//    ros2::flow::helper::XmlLoader::loadXML(filename,root);

//    return Ros2Python::createPyObject(root);
//}


PyObject * PyLibModule::ros2_list_plugins(PyObject */*self*/, PyObject */*args*/)  {
    std::set<std::string> plugins;
    ros2::flow::helper::PluginRepository::getLoadedPlugins(plugins);

    std::cout << "Loaded plugins are :" << std::endl;
    for (auto it=plugins.cbegin();it!=plugins.cend();it++) {
        std::cout << "  - " << (*it) << std::endl;
    }

    return Ros2Python::returnNone();
}


PyObject * PyLibModule::ros2_start(PyObject */*self*/, PyObject */*args*/)  {
    std::cout << "Starting scheduler in python..."  << std::endl;
    new std::thread([=]() {
        ros2::flow::helper::Scheduler::start();
    });
    return Ros2Python::returnNone();
}

}
