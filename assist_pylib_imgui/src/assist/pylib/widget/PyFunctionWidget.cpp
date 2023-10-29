#include <assist/pylib/widget/PyFunctionWidget.h>
#include <assist/visual/widget/WidgetFactory.h>

namespace assist::python {

int PyFunctionWidgetClass = visual::WidgetFactory::RegisterClass()
.add_widget<DataPyFunction, PyFunctionWidget >()
;

}
