# dsl_python

## Overview

`dsl_python` provides Python scripting support inside ASSIST documents.

Unlike Tree-sitter based DSLs, `dsl_python` does not define its own grammar.

The content of the section is directly forwarded to the Python interpreter after preprocessing.

Its purpose is to allow users to execute Python code while accessing the current ASSIST execution context.

---

# Architecture

The execution workflow is:

```
Python section content
        |
        v
Indentation normalization
        |
        v
Python interpreter
        |
        v
Python execution with ASSIST arguments
```

The Python interpreter is responsible for parsing and executing the script.

The ASSIST DSL layer only prepares the execution environment and provides the contextual arguments.

---

# No Tree-sitter grammar

`dsl_python` does not provide a Tree-sitter grammar.

The section content is considered as raw Python source code.

The parser registration associates the `"python"` DSL identifier with the Python execution backend.

---

# Python sections

Python code is embedded using a section declaration:

```
@python:

print("Hello from ASSIST")
```

The section content is extracted and executed as a Python script.

---

# Indentation handling

Since Python sections are embedded inside ASSIST documents, their indentation may come from the surrounding document structure.

Before execution, the common indentation is removed.

Example:

```
Group:
    @python:

        print("Inside group")
        ctx.createNode()
```

The executed Python code becomes:

```
print("Inside group")
ctx.createNode()
```

The indentation reference is determined from the first non-empty line of the script.

This allows Python scripts to be written naturally inside nested ASSIST structures.

---

# Execution arguments

The Python script receives execution arguments through the predefined variable `__args__`.

The current ASSIST context is provided as the first argument:

```
ctx = __args__[0]
```

The script can then use this context to interact with the ASSIST model.

Example:

```
ctx = __args__[0]

print(ctx)
```

---

# Context resolution

The value provided in `__args__[0]` depends on where the Python section is declared.

## Root level script

For a Python section located at the document root:

```
@python:

ctx = __args__[0]
```

the context corresponds to the ASSIST root context.

---

## Nested script

For a Python section inside a group or block:

```
MyGroup: Group    
    @python [
        ctx = __args__[0]
    ]
```

the context corresponds to the current local group 'MyGroup'.

This allows the same Python code to operate on different parts of an ASSIST model depending on where it is inserted.

---

# Interaction with ASSIST

The execution context passed through `__args__` allows Python scripts to:

- access the current ASSIST hierarchy,
- create or modify elements,
- query existing objects,
- interact with ASSIST runtime features.

The Python interpreter itself remains independent from ASSIST; the integration is performed through the provided arguments.


