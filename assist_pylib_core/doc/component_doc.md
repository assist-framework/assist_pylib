\defgroup component_doc Component Documentation


\defgroup component_docTask Task
\ingroup component_doc


\defgroup component_docTaskassist assist
\ingroup component_docTask


\defgroup component_docTaskassistpylib assist::pylib
\ingroup component_docTaskassist


\defgroup component_docTaskassistpylibPyExecuteFile PyExecuteFile
\ingroup component_docTaskassistpylib
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
##Input Links: 
+ __file__ : Python File
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection


\defgroup component_docTaskassistpylibPyExecuteFunction PyExecuteFunction
\ingroup component_docTaskassistpylib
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


\defgroup component_docTaskassistpylibPyExecuteString PyExecuteString
\ingroup component_docTaskassistpylib
##Parameters: 
+ **name** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Name of the component
+ **printLog** (<em>bool</em>): <br>Print the log of the component on terminal
+ **script** (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): <br>Script data
##Input Signals: 
+ __signal__ : Signal To trigger
##Output Signals: 
+ __connection__ : Signal event called at connection
+ __disconnection__ : Signal event called at connection


\defgroup component_docTaskassistpylibPyRunFunction PyRunFunction
\ingroup component_docTaskassistpylib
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


