#include <ros2/python/qt/WidgetTerminal.h>
#include <ros2/flow/qt/DataWidgetFactory.h>

namespace ros2::python::qt {

int regWidgetsTerminal = flow::qt::DataWidgetFactory::RegisterClass()
.add<Data<DataTerminal> , WidgetTerminal >()
;

}
