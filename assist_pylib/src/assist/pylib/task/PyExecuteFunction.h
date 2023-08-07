#pragma once

#include <assist/pylib/AssistPython.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/helper/FileRepository.h>
#include <sys/stat.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/type/FileName.h>
#include <assist/core/model/TaskPolicy.h>
//#include <assist/core/DataFactory.h>
#include <assist/core/factory/LinkFactory.h>
//#include <assist/core/TaskFactory.h>

namespace assist::python {

class PyFunctionArgument {
public:

    friend std::istream& operator >> ( std::istream& in, PyFunctionArgument & d) {
        std::string tempVal;
//        std::string inStream;
//        std::string delimiter = "|";

//        std::getline(in,inStream);
        d.m_types.clear();

        //Fix the error of delemiter ":" in vector
//        size_t pos = 0;
//        std::string token;
//        while ((pos = inStream.find(delimiter)) != std::string::npos) {
//            token = inStream.substr(0, pos) /*+ ">"*/;
//            inStream.erase(0, pos + delimiter.length());
//            d.m_types.push_back(token.substr(token.find_first_not_of(" ")));
//        }
//        if (inStream.length() > 0)
//            d.m_types.push_back(inStream.substr(inStream.find_first_not_of(" ")));

        while(std::getline(in, tempVal, '|')) {
			d.m_types.push_back(tempVal.substr(tempVal.find_first_not_of(" ")));
		}
//		std::cout << "Types:" <<  d.m_types << std::endl;
        return in;

    }

    friend std::ostream& operator << ( std::ostream& out, const PyFunctionArgument & d) {
        for (unsigned i=0;i<d.m_types.size();i++) {
            out << d.m_types[i] ;
            if(i<(d.m_types.size()-1))
                out << "|";
        }
        return out;
    }

    void addType(const std::string & type) {
        m_types.push_back(type);
    }

    void delIndex(unsigned i) {
        if (i>=m_types.size()) return;
        m_types.erase(m_types.begin()+i);
    }

    const std::vector<std::string>& getTypes() const {
        return m_types;
    }

private:
    std::vector<std::string> m_types;
};

class DataPyFunction {
public:

    friend std::istream& operator >> ( std::istream& in, DataPyFunction & d) {
        std::getline(in, d.m_module, '|');
        std::getline(in, d.m_function);
        return in;
    }

    friend std::ostream& operator << ( std::ostream& out, const DataPyFunction & d) {
        out << d.m_module << "|" << d.m_function;
        return out;
    }

    DataPyFunction()
        : m_module("__main__") {}

    void setFunction(const char * m) {
        m_function = std::string(m);
    }

    const std::string & getFunctionName() const {
        return m_function;
    }

    const std::string & getModule() const {
        return m_module;
    }

    void setModule(const char * m) {
        m_module = std::string(m);
    }

private:
    std::string m_function;
    std::string m_module;
};

class PyExecuteFunction : public assist::core::TaskNode {
public:

//    Signal d_signal;
    Params<DataPyFunction> d_function;
    Params<PyFunctionArgument> p_in_args;
    //    Params<PyFunctionArgument> p_inout_args;
    Params<PyFunctionArgument> p_out_args;

    PyExecuteFunction()
    : d_function(initParams(&d_function,"function","Link to funciton"))
    , p_in_args(initParams(&p_in_args,"input","types of input params"))
    , p_out_args(initParams(&p_out_args,"ouput","types of output params")) {

        m_required_trigger = core::TaskRequirement_Connected::SPtr(new core::TaskRequirement_Connected({}));
        m_inputs_trigger = core::TaskInput_OnModification::SPtr(new core::TaskInput_OnModification({}));

        installTask("PyExecuteFunction", std::bind(&PyExecuteFunction::execute,this,std::placeholders::_1))
        .addRequirements(m_required_trigger)
        .addInputs(m_inputs_trigger);

        p_in_args.addCallback(std::bind(&PyExecuteFunction::update_input,this));
        p_out_args.addCallback(std::bind(&PyExecuteFunction::update_output,this));
    }

