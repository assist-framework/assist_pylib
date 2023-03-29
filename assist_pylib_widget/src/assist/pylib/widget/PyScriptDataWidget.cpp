#include <assist/pylib/widget/PyScriptDataWidget.h>
#include <assist/core/visual/WidgetFactory.h>

namespace assist::pylib {

int imageWidgets = core::visual::WidgetFactory::RegisterClass()
.add<core::DataNode<DataScript>, DataScriptWidget >()
        ;

}
