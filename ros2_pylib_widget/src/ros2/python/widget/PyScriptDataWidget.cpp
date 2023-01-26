#include <ros2/python/widget/PyScriptDataWidget.h>
#include <ros2/flow/visual/WidgetFactory.h>

namespace ros2::python {

int imageWidgets = flow::visual::WidgetFactory::RegisterClass()
.add<flow::DataNode<DataScript>, DataScriptWidget >()
        ;

}
