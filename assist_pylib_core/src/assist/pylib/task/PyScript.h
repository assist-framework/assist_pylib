#pragma once

#include <assist/pylib/AssistPython.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/core/components/RTScheduler.h>
#include <sys/stat.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/type/FileName.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/pylib/task/PyFunctionPins.h>

namespace assist::pylib {

class PyScript : public assist::core::TaskNode {
public:

//    Signal d_signal;
    SignalIn<TaskEvent_Any> d_signal;
    Params<std::string> d_string;
    Params<unsigned> p_in_args;
    Params<unsigned> p_out_args;

    PyScript()
    : d_signal(initSignal(&d_signal,"signal","Execute on mofification of signal"))
    , d_string(initParams(&d_string,"function","Link to funciton"))
    , p_in_args(initParams(&p_in_args, (unsigned) 0, "input","number of input params"))
    , p_out_args(initParams(&p_out_args,(unsigned) 0, "ouput","types of output params")) {

        m_required_trigger = core::TaskRequirement_Connected::SPtr(new core::TaskRequirement_Connected({}));
//        m_inputs_trigger = core::TaskInput_OnModification::SPtr(new core::TaskInput_OnModification({}));

        installTask("PyScript", std::bind(&PyScript::execute,this,std::placeholders::_1))
        .addRequirements(m_required_trigger)
        .addInputs(core::TaskInput_OnSignal::create({&d_signal}));

        p_in_args.add_callback([this](){ update_input(); });
        p_out_args.add_callback([this](){ update_output(); });
        d_string.add_callback([this](){ update_command(); });

        m_input_names.reserve(512);
        m_output_names.reserve(512);
        m_diry_command = true;
    }

    void update_command() {
        m_diry_command = true;
    }

    void execute (core::TaskEvent* ) {
        if (!command_lookup()) return;

        auto & func = m_command;

        if (!func.isValid())  {
            update_command();
            if (!func.isValid())  return;
        }
        int nbArgs = func.getNbArguments();
        if (nbArgs!=-1 && nbArgs != (int) p_in_args.getValue()) {
            std::cerr << "Wrong number of arguments pythonfunc has = " << func.getNbArguments() << " and assist component has = " << getInputLinks().size() << std::endl;
            return;
        }

        PyObject * res = NULL;

        if (p_in_args.getValue()) {
            unsigned nargs = p_in_args.getValue();

            PyObject * tuple_args = PyTuple_New(nargs);
            for (unsigned i=0;i<nargs;i++) {
                if (!m_in_args[i]->isConnected()) {
                    std::cerr << "Cannot execute function, argument " << i << " is not connected " << std::endl;
                    return;
                }

                PyTuple_SetItem(tuple_args,i,m_in_args[i]->getPy());
            }

            res = func.execute(tuple_args);

            for (unsigned i=0;i<nargs;i++) {
                PyObject * argi = PyTuple_GetItem(tuple_args,i);
                if (argi) Py_DECREF(argi);
            }
            //            Py_DECREF(tuple_args);
        } else {
            res = func.execute();
        }

        if (res) {

            if (res == Py_None) {
                if (m_out_args.size() != 0)
                    std::cerr << "The python function has return NONE but the PyScript has "  << m_out_args.size() << " output arguments" << std::endl;
                return;
            }

            if (PyTuple_Check(res) == false) {
                if (m_out_args.size() != 1) {
                    std::cerr << "The python function has return ONE argument but the PyScript has "  << m_out_args.size() << " output arguments" << std::endl;
                    return;
                }

                core::BaseDataLinkOut * arg_res = m_out_args[0];
                if (!arg_res->hasOutput())
                {
                    std::cerr << "The output is not connected" << std::endl;
                    return;
                }

                m_out_args[0]->writePy(res);
            } else {
                if (Py_SIZE(res) != (long int) m_out_args.size()) {
                    std::cerr << "The python function has return " << Py_SIZE(res) << " arguments but the PyScript has "  << m_out_args.size() << " output arguments" << std::endl;
                    Py_DECREF(res);
                    return;
                }
                for (unsigned i=0;i<m_out_args.size();i++) {
                    if (!m_out_args[i]->isConnected()) {
                        std::cerr << "The output is not connected" << std::endl;
                        Py_DECREF(res);
                        return;
                    }
                }

                std::string parse;
                for (unsigned i=0;i<m_out_args.size();i++) {
                    parse += 'O';
                }

                std::vector<PyObject*> res_args;
                res_args.resize(m_out_args.size(),NULL);

                bool parsing = false;
                if (m_out_args.size()==1)
                    parsing = PyArg_ParseTuple(res, parse.c_str(), &res_args[0]);
                else if (m_out_args.size()==2)
                    parsing = PyArg_ParseTuple(res, parse.c_str(), &res_args[0], &res_args[1]);
                else if (m_out_args.size()==3)
                    parsing = PyArg_ParseTuple(res, parse.c_str(), &res_args[0], &res_args[1], &res_args[2]);
                else if (m_out_args.size()==4)
                    parsing = PyArg_ParseTuple(res, parse.c_str(), &res_args[0], &res_args[1], &res_args[2], &res_args[3]);
                else if (m_out_args.size()==5)
                    parsing = PyArg_ParseTuple(res, parse.c_str(), &res_args[0], &res_args[1], &res_args[2], &res_args[3], &res_args[4]);
                else if (m_out_args.size()==6)
                    parsing = PyArg_ParseTuple(res, parse.c_str(), &res_args[0], &res_args[1], &res_args[2], &res_args[3], &res_args[4], &res_args[5]);
                else {
                    std::cerr << "Cannot parse return argument with string " << parse << std::endl;
                    parsing = false;
                }

                if (parsing) {
                    for (unsigned i=0;i<res_args.size();i++) {
                        m_out_args[i]->writePy(res_args[i]);
                        Py_DECREF(res_args[i]);
                    }
                } else {
                    std::cerr << "Cannot parse out arguments" << std::endl;
                }
            }

            Py_DECREF(res);
        } else {
            PyErr_Print();
        }
    }

