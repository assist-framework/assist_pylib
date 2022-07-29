#include <ros2/python/module/commands.h>
#include <ros2/flow/Context.h>
#include <ros2/flow/helper/PluginRepository.h>
//#include <ros2/flow/helper/XmlLoader.h>
#include <ros2/flow/helper/Scheduler.h>

namespace ros2::python {

PyObject * ros2_root(PyObject */*self*/, PyObject */*args*/) {
    ros2::flow::Context * root = ros2::flow::Context::getRootContext();
    if (root == NULL) return Ros2Python::returnError("Error the context is not initialized");

    return Ros2Python::createPyObject(root);
}

PyObject * ros2_load_plugin(PyObject */*self*/, PyObject * args) {
    PyArgument arg_parsed;
    if (! Ros2Python::parseArguments(args,arg_parsed))
        return Ros2Python::returnError("The function needs one argument (string)");

    char * filename;
    if (!arg_parsed.getPy<std::string>(&filename)) {
        return Ros2Python::returnError("The function needs one argument (string)");
    }

    ros2::flow::helper::PluginRepository::load_plugin(filename);

    return Ros2Python::returnNone();
}

PyObject * ros2_load_gl(PyObject */*self*/, PyObject * args) {
    PyArgument arg_parsed;
    if (! Ros2Python::parseArguments(args,arg_parsed))
        return Ros2Python::returnError("The function needs one argument (bool)");

    bool val;
    if (!arg_parsed.getPy<bool>(&val)) {
        return Ros2Python::returnError("The function needs one argument (bool)");
    }

    ros2::flow::helper::PluginRepository::load_gl_plugins(val);

    return Ros2Python::returnNone();
}

PyObject * ros2_load_qt(PyObject */*self*/, PyObject * args) {
    PyArgument arg_parsed;
    if (! Ros2Python::parseArguments(args,arg_parsed))
        return Ros2Python::returnError("The function needs one argument (bool)");

    bool val;
    if (!arg_parsed.getPy<bool>(&val)) {
        return Ros2Python::returnError("The function needs one argument (bool)");
    }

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


PyObject * ros2_list_plugins(PyObject */*self*/, PyObject */*args*/)  {
    std::set<std::string> plugins;
    ros2::flow::helper::PluginRepository::getLoadedPlugins(plugins);

    std::cout << "Loaded plugins are :" << std::endl;
    for (auto it=plugins.cbegin();it!=plugins.cend();it++) {
        std::cout << "  - " << (*it) << std::endl;
    }

    return Ros2Python::returnNone();
}


PyObject * ros2_start(PyObject */*self*/, PyObject */*args*/)  {
    std::cout << "Starting scheduler..."  << std::endl;
    new std::thread([=]() {
        ros2::flow::helper::Scheduler::start();
    });
    return Ros2Python::returnNone();
}

}
