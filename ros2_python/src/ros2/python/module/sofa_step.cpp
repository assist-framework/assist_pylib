#include <ros2/python/module/sofa_commands.h>
#include <sofa/gui/GUIManager.h>
#include <sofa/gui/BaseGUI.h>
#include <QMainWindow>
#include <sofa/simulation/VisualVisitor.h>
#include <sofa/helper/AdvancedTimer.h>

namespace sofa::sofaterminal {

PyObject * sofa_step(PyObject */*self*/, PyObject * args) {
    sofa::simulation::Node::SPtr rootNode = SofaPython::getRootContext();

    int step = 1;
    if (SofaPython::size(args)==1) {
        if (! SofaPython::getPy(step,args)) return SofaPython::error("The function requiers one argument (int) the number of steps");
    }

    for (int i=0;i<step;i++) {
        sofa::helper::AdvancedTimer::begin("Animate");
        sofa::simulation::getSimulation()->animate(rootNode.get());
        sofa::helper::AdvancedTimer::end("Animate");
    }

    return SofaPython::returnNone();
}

}
