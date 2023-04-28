#include <assist/pylib/task/TextFileToScript.h>
#include <assist/core/ObjectFactory.h>

namespace assist::python {

int TextFileToScriptClass = assist::core::RegisterObject("Simple component embedding a DataTerminal. All commands are redirected to python interpretor")
.add<TextFileToScript>();

}
