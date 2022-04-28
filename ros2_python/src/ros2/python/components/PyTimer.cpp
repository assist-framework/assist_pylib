#include <ros2/python/components/PyTimer.h>
#include <ros2/python/Ros2Python.h>
#include <sofa/core/ObjectFactory.h>
#include <sofa/simulation/AnimateEndEvent.h>

namespace sofa::sofaterminal {

int PyTimerClass = core::RegisterObject("PyTimer")
.add<PyTimer>();

}