#include <ros2/python/module/sofa_commands.h>
#include <thread>
#include <QApplication>
#include <QMainWindow>
#include <ros2/python/components/PyTerminal.h>
#include <ros2/python/widget/WidgetTerminal.h>

//////////////////////////////////////////////////////
/////Evil hack to access private members            //
/////Redefine all the private members as public !!! //
//////////////////////////////////////////////////////
#define private public
#define protected public

#include <sofa/gui/BaseGUI.h>
#include <sofa/gui/GUIManager.h>

#undef protected
#undef private


namespace sofa {

namespace sofaterminal {

PyObject * sofa_gui(PyObject */*self*/, PyObject */*args*/) {
    sofa::simulation::Node::SPtr rootNode = SofaPython::getRootContext();

    if (sofa::gui::GUIManager::getGUI() == NULL) {
        sofa::gui::GUIManager::Init("runSofa","qglviewer");
        sofa::gui::GUIManager::createGUI(rootNode);
    }

    if (QMainWindow * mw = dynamic_cast<QMainWindow*>(sofa::gui::GUIManager::getGUI())) {
        static Data<DataTerminal> terminal;
        static QDockWidget * dock = NULL;

        if (dock == NULL) {
            dock = new QDockWidget(mw);
            dock->setWidget(new WidgetTerminal(dock,terminal));
        }

//        dock->setAttribute(Qt::WA_DeleteOnClose);
//        dock->setFloating(false);

        dock->show();
        mw->addDockWidget(Qt::BottomDockWidgetArea, dock);
        mw->resize(1024,800);

        mw->show();

        sofa::gui::GUIManager::SetScene(rootNode, "python", false);
        sofa::gui::GUIManager::MainLoop(rootNode,"python");
    } else return SofaPython::error("Error creating the gui this type is not handeled");

    return SofaPython::returnNone();
}

}

}
