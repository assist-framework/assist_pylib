#pragma once

#include <assist/pylib/AssistPython.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/pylib/task/PyFunctionPins.h>

namespace assist::pylib {

class PyScript : public assist::core::SimpleTaskNode
               , public core::TaskRequirement_Connected
               , public core::TaskInput_OnAnySignal {
public:
    static const char* getDescription() {
        return R"(* `PyScript` is a dynamic execution node that runs a user-defined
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
                 seamless integration of Python logic into the Assist pipeline.)";
    }

    Params<std::string> d_string;
    Params<unsigned> p_in_args;
    Params<unsigned> p_out_args;

    PyScript()
        : TaskInput_OnAnySignal("signal","Signal running the task")
        , d_string(_init("function","Python function string"))
        , p_in_args(_init(0u,"input","Number of input arguments"))
        , p_out_args(_init(0u,"output","Number of output arguments"))
    {
        //        m_required_trigger = core::TaskRequirement_Connected::SPtr(new core::TaskRequirement_Connected({}));
        //        m_task.addRequirementsConnected(m_required_trigger);

        // callbacks dynamiques
        p_in_args.add_callback([this](){ update_inputs(p_in_args.getValue()); });
        p_out_args.add_callback([this](){ update_outputs(p_out_args.getValue()); });
        d_string.add_callback([this](){
            // std::cout << "CHANGE FUNCTION : " << d_string.getValue() << std::endl;
            m_diry_command = true;
        });

        m_input_names.reserve(512);
        m_output_names.reserve(512);
        m_diry_command = true;
    }

    void init() override {
        // std::cout << "INIT " << d_string.getValue() << std::endl;
    }

    void on_any_signal() override {
        // Lookup command if dirty
        if (!command_lookup()) return;
        auto &func = m_command;
        if (!func.isValid()) return;

        int nbArgs = func.getNbArguments();
        if (nbArgs != -1 && nbArgs != (int)p_in_args.getValue()) {
            std::cerr << "Wrong number of arguments" << std::endl;
            return;
        }

        PyObject* res = nullptr;
        unsigned nargs = p_in_args.getValue();
        if (nargs) {
            PyObject* tuple_args = PyTuple_New(nargs);
            for (unsigned i = 0; i < nargs; ++i) {
                if (!m_in_args[i]->isConnected()) {
                    std::cerr << "Input " << i << " not connected" << std::endl;
                    return;
                }
                PyTuple_SetItem(tuple_args,i,m_in_args[i]->getPy());
            }
            res = func.execute(tuple_args);
            Py_DECREF(tuple_args);
        } else {
            res = func.execute();
        }

        handle_result(res);
    }


    std::string getHeader() const {
        std::ostringstream oss;
        oss << "def " << getName() << "(";
        int nargs = p_in_args.getValue();
        for (int i=0;i<nargs;i++) {
            if (i>0) oss << ",";
            if (i<26) oss << static_cast<char>('a'+i);
            else oss << static_cast<char>('a'+(i%26)) << (i/26);
        }
        oss << "):";
        return oss.str();
    }

    const char* getHelp() const override {
        return "PyScript executes a user-defined Python function using dynamically created "
               "input and output pins. The function body is provided as a string, and the node "
               "automatically builds the function signature based on the selected number of "
               "inputs and outputs. When triggered, it executes the Python code and forwards "
               "the results through the output pins.";
    }

private:
    std::vector<std::string> m_input_names;
    std::vector<std::string> m_output_names;
    //    core::TaskRequirement_Connected::SPtr m_required_trigger;

    pylib::ModuleCommand m_command;
    bool m_diry_command;

    std::vector<PyConvLinkIn*> m_in_args;
    std::vector<PyConvLinkOut*> m_out_args;

    void handle_result(PyObject* res) {
        if (!res) { PyErr_Print(); return; }
        if (res == Py_None) return;

        if (!PyTuple_Check(res)) {
            if (!m_out_args.empty()) m_out_args[0]->writePy(res);
            Py_DECREF(res);
            return;
        }

        if (Py_SIZE(res) != (long)m_out_args.size()) { Py_DECREF(res); return; }

        std::vector<PyObject*> res_args(m_out_args.size(),nullptr);
        std::string parse(m_out_args.size(),'O');
        if (!PyArg_ParseTuple(res,parse.c_str(),&res_args[0])) { Py_DECREF(res); return; }

        for (unsigned i=0;i<res_args.size();i++) {
            m_out_args[i]->writePy(res_args[i]);
            Py_DECREF(res_args[i]);
        }
        Py_DECREF(res);
    }

    bool command_lookup() {
        if (!m_diry_command) return true;
        if (d_string.getValue().empty()) { m_command.invalidate(); return false; }

        std::string script = getHeader() + "\n";
        // std::cout << "LOOKUP " << d_string.getValue() << std::endl;
        std::stringstream ss(d_string.getValue());
        std::string line;
        while (std::getline(ss,line,'\n')) script += "\t" + line + "\n";

        AssistPython::executeCommand(script);
        m_command = AssistPython::getPyFunction(getName(),"__main__");
        if (!m_command.isValid()) {
            std::cerr << "Function not valid or does not exist" << std::endl;
            return false;
        }

        m_diry_command = false;
        return true;
    }

    void update_inputs(unsigned n) {
        if (m_in_args.size() == n) return;

        if (m_in_args.size() > n) {
            for (unsigned i = n; i < m_in_args.size(); ++i) {
                unregisterInputLink(m_in_args[i]);
                // delLink(m_out_args[i]);
                // delRequirementsConnected(m_in_args[i]);
                delete m_in_args[i];
            }
            m_in_args.resize(n);
        } else {
            unsigned start = m_in_args.size();
            m_in_args.resize(n);
            m_input_names.resize(n);
            for (unsigned i = start; i < n; ++i) {
                m_input_names[i] = std::string(1,'a'+i);
                m_in_args[i] = new PyConvLinkIn(m_input_names[i].c_str(),
                                                "Python input pin",
                                                this);
                // addLink(m_in_args[i]);
                registerInputLink(m_in_args[i]);
                addRequirementsConnected({m_in_args[i]});
            }
        }
    }

    void update_outputs(unsigned n) {
        if (m_out_args.size() == n) return;

        if (m_out_args.size() > n) {
            for (unsigned i = n; i < m_out_args.size(); ++i) {
                // delLink(m_out_args[i]);
                unregisterOutputLink(m_out_args[i]);
                // delRequirementsConnected({m_out_args[i]});
                delete m_out_args[i];
            }
            m_out_args.resize(n);
        } else {
            unsigned start = m_out_args.size();
            m_out_args.resize(n);
            m_output_names.resize(n);
            for (unsigned i = start; i < n; ++i) {
                m_output_names[i] = "out_" + std::to_string(i);
                m_out_args[i] = new PyConvLinkOut(m_output_names[i].c_str(),
                                                  "Python output pin",
                                                  this);
                // addLink(m_out_args[i]);
                registerOutputLink(m_out_args[i]);
                addRequirementsConnected({m_out_args[i]});
            }
        }
    }
};

} // namespace assist::pylib