    void execute (core::TaskEvent* ) {
        auto func = AssistPython::getPyFunction(d_function.getValue().getFunctionName().c_str(),
                                              d_function.getValue().getModule().c_str());

        if (!func.isValid()) return;

        int nbArgs = func.getNbArguments();
        if (nbArgs!=-1 && nbArgs != (int) getInputLinks().size()) {
            std::cerr << "Wrong number of arguments pythonfunc has = " << func.getNbArguments() << " and assist component has = " << getInputLinks().size() << std::endl;
            return;
        }

        for(auto & link : getInputLinks())
		{
            if(!link->isConnected()) return;
		}
        for(auto & link : getOutputLinks())
		{
            if(!link->isConnected()) return;
		}

        PyObject * res = NULL;

        if (getInputLinks().size()) {
            unsigned nargs = getInputLinks().size();

            bool error = false;
            PyObject * tuple_args = PyTuple_New(nargs);
            for (unsigned i=0;i<nargs;i++) {
                core::BaseDataLinkIn * arg_i = m_in_args[i];
                if (arg_i) {
                    PyObject * arg = AssistPythonTypeFactory::get(arg_i->getTypeInfo())->makePy(arg_i->getLinked()->getValueVoid());
                    PyTuple_SetItem(tuple_args,i,arg);
                } else {
                    std::cerr << "Argument " << i << " cannot be found " << std::endl;
                    error = true;
                }
            }

            if (!error)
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
            //            std::cout << "SIZE = " << Py_SIZE(res) << std::endl;
            //            std::cout << "m_out_args.size:" << m_out_args.size() << std::endl;
            if (getOutputLinks().size()==0)
            {
                if (res == AssistPython::returnNone())
                    return; //no return

                std::cerr << "The function has returned arguments but the component has no output" << std::endl;
            }  else if (m_out_args.size()==1)
            {
                core::BaseDataLinkOut * arg_res = m_out_args[0];
                if (!arg_res->isConnected())
                {
                    std::cerr << "The output is not connected" << std::endl;
                    return;
                }

                if (AssistPythonTypeFactory::get(arg_res->getTypeInfo())->getPy(res,arg_res->getLinked()->getValueVoid()))
                {
                    core::TaskEvent::SPtr tempEvent = core::TaskEvent_Modification::create(arg_res->getLinked());
                    arg_res->getLinked()->notify_event(tempEvent);
                }
                else
                {
                    std::cerr << "Wrong return type the out is " << arg_res->getTypeInfo().name() << " but in python I don't know " << std::endl;
                }
            } else if (m_out_args.size()>1) {
                if (Py_SIZE(res) != (long int) m_out_args.size()) {
                    std::cerr << "Wrong number of result arguments : the pyfunction returned => " << Py_SIZE(res) << " arguments whereas the component needs " << m_out_args.size() << " arguments " << std::endl;
                    Py_DECREF(res);
                    return ;
                }
                std::string parse;
                bool error = false;
                for (unsigned i=0;i<m_out_args.size();i++) {
                    core::BaseDataLinkOut * arg_i = m_out_args[i];
                    if (arg_i) parse += "O";
                    //                    if (arg_i) parse += AssistPythonTypeFactory::get(arg_i->getTypeInfo())->getNpyChar();
                    else {
                        std::cerr << "Argument " << i << " cannot be found " << std::endl;
                        error = true;
                    }
                }

                //                std::cout << "PARSE = " << parse << std::endl;


                if (! error) {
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
                            if (!m_out_args[i]->isConnected())
                            {
                                std::cerr << "The output is not connected" << std::endl;
                                Py_DECREF(res_args[i]);
                                continue;
                            }

                            if (AssistPythonTypeFactory::get(m_out_args[i]->getTypeInfo())->getPy(res_args[i],
                                                                                                m_out_args[i]->getLinked()->getValueVoid()))
                            {
                                //                                std::cout << "NOTIFY " << i << ": " << m_out_args[i]->getLinked()->getValueString() << std::endl;
                                m_out_args[i]->getLinked()->endEdit();
                            } else {
                                std::cerr << "Wrong return type the out is " << m_out_args[i]->getTypeInfo().name() << " but in python it is "<< std::string(Py_TYPE(res_args[i])->tp_name) << std::endl;
                            }

                            Py_DECREF(res_args[i]);
                        }
                    } else {
                        std::cerr << "Cannot parse out arguments" << std::endl;
                    }
                }
            }

