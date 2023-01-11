#include <ros2/python/task/PyExecute.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::python {

int PyExecuteClass = ros2::flow::RegisterObject("Simple component embedding a DataTerminal. All commands are redirected to python interpretor")
.add<PyExecute>();

}
