#include <ros2/python/components/PyKeyEvent.h>
#include <ros2/python/Ros2Python.h>
#include <sofa/core/ObjectFactory.h>
#include <sofa/simulation/AnimateEndEvent.h>

namespace sofa {

namespace sofaterminal {

int PyKeyEventClass = core::RegisterObject("PyKeyEvent")
.add<PyKeyEvent>();

}

}
