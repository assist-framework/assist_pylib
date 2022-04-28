#include <ros2/python/module/sofa_commands.h>
#include <SofaBaseUtils/RequiredPlugin.h>

namespace sofa {

namespace sofaterminal {

PyObject * sofa_load(PyObject */*self*/, PyObject * args) {
    sofa::simulation::Node::SPtr rootNode = SofaPython::getRootContext();

    std::string pluginName;
    if (! SofaPython::getPy(pluginName,args)) {
        PyErr_SetString(PyExc_RuntimeError, "Error the commands takes one argument (string) which is the plugin name");
        return NULL;
    }

    std::vector<std::string> pluglist;
    pluglist.push_back(pluginName);

    sofa::component::misc::RequiredPlugin::SPtr plug = core::objectmodel::New<sofa::component::misc::RequiredPlugin>();
    plug->d_pluginName.setValue(pluglist);

    if (! plug->loadPlugin()) return NULL;

    return SofaPython::returnNone();
}

}

}