    inline void update_input() {
        if (m_in_args.size()==p_in_args.getValue()) {
            return;
        } else if (m_in_args.size()>p_in_args.getValue()) {
            for (unsigned i=p_in_args.getValue();i<m_in_args.size();i++) {
                if (m_in_args[i]) {
                    // m_inputs_trigger->notify_deleted(m_in_args[i]);
                    // m_required_trigger->notify_deleted(m_in_args[i]);
                    delete m_in_args[i];
                }
            }
            m_in_args.resize(p_in_args.getValue());
        } else {
            unsigned i=m_in_args.size();
            m_in_args.resize(p_in_args.getValue());
            m_input_names.resize(m_in_args.size());

            for (;i<m_in_args.size();i++) {
                m_input_names[i] = std::string(1, 'a' + i);
                m_in_args[i] = new PyConvLinkIn(m_input_names[i].c_str(),"TPython Type converter",this);

//                m_inputs_trigger->addInput(m_in_args[i]);
                m_required_trigger->addLink(m_in_args[i]);
            }
        }

        update_command();
    }


//    inline core::BaseDataLinkOut * createLinkOut(unsigned i) {
//        std::string args_name("out_");
//        args_name+=std::to_string(i);
//        core::BaseObjectDescription args;
//        args.className=decodeClassName(p_out_args.getValue().getTypes()[i]);
//        args.templateName=decodeTemplateName(p_out_args.getValue().getTypes()[i]);

//        return assist::core::LinkFactory::create_link_out(&args,args_name,
//                                                          p_out_args.getValue().getTypes()[i],this);
//    }

    inline void update_output() {
        if (m_out_args.size()==p_out_args.getValue()) {
            return;
        } else if (m_out_args.size()>p_out_args.getValue()) {
            for (unsigned i=p_out_args.getValue();i<m_out_args.size();i++) {
                if (m_out_args[i]) {
                    delete m_out_args[i];
                }
            }
            m_out_args.resize(p_out_args.getValue());
        } else {
            unsigned i=m_out_args.size();
            m_out_args.resize(p_out_args.getValue());

            m_output_names.resize(m_out_args.size());
            for (;i<m_out_args.size();i++) {
                m_output_names[i] = std::string("out_") + std::to_string(i);
                m_out_args[i] = new PyConvLinkOut(m_output_names[i].c_str(),"TPython Type converter",this);

            }
        }

        update_command();
    }


    std::string getHeader() const {
        std::ostringstream oss;
        oss << "def " << this->getName() << "(";

        int nargs = p_in_args.getValue();
        for (int i = 0; i < nargs; ++i) {
            if (i > 0) oss << ",";
            // Sécuriser au-delà de 26 arguments : a..z, puis a1, b1, etc.
            if (i < 26)
                oss << static_cast<char>('a' + i);
            else
                oss << static_cast<char>('a' + (i % 26)) << (i / 26);
        }

        oss << "):";
        return oss.str();
    }

private:
    std::vector<std::string> m_input_names;
    std::vector<std::string> m_output_names;
    std::vector<PyConvLinkIn*> m_in_args;
    std::vector<PyConvLinkOut*> m_out_args;
//    core::TaskInput_OnModification::SPtr m_inputs_trigger;
    core::TaskRequirement_Connected::SPtr m_required_trigger;

    pylib::ModuleCommand m_command;
    bool m_diry_command;

    bool command_lookup() {
        if (!m_diry_command) return true;

        if (d_string.getValue().empty()) {
            m_command.invalidate();
            return false;
        }

        std::string script = getHeader() + "\n";
        std::stringstream ss(d_string.getValue());
        std::string to;

        while(std::getline(ss,to,'\n')){
            script += '\t' + to + "\n";
        }

        std::cout << script << std::endl;
        assist::pylib::AssistPython::executeCommand(script);

        m_command = AssistPython::getPyFunction(this->getName(),"__main__");

        if (!m_command.isValid()) {
            std::cerr << "Function is not valid or does not exists" << std::endl;
            return false;
        }

        m_diry_command = false;
        return true;
    }

};

}
