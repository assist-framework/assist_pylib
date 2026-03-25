<p>This page is generated automatically.</p><p>Here you can find all the components listed in the factory for the plugin <strong>assist_pylib_core</strong>.</p>

 + \ref ComponentassistpylibPyExecuteFile

 + \ref ComponentassistpylibPyExecuteFunction

 + \ref ComponentassistpylibPyScript


\defgroup Component Component


\defgroup Componentassist assist
\ingroup Component


\defgroup Componentassistpylib assist::pylib
\ingroup Componentassist


\defgroup ComponentassistpylibPyExecuteFile PyExecuteFile
\ingroup Componentassistpylib
<h2>Description:</h2>
<p>PyExecuteFile executes a Python script whenever the filename parameter is updated. The node reads the specified file and runs its content using the embedded AssistPython interpreter. This allows integrating external Python scripts directly into an Assist workflow.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>filename</strong> (<em>assist::core::Filename</em>): Python File</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>filename</b> : Python File</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistpylibPyExecuteFunction PyExecuteFunction
\ingroup Componentassistpylib
<h2>Description:</h2>
<p>Component to load a python file in the python interpretor</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>function</strong> (<em>assist::pylib::DataPyFunction</em>): Reference to Python function to execute</li><li><strong>input</strong> (<em>unsigned int</em>): Number of input parameters</li><li><strong>output</strong> (<em>unsigned int</em>): Number of output parameters</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: PyExecuteFunction calls a Python function exposed through AssistPython. The node dynamically creates input and output pins based on the configured argument counts. When triggered, it forwards the inputs to the Python function and converts the returned values to the output pins.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnAnySignal</em>: {<strong>Input signal executing on OnAnySignal</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>function</b> : Reference to Python function to execute</li>
<li><b>input</b> : Number of input parameters</li>
<li><b>output</b> : Number of output parameters</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistpylibPyScript PyScript
\ingroup Componentassistpylib
<h2>Description:</h2>
<p>* `PyScript` is a dynamic execution node that runs a user-defined
                 Python function. The function's source code is provided as a
                 string, and its signature is generated automatically from the
                 selected number of input and output pins.

               * Each input pin supplies a Python object to the function, and
                 each output pin receives the returned values. If the executed
                 function returns a tuple, its elements are distributed across the
                 output pins; otherwise, the output is written to the first pin.

               * The node recompiles the function automatically whenever the
                 function string or the pin configuration changes. Execution is
                 triggered whenever any connected input updates, allowing
                 seamless integration of Python logic into the Assist pipeline.</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>function</strong> (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): Python function string</li><li><strong>input</strong> (<em>unsigned int</em>): Number of input arguments</li><li><strong>output</strong> (<em>unsigned int</em>): Number of output arguments</li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Tasks</strong></summary>
<div style='margin-left: 1em'>
<ul><li> <strong></strong>: PyScript executes a user-defined Python function using dynamically created input and output pins. The function body is provided as a string, and the node automatically builds the function signature based on the selected number of inputs and outputs. When triggered, it executes the Python code and forwards the results through the output pins.<ul><li><strong>Requirements:</strong><ul><li><em>TaskRequirement_Connected</em>: {<strong>[]</strong>}</li></ul></li></ul><ul><li><strong>Input:</strong><ul><li><em>TaskInput_OnAnySignal</em>: {<strong>Input signal executing on OnAnySignal</strong>}</li></ul></li></ul></li></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>function</b> : Python function string</li>
<li><b>input</b> : Number of input arguments</li>
<li><b>output</b> : Number of output arguments</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


