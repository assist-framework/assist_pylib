# Assist Python Library

Assist Python Library exposes C++ components and data to Python while keeping them in the normal ASSIST graph and scheduler.

## Modules

- **`assist_pylib`** provides the Python module and binding infrastructure.
- **`assist_pylib_core`** binds the core graph, data and component APIs.
- **`assist_pylib_ast`** exposes persistent graph structures to Python.
- **`assist_pylib_ts`** connects Python workflows to Tree-sitter-based source tooling.

Use the core binding for ordinary scripting and add the specialised modules only when persistence or source parsing is required.
