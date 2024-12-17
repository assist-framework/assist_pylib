\defgroup -Task Task
\defgroup -Task-assist assist
\ingroup -Task
\defgroup -Task-assist-pylib pylib
\ingroup -Task-assist
\defgroup -Task-assist-pylib-PyExecuteFile PyExecuteFile
\ingroup -Task-assist-pylib
##Description
Simple component embedding a DataTerminal. All commands are redirected to python interpretor
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __file__ : Python File
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-pylib-PyExecuteFunction PyExecuteFunction
\ingroup -Task-assist-pylib
##Description
Component to load a python file in the python interpretor
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
+ **function** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Link to funciton
+ **input** (<em>unsigned int</em>): <br>number of input params
+ **ouput** (<em>unsigned int</em>): <br>types of output params
##Input Signals: 
+ __signal__ : Execute on mofification of signal
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-pylib-PyExecuteString PyExecuteString
\ingroup -Task-assist-pylib
##Description
Simple component embedding a DataTerminal. All commands are redirected to python interpretor
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
+ **script** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Script data
##Input Signals: 
+ __signal__ : Signal To trigger
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

\defgroup -Task-assist-pylib-PyRunFunction PyRunFunction
\ingroup -Task-assist-pylib
##Description
Component to load a python file in the python interpretor
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
+ **function** (<em>assist::pylib::DataPyFunction</em>): <br>Link to funciton
+ **input** (<em>unsigned int</em>): <br>number of input params
+ **ouput** (<em>unsigned int</em>): <br>types of output params
##Input Signals: 
+ __signal__ : Execute on mofification of signal
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection

