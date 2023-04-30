#include <assist/pylib/data/DataPyFunction.h>
#include <assist/core/ObjectFactory.h>

namespace assist::python {

int DataPyFunctionClass = core::RegisterObject("DataPyFunction")
.add<core::DataNode<DataPyFunction> >();


}

