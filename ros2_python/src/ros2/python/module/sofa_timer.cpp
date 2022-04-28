#include <ros2/python/module/sofa_commands.h>
#include <ros2/python/binding/TimerBinding.h>

namespace sofa::sofaterminal {

PyObject* sofa_timer(PyObject */*self*/, PyObject */*args*/) {
    static binding::TimerBinding::SPtr timer = NULL;
    if (timer == NULL) timer=core::objectmodel::New<binding::TimerBinding>();
    return SofaPython::createPyObject(timer);
}

}
