# ASSIST Python graph API

The Python API builds and operates the same graph as the AST and graphical editors. Load the required plugins first, obtain the application context, create named components, configure their textual parameters, connect public pins, then initialize the completed graph.

```python
import libassist_pylib as assist
import pylib_core

assist.load_plugin("assist_topology")
graph = pylib_core.get_context()
points = graph.create_node("PointTopology", "points")
mapping = graph.create_node("DistancePointMapping", "samples", spacing="0.03")
graph.connect("samples", "input", "points", "elmts")
graph.initialize()
```

`create_node(class_name, name, **parameters)` and `create_data(...)` use factory class and template names. `node.set(name, text)` changes a parameter, `node.describe()` returns its name/class/help, and `node.list_pins()` or `node.get_pin(name)` inspect its interface. `graph.connect(destination, input, source, output)` validates both endpoints and supports data links, exported decorator pins, signals, and data-triggered tasks.

SOFA-backed scenes additionally load `assist_constraintgeometry_sofa_pylib`. `graph.connect_sofa(root, destination, input, sofa_path, field)` resolves a SOFA object without exposing an unsafe temporary wrapper to Python. For example:

```python
graph.connect_sofa("SofaRoot0", "Points", "positions",
                   "@./body/mstate", "position")
```

Plugin bindings add domain operations to nodes: collision algorithms provide `detect()` and `pairs_snapshot()`; constraint containers provide `build()`; and `SchurComplementAssembly` provides `assemble_compliance(dt)`, `compliance_snapshot()`, and `jacobian_snapshot(state)`.

The editable reference scene is `dev/simulation/assist_constraintgeometry/scene/Armadillo.py`. It exercises SOFA mapping notification, `AnySignalSequencer`, collision, quad normals, unilateral constraints, Jacobian propagation, and compliance on CPU. `--cuda` selects the CUDA mechanical state, FEM force field, and sparse solver.
