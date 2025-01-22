#pragma once

#include <assist/pylib/AssistPython.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/components/RTScheduler.h>

namespace assist::pylib {

template<>
inline PyObject * AssistPythonModule::AssistPythonType::makePy<long>(const long & v)
{
    return Py_BuildValue("i",v);
}

}