            Py_DECREF(res);
        }
    }

    /// Decode the template name (removing namespaces and class name)
    std::string decodeClassName(std::string realname) {
        size_t ntemplate = realname.find_first_of('<');
        if (ntemplate!=std::string::npos) {
            realname = realname.substr(0,ntemplate);
        }

        size_t npos = realname.find_last_of(':');
        if (npos==std::string::npos) return realname;
        else return realname.substr(npos+1,realname.size());
    }

    /// Decode the template name (removing namespaces and class name)
    std::string decodeTemplateName(std::string realname) {
        size_t ntemplate_begin = realname.find_first_of('<');
        size_t ntemplate_end = realname.find_last_of('>');
        if (ntemplate_begin!=std::string::npos && ntemplate_end!=std::string::npos) {
            return realname.substr(ntemplate_begin+1,ntemplate_end-ntemplate_begin-1);
        }

        return "";
    }

    inline core::BaseDataLinkIn * createLinkIn(unsigned i) {
        std::string args_name("in_");
        args_name+=std::to_string(i);
        core::BaseObjectDescription args;
        args.className=decodeClassName(p_in_args.getValue().getTypes()[i]);
        args.templateName=decodeTemplateName(p_in_args.getValue().getTypes()[i]);

        args.setAttribute("name",args_name.c_str());
        args.setAttribute("help",p_in_args.getValue().getTypes()[i].c_str());

        core::BaseDataLinkIn * link = assist::core::factory::LinkFactory::create_link_in(&args,this);

        m_inputs_trigger->addInput(link);
        m_required_trigger->addLink(link);

        return link;
    }

    inline void update_input() {
        for (unsigned i=p_in_args.getValue().getTypes().size();i<m_in_args.size();i++) {
            if (m_in_args[i]) {
                unregisterInputLink(m_in_args[i]);
            }
        }

        m_in_args.resize(p_in_args.getValue().getTypes().size(),NULL);

        for (unsigned i=0;i<m_in_args.size();i++) {
            if (m_in_args[i]==NULL)
                m_in_args[i] = createLinkIn(i);
            else if (core::helper::NameDecoder::decodeFullName(m_in_args[i]->getTypeInfo()) != p_in_args.getValue().getTypes()[i]) {
                unregisterInputLink(m_in_args[i]);
                m_in_args[i] = createLinkIn(i);
            } else {
                m_in_args[i]->setName((std::string("in_") + std::to_string(i)).c_str());
            }
        }
    }


    inline core::BaseDataLinkOut * createLinkOut(unsigned i) {
        std::string args_name("out_");
        args_name+=std::to_string(i);
        core::BaseObjectDescription args;
        args.className=decodeClassName(p_out_args.getValue().getTypes()[i]);
        args.templateName=decodeTemplateName(p_out_args.getValue().getTypes()[i]);

        args.setAttribute("name",args_name.c_str());
        args.setAttribute("help",p_out_args.getValue().getTypes()[i].c_str());

        return assist::core::factory::LinkFactory::create_link_out(&args,this);
    }

    inline void update_output() {
        for (unsigned i=p_out_args.getValue().getTypes().size();i<m_out_args.size();i++) {
            if (m_out_args[i])
                unregisterOutputLink(m_out_args[i]);
        }

        m_out_args.resize(p_out_args.getValue().getTypes().size(),NULL);

        for (unsigned i=0;i<m_out_args.size();i++) {
            if (m_out_args[i]==NULL)
                m_out_args[i] = createLinkOut(i);
            else if (core::helper::NameDecoder::decodeFullName(m_out_args[i]->getTypeInfo()) != p_out_args.getValue().getTypes()[i]) {
                unregisterOutputLink(m_out_args[i]);
                m_out_args[i] = createLinkOut(i);
            } else {
                m_out_args[i]->setName((std::string("out_") + std::to_string(i)).c_str());
            }
        }
    }

private:
    std::vector<core::BaseDataLinkIn*> m_in_args;
    std::vector<core::BaseDataLinkOut*> m_out_args;
    core::TaskInput_OnModification::SPtr m_inputs_trigger;
    core::TaskRequirement_Connected::SPtr m_required_trigger;
};

}
