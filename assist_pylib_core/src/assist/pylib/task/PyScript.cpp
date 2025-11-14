#include <assist/pylib/task/PyScript.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/ObjectFactory.h>

namespace assist::pylib {

int PyScriptClass = core::RegisterObject()
.add_task<PyScript>(R"(* `PyScript` is a dynamic execution node that runs a user-defined
                 Python function. The function’s source code is provided as a
                 string, and its signature is generated automatically from the
                 selected number of input and output pins.

               * Each input pin supplies a Python object to the function, and
                 each output pin receives the returned values. If the executed
                 function returns a tuple, its elements are distributed across the
                 output pins; otherwise, the output is written to the first pin.

               * The node recompiles the function automatically whenever the
                 function string or the pin configuration changes. Execution is
                 triggered whenever any connected input updates, allowing
                 seamless integration of Python logic into the Assist pipeline.)");

}
