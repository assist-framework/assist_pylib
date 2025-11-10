#pragma once

#include <assist/pylib/AssistPython.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/pylib/task/PyFunctionPins.h>

namespace assist::pylib {

class PyScript : public assist::core::TaskNode {
public:
    Params<std::string> d_string;
    Params<unsigned> p_in_args;
    Params<unsigned> p_out_args;

    class Task_PyScript : public core::LocalTask<PyScript>
                        , public core::TaskRequirement<core::TaskRequirement_Connected>
                        , public core::TaskInput<TaskInput_OnAnySignal> {
    public:
        Task_PyScript(const core::BaseInitTask &init)
        : LocalTaskType(init)
        {}

        void on_signal() override {
            execute();
        }

        void update_inputs(unsigned n) {
            if (m_in_args.size() == n) return;

            if (m_in_args.size() > n) {
                for (unsigned i = n; i < m_in_args.size(); ++i) {
                    delLink(m_out_args[i]);
                    delete m_in_args[i];
                }
                m_in_args.resize(n);
            } else {
                unsigned start = m_in_args.size();
                m_in_args.resize(n);
                m_owner->m_input_names.resize(n);
                for (unsigned i = start; i < n; ++i) {
                    m_owner->m_input_names[i] = std::string(1,'a'+i);
                    m_in_args[i] = new PyConvLinkIn(m_owner->m_input_names[i].c_str(),
                                                    "Python input pin",
                                                    m_owner);
                    addLink(m_in_args[i]);
                }
            }
        }

        void update_outputs(unsigned n) {
            if (m_out_args.size() == n) return;

            if (m_out_args.size() > n) {
                for (unsigned i = n; i < m_out_args.size(); ++i) {
                    delLink(m_out_args[i]);
                    delete m_out_args[i];
                }
                m_out_args.resize(n);
            } else {
                unsigned start = m_out_args.size();
                m_out_args.resize(n);
                m_owner->m_output_names.resize(n);
                for (unsigned i = start; i < n; ++i) {
                    m_owner->m_output_names[i] = "out_" + std::to_string(i);
                    m_out_args[i] = new PyConvLinkOut(m_owner->m_output_names[i].c_str(),
                                                      "Python output pin",
                                                      m_owner);
                    addLink(m_out_args[i]);
                }
            }
        }

        void execute() {
            if (!m_owner) return;

            // Lookup command if dirty
            if (!m_owner->command_lookup()) return;
            auto &func = m_owner->m_command;
            if (!func.isValid()) return;

            int nbArgs = func.getNbArguments();
            if (nbArgs != -1 && nbArgs != (int)m_owner->p_in_args.getValue()) {
                std::cerr << "Wrong number of arguments" << std::endl;
                return;
            }

            PyObject* res = nullptr;
            unsigned nargs = m_owner->p_in_args.getValue();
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

    private:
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
    };

    Task_PyScript m_task;

    PyScript()
        : d_string(initParams(&d_string,"function","Python function string"))
        , p_in_args(initParams(&p_in_args,0u,"input","Number of input arguments"))
        , p_out_args(initParams(&p_out_args,0u,"output","Number of output arguments"))
        , m_task(_init("Execute","Execute Python script on any input change"))
    {
//        m_required_trigger = core::TaskRequirement_Connected::SPtr(new core::TaskRequirement_Connected({}));
//        m_task.addRequirementsConnected(m_required_trigger);

        // callbacks dynamiques
        p_in_args.add_callback([this](){ m_task.update_inputs(p_in_args.getValue()); });
        p_out_args.add_callback([this](){ m_task.update_outputs(p_out_args.getValue()); });
        d_string.add_callback([this](){ m_diry_command = true; });

        m_input_names.reserve(512);
        m_output_names.reserve(512);
        m_diry_command = true;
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

    const char * getHelp() const override {
        return R"md(
### PyScript
Executes a Python function using dynamically created input/output pins.
The task triggers automatically whenever any input changes.
No signals or HAL inputs are required.
)md";
    }

private:
    std::vector<std::string> m_input_names;
    std::vector<std::string> m_output_names;
//    core::TaskRequirement_Connected::SPtr m_required_trigger;

    pylib::ModuleCommand m_command;
    bool m_diry_command;

    bool command_lookup() {
        if (!m_diry_command) return true;
        if (d_string.getValue().empty()) { m_command.invalidate(); return false; }

        std::string script = getHeader() + "\n";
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


};

} // namespace assist::pylib
