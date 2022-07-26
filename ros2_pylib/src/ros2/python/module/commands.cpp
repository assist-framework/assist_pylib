#include <ros2/python/module/commands.h>
#include <ros2/flow/Context.h>
#include <ros2/flow/helper/PluginRepository.h>
//#include <ros2/flow/helper/XmlLoader.h>

namespace ros2::python {

PyObject * ros2_root(PyObject */*self*/, PyObject */*args*/) {
    ros2::flow::Context * root = ros2::flow::Context::getRootContext();
    if (root == NULL) return Ros2Python::error("Error the context is not initialized");

    return Ros2Python::createPyObject(root);
}

PyObject * ros2_load_plugin(PyObject */*self*/, PyObject * args) {
    std::string filename;
    if (!Ros2Python::getPy(filename,args)) {
        return Ros2Python::error("The function needs one argument (string)");
    }

    ros2::flow::helper::PluginRepository::load_plugin(filename);
    return Ros2Python::returnNone();
}

PyObject * ros2_load_gl(PyObject */*self*/, PyObject * args) {
    bool val;
    if (!Ros2Python::getPy(val,args)) {
        return Ros2Python::error("The function needs one argument (bool)");
    }
    ros2::flow::helper::PluginRepository::load_gl_plugins(val);
    return Ros2Python::returnNone();
}

PyObject * ros2_load_qt(PyObject */*self*/, PyObject * args) {
    bool val;
    if (!Ros2Python::getPy(val,args)) {
        return Ros2Python::error("The function needs one argument (bool)");
    }
    ros2::flow::helper::PluginRepository::load_qt_plugins(val);
    return Ros2Python::returnNone();
}

//PyObject * ros2_load_scene(PyObject */*self*/, PyObject * args) {
//    ros2::flow::Context * root = ros2::flow::Context::getRootContext();
//    if (root == NULL) return Ros2Python::error("Error the context is not initialized");

//    std::string filename;
//    if (!Ros2Python::getPy(filename,args)) {
//        return Ros2Python::error("The function needs one argument (string)");
//    }

//    ros2::flow::helper::XmlLoader::loadXML(filename,root);

//    return Ros2Python::createPyObject(root);
//}


}
