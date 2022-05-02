#include <ros2/python/qt/WidgetScript.h>
#include <ros2/flow/qt/DataWidgetFactory.h>

namespace ros2::python::qt {

int regWidgetsScript = flow::qt::DataWidgetFactory::RegisterClass()
.add<Data<DataScript > , WidgetScript >()
;

}
