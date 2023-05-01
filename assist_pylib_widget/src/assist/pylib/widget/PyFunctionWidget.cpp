#include <assist/pylib/widget/PyFunctionWidget.h>
#include <assist/core/visual/widget/WidgetFactory.h>

namespace assist::python {

int PyFunctionWidgetClass = visual::WidgetFactory::RegisterClass()
//.add<core::DataNode<DataPyFunction>, PyFunctionWidget >()
.add<core::Params<DataPyFunction>, PyFunctionWidget >()
.add<core::Params<PyFunctionArgument>, PyArgumentWidget >()
;

}
