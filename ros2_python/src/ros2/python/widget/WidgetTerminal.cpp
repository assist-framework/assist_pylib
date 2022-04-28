#include <ros2/python/widget/WidgetTerminal.h>
#include <sofa/gui/qt/GenericWidget.h>

namespace sofa {

namespace sofaterminal {

sofa::helper::Creator<
    sofa::gui::qt::DataWidgetFactory,
    GenericDataWidget< Data<DataTerminal > , WidgetTerminal >
> DWClass_graphUCConsole("Console",true);

}

}
