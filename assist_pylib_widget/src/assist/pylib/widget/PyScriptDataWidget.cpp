#include <assist/pylib/widget/PyScriptDataWidget.h>
#include <assist/core/visual/widget/WidgetFactory.h>

namespace assist::python {

int imageWidgets = visual::WidgetFactory::RegisterClass()
.add<core::DataNode<DataScript>, DataScriptWidget >()
        ;

}
