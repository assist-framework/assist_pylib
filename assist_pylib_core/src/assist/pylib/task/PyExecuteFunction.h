#pragma once

#include <assist/pylib/AssistPython.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/core/components/RTScheduler.h>
#include <sys/stat.h>
#include <assist/core/type/FileName.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/pylib/task/PyFunctionPins.h>

namespace assist::pylib {

/**
 * @brief Executes a Python function defined in AssistPython, with dynamically configurable inputs and outputs.
 *
 * This node allows binding to a Python function (module + function name)
 * and invoking it when triggered by any signal. Input and output argument
 * counts can be configured dynamically, and values are passed through PyConvLinkIn/Out.
 */
class PyExecuteFunction : public assist::core::SimpleTaskNode
                        , public core::TaskRequirement_Connected
                        , public core::TaskInput_OnAnySignal {
public:
    static const char* getDescription() {
        return "Component to load a python file in the python interpretor";
    }
    // Parameters
    Params<DataPyFunction> d_function;
    Params<unsigned> p_in_args;
    Params<unsigned> p_out_args;

    // Internal Python-conversion data links
    std::vector<std::string> m_input_names;
    std::vector<std::string> m_output_names;
    std::vector<PyConvLinkIn*> m_in_args;
    std::vector<PyConvLinkOut*> m_out_args;

    // --- CONSTRUCTOR ---
    PyExecuteFunction()
    : core::TaskInput_OnAnySignal("signal","Signal running the task")
    , d_function(_init("function", "Reference to Python function to execute"))
    , p_in_args(_init((unsigned)0, "input", "Number of input parameters"))
    , p_out_args(_init((unsigned)0, "output", "Number of output parameters"))
    {
        p_in_args.add_callback([this]() { update_input(); });
        p_out_args.add_callback([this]() { update_output(); });

        m_input_names.reserve(512);
        m_output_names.reserve(512);
    }

    void on_any_signal() override {
        auto func = AssistPython::getPyFunction(
            d_function.getValue().getFunctionName().c_str(),
            d_function.getValue().getModule().c_str()
        );

        if (!func.isValid())  {
            std::cerr << "Function is not valid or does not exist" << std::endl;
            return;
        }

        int nbArgs = func.getNbArguments();
        if (nbArgs != -1 && nbArgs != static_cast<int>(p_in_args.getValue())) {
            std::cerr << "Wrong number of arguments: Python function has "
                      << func.getNbArguments()
                      << ", component has " << m_in_args.size() << std::endl;
            return;
        }

        PyObject* res = nullptr;

        if (p_in_args.getValue()) {
            unsigned nargs = p_in_args.getValue();
            PyObject* tuple_args = PyTuple_New(nargs);
            for (unsigned i = 0; i < nargs; ++i)
                PyTuple_SetItem(tuple_args, i, m_in_args[i]->getPy());

            res = func.execute(tuple_args);

            for (unsigned i = 0; i < nargs; ++i) {
                PyObject* argi = PyTuple_GetItem(tuple_args, i);
                if (argi) Py_DECREF(argi);
            }
        } else {
            res = func.execute();
        }

        if (!res) {
            PyErr_Print();
            return;
        }

        if (res == Py_None) {
            if (!m_out_args.empty())
                std::cerr << "Python function returned None, but outputs are expected" << std::endl;
            Py_DECREF(res);
            return;
        }

        if (!PyTuple_Check(res)) {
            if (m_out_args.size() != 1) {
                std::cerr << "Python function returned a single value, "
                          << "but " << m_out_args.size() << " outputs are defined" << std::endl;
                Py_DECREF(res);
                return;
            }
            m_out_args[0]->writePy(res);
        } else {
            if (Py_SIZE(res) != static_cast<long>(m_out_args.size())) {
                std::cerr << "Mismatch between returned tuple size (" << Py_SIZE(res)
                          << ") and output count (" << m_out_args.size() << ")" << std::endl;
                Py_DECREF(res);
                return;
            }

            std::vector<PyObject*> res_args(m_out_args.size(), nullptr);
            std::string parse(m_out_args.size(), 'O');

            bool parsing = false;
            switch (m_out_args.size()) {
                case 1: parsing = PyArg_ParseTuple(res, parse.c_str(), &res_args[0]); break;
                case 2: parsing = PyArg_ParseTuple(res, parse.c_str(), &res_args[0], &res_args[1]); break;
                case 3: parsing = PyArg_ParseTuple(res, parse.c_str(), &res_args[0], &res_args[1], &res_args[2]); break;
                case 4: parsing = PyArg_ParseTuple(res, parse.c_str(), &res_args[0], &res_args[1], &res_args[2], &res_args[3]); break;
                case 5: parsing = PyArg_ParseTuple(res, parse.c_str(), &res_args[0], &res_args[1], &res_args[2], &res_args[3], &res_args[4]); break;
                case 6: parsing = PyArg_ParseTuple(res, parse.c_str(), &res_args[0], &res_args[1], &res_args[2], &res_args[3], &res_args[4], &res_args[5]); break;
                default: std::cerr << "Cannot parse return arguments with tuple size " << m_out_args.size() << std::endl; break;
            }

            if (parsing) {
                for (unsigned i = 0; i < res_args.size(); ++i) {
                    m_out_args[i]->writePy(res_args[i]);
                    Py_DECREF(res_args[i]);
                }
            } else {
                std::cerr << "Failed to parse Python return values" << std::endl;
            }
        }

        Py_DECREF(res);
    }

    const char* getHelp() const override {
        return "PyExecuteFunction calls a Python function exposed through AssistPython. "
               "The node dynamically creates input and output pins based on the configured "
               "argument counts. When triggered, it forwards the inputs to the Python "
               "function and converts the returned values to the output pins.";
    }

private:
    // unchanged helper methods
    inline void update_input() {
        if (m_in_args.size() == p_in_args.getValue())
            return;

        if (m_in_args.size() > p_in_args.getValue()) {
            for (unsigned i = p_in_args.getValue(); i < m_in_args.size(); ++i) {
                unregisterInputLink(m_in_args[i]);
                // delLink(m_in_args[i]);
                delete m_in_args[i];
            }
            m_in_args.resize(p_in_args.getValue());
        } else {
            unsigned i = m_in_args.size();
            m_in_args.resize(p_in_args.getValue());
            m_input_names.resize(m_in_args.size());
            for (; i < m_in_args.size(); ++i) {
                m_input_names[i] = std::string(1, 'a' + i);
                m_in_args[i] = new PyConvLinkIn(
                    m_input_names[i].c_str(),
                    "Python input type converter",
                    this
                );
                addRequirementsConnected({m_in_args[i]});
                registerInputLink(m_in_args[i]);
                // addLink(m_in_args[i]);
            }
        }
    }

    inline void update_output() {
        if (m_out_args.size() == p_out_args.getValue())
            return;

        if (m_out_args.size() > p_out_args.getValue()) {
            for (unsigned i = p_out_args.getValue(); i < m_out_args.size(); ++i) {
                unregisterOutputLink(m_out_args[i]);
                // delLink(m_out_args[i]);
                delete m_out_args[i];
            }
            m_out_args.resize(p_out_args.getValue());
        } else {
            unsigned i = m_out_args.size();
            m_out_args.resize(p_out_args.getValue());
            m_output_names.resize(m_out_args.size());
            for (; i < m_out_args.size(); ++i) {
                m_output_names[i] = "out_" + std::to_string(i);
                m_out_args[i] = new PyConvLinkOut(
                    m_output_names[i].c_str(),
                    "Python output type converter",
                    this
                );
                addRequirementsConnected({m_out_args[i]});
                registerOutputLink(m_out_args[i]);
                // addLink(m_out_args[i]);
            }
        }
    }
};

} // namespace assist::pylib
