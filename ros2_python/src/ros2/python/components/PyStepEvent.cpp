#include <ros2/python/components/PyStepEvent.h>
#include <ros2/python/Ros2Python.h>
#include <sofa/core/ObjectFactory.h>
#include <sofa/simulation/AnimateEndEvent.h>

namespace sofa::sofaterminal {

int PyStepEventClass = core::RegisterObject("PyStepEvent")
.add<PyStepEvent>();

}
