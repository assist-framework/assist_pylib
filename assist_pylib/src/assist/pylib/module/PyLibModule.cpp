#include <assist/pylib/module/PyLibModule.h>
#include <assist/core/Context.h>
#include <assist/core/helper/PluginRepository.h>
//#include <assist/core/helper/XmlLoader.h>
#include <assist/core/helper/Scheduler.h>
#include <thread>

namespace assist::python {

PyObject * PyLibModule::assist_root(PyObject */*self*/, PyObject */*args*/) {
    assist::core::Context * root = assist::core::Context::getRootContext();
    if (root == NULL) return AssistPython::returnError("Error the context is not initialized");

    return AssistPython::makePyPtr(root);
}

PyObject * PyLibModule::assist_load_plugin(PyObject */*self*/, PyObject * args) {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string filename = *pargs->get<0>();

    assist::core::helper::PluginRepository::load_plugin(filename);
    return AssistPython::returnNone();
}

//PyObject * PyLibModule::assist_load_gl(PyObject */*self*/, PyObject * args) {
//    auto pargs = AssistPython::parseArguments<bool>(args);
//    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());
//
//    bool val = *pargs->get<0>();
//
//    assist::core::helper::PluginRepository::load_gl_plugins(val);
//    return AssistPython::returnNone();
//}
//
//PyObject * PyLibModule::assist_load_qt(PyObject */*self*/, PyObject * args) {
//    auto pargs = AssistPython::parseArguments<bool>(args);
//    bool val = *pargs->get<0>();
//
//    assist::core::helper::PluginRepository::load_qt_plugins(val);
//    return AssistPython::returnNone();
//}

//PyObject * assist_load_scene(PyObject */*self*/, PyObject * args) {
//    assist::core::Context * root = assist::core::Context::getRootContext();
//    if (root == NULL) return AssistPython::returnError("Error the context is not initialized");

//    std::string filename;
//    if (!AssistPython::getPy(filename,args)) {
//        return AssistPython::returnError("The function needs one argument (string)");
//    }

//    assist::core::helper::XmlLoader::loadXML(filename,root);

//    return AssistPython::createPyObject(root);
//}


PyObject * PyLibModule::assist_list_plugins(PyObject */*self*/, PyObject */*args*/)  {
    std::set<std::string> plugins;
    assist::core::helper::PluginRepository::getLoadedPlugins(plugins);

    std::cout << "Loaded plugins are :" << std::endl;
    for (auto it=plugins.cbegin();it!=plugins.cend();it++) {
        std::cout << "  - " << (*it) << std::endl;
    }

    return AssistPython::returnNone();
}


PyObject * PyLibModule::assist_start(PyObject */*self*/, PyObject */*args*/)  {
//    std::cout << "Starting scheduler in python..."  << std::endl;
    new std::thread([=]() {
        assist::core::helper::Scheduler::start();
    });
    return AssistPython::returnNone();
}

}
