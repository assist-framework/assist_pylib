#include <assist/pylib/task/PyExecuteFile.h>
#include <assist/core/ObjectFactory.h>

namespace assist::pylib {

int PyExecuteFileClass = assist::core::RegisterObject("Simple component embedding a DataTerminal. All commands are redirected to python interpretor")
.add_task<PyExecuteFile>(R"md(
# PyExecuteFile

The **PyExecuteFile** component allows you to execute a Python script directly from a file.
It integrates with the Assist runtime and provides a convenient way to run custom Python code dynamically.

---

## 🧩 Overview

`PyExecuteFile` is a task node derived from `assist::core::TaskNode`.
When the `filename` parameter is modified, the component automatically:

1. Reads the specified Python file.
2. Loads its contents into memory.
3. Executes it using the embedded Python interpreter (`AssistPython`).

This allows seamless integration of Python logic inside Assist-based workflows.

---

## ⚙️ Parameters

| Name | Type | Description |
|------|------|-------------|
| **filename** | `core::Filename` | Path to the Python file to execute. |

The label **"Python File"** (set in `_init("filename", "Python File")`) is displayed in the UI so that users can easily identify that this field expects a Python script path.

---

## 🚀 Execution Flow

1. When a new file is assigned to `filename`, the component opens and reads the file content.
2. If the file is valid and non-empty, its content is passed to `AssistPython::executeCommand()`.
3. The Python code is then executed inside the embedded interpreter environment.

Any console output or errors from the script will appear in the Assist logs.

---

## 🧠 Example Usage

1. Create a simple Python file, e.g. `hello.py`:

   ```python
   print("Hello from Assist Python!")```


In Assist, assign this file path to the Python File parameter of the PyExecuteFile node.

Upon update, the Python script will automatically be executed.

📄 Notes

If the provided file path is empty or invalid, an error message is displayed in the console.

Empty scripts are ignored to avoid unnecessary execution.

This component is designed for lightweight script execution and quick integration of Python logic.

)md");

}
