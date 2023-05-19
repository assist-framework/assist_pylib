#include <assist/pylib/widget/PyFunctionWidget.h>
#include <assist/core/visual/widget/WidgetFactory.h>

namespace assist::python {

int PyFunctionWidgetClass = visual::WidgetFactory::RegisterClass()
.add_widget<DataPyFunction, PyFunctionWidget >()
.add_widget<PyFunctionArgument, PyArgumentWidget >()
;

}
