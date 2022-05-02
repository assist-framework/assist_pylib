#include <ros2/python/components/PyScript.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::python {

int PyScriptClass = ros2::flow::RegisterObject("Simple component embedding a DataTerminal. All commands are redirected to python interpretor")
.add<PyScript>();

}
