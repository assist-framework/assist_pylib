#include <ros2/python/widget/WidgetScript.h>
#include <sofa/gui/qt/GenericWidget.h>

namespace sofa {

namespace sofaterminal {

sofa::helper::Creator<
    sofa::gui::qt::DataWidgetFactory,
    GenericDataWidget< Data<DataScript> , WidgetScript >
> DWClass_graphUCScript("Script",true);

}

}
