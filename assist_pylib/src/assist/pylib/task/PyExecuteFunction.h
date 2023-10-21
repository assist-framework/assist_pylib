#pragma once

#include <assist/pylib/AssistPython.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/helper/FileRepository.h>
#include <sys/stat.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/type/FileName.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/factory/LinkFactory.h>
#include <assist/core/factory/TypeConvFactory.h>

namespace assist::python {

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

class PyConvLinkIn : public core::BaseDataLinkIn {
public:
    PyConvLinkIn(const BaseLink::InitLink & init)
    : BaseDataLinkIn(init)
    , m_internalData(this)
    , m_link_in(NULL)
    , m_disconnectionState(false)
    , m_entry(NULL) {
        init.m_owner->registerInputLink(this);
    }

    virtual ~PyConvLinkIn() {
        if (m_owner)
            m_owner->unregisterInputLink(this);

        disconnect(NULL);
    }

    core::BaseDataContainer * getLinked() const override {
        if (core::BaseDataLink * l = dynamic_cast<core::BaseDataLink*>(m_link_in)) return l->getLinked();
        return m_link_in;
    }

    void disconnect(core::BaseDataContainer * = NULL) override {
        if (m_link_in) {
            m_disconnectionState = true;
            m_link_in->delListner(this);
            if (m_owner) m_owner->notify_disconnection(this);
            m_link_in = NULL;
            m_disconnectionState = false;
        }
        m_entry=NULL;
    }

    bool isConnected() const override {
        return (!m_disconnectionState) && (getLinked() != NULL);
    }

    bool canConnect(const std::type_info & t) override {
        return core::TypeConvFactory::hasInputOutput(t,typeid(PyObject*));
    }

    void connect(core::BaseDataContainer * l) override {
        if (l==NULL) return;
        if (!canConnect(l->getTypeInfo())) return;
        disconnect(l);

        m_link_in = l;

        if (m_link_in) {
            m_link_in->addListner(this);
            if (m_owner) m_owner->notify_connection(this);
            m_entry = core::TypeConvFactory::getEntry(m_link_in->getTypeInfo(),typeid(PyObject*));
        }
    }

    PyObject * getPy() {
        PyObject * res = NULL;
        if (m_entry && m_link_in) {
            m_entry->conv(m_link_in->getTypeInfo(),m_link_in->getValueVoid(),
                          typeid(PyObject*),&res);
        }

        return res;
    }

    const std::type_info & getTypeInfo() const override {
        return typeid(PyObject*);
    }

    core::InternalDataContainer & internalData() override { return m_internalData; }

private:
    core::InternalDataContainer m_internalData;
    core::BaseDataContainer * m_link_in;
    bool m_disconnectionState;
    core::TypeConvFactory::TypeConvEntry::SPtr m_entry;
};

class PyConvLinkOut : public core::BaseDataLinkOut {
public:
    PyConvLinkOut(const BaseLink::InitLink & init)
    : BaseDataLinkOut(init)
    , m_internalData(this)
    , m_link_out(NULL)
    , m_disconnectionState(false)
    , m_entry(NULL) {
        init.m_owner->registerOutputLink(this);
    }

    virtual ~PyConvLinkOut() {
        if (m_owner)
            m_owner->unregisterOutputLink(this);

        disconnect(NULL);
    }

    core::BaseDataContainer * getLinked() const override {
        if (core::BaseDataLink * l = dynamic_cast<core::BaseDataLink*>(m_link_out)) return l->getLinked();
        return m_link_out;
    }

    void disconnect(core::BaseDataContainer * = NULL) override {
        if (m_link_out) {
            m_disconnectionState = true;
            m_link_out->delListner(this);
            if (m_owner) m_owner->notify_disconnection(this);
            m_link_out = NULL;
            m_disconnectionState = false;
        }
        m_entry=NULL;
    }

    bool isConnected() const override {
        return (!m_disconnectionState) && (getLinked() != NULL);
    }

    bool canConnect(const std::type_info & t) override {
        return core::TypeConvFactory::hasInputOutput(typeid(PyObject*),t);
    }

    void connect(core::BaseDataContainer * l) override {
        if (l==NULL) return;
        if (!canConnect(l->getTypeInfo())) return;
        disconnect(l);

        m_link_out = l;

        if (m_link_out) {
            m_link_out->addListner(this);
            if (m_owner) m_owner->notify_connection(this);
            m_entry = core::TypeConvFactory::getEntry(typeid(PyObject*),m_link_out->getTypeInfo());
        }
    }

    const std::type_info & getTypeInfo() const override {
        return typeid(core::helper::CastConversionType);
    }

    core::InternalDataContainer & internalData() override { return m_internalData; }

    void writePy(PyObject * obj) {
        if (m_entry && m_link_out) {
            m_entry->conv(typeid(PyObject*),&obj,
                          m_link_out->getTypeInfo(),m_link_out->beginEditVoid());
            m_link_out->endEdit();
        }
    }

private:
    core::InternalDataContainer m_internalData;
    core::BaseDataContainer * m_link_out;
    bool m_disconnectionState;
    core::TypeConvFactory::TypeConvEntry::SPtr m_entry;
};


class PyExecuteFunction : public assist::core::TaskNode {
public:

//    Signal d_signal;
    Params<DataPyFunction> d_function;
    Params<unsigned> p_in_args;
    Params<unsigned> p_out_args;

    PyExecuteFunction()
    : d_function(initParams(&d_function,"function","Link to funciton"))
    , p_in_args(initParams(&p_in_args, (unsigned) 0, "input","number of input params"))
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

        if (!func.isValid())  {
            std::cerr << "Function is not valid or does not exists" << std::endl;
            return;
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

                std::cout << "HERE " << std::endl;
                m_out_args[0]->writePy(res);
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

                            m_out_args[i]->writePy(res_args[i]);

                            Py_DECREF(res_args[i]);
                        }
                    } else {
                        std::cerr << "Cannot parse out arguments" << std::endl;
                    }
                }
            }

            Py_DECREF(res);
        } else {
            PyErr_Print();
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

    inline void update_input() {
        if (m_in_args.size()==p_in_args.getValue()) {
            return;
        } else if (m_in_args.size()>p_in_args.getValue()) {
            for (unsigned i=p_in_args.getValue();i<m_in_args.size();i++) {
                if (m_in_args[i]) {
                    m_inputs_trigger->clearLinkFromTasks(m_in_args[i]);
                    m_required_trigger->clearLinkFromTasks(m_in_args[i]);
                    delete m_in_args[i];
                }
            }
            m_in_args.resize(p_in_args.getValue());
        } else {
            unsigned i=m_in_args.size();
            m_in_args.resize(p_in_args.getValue());

            for (;i<m_in_args.size();i++) {
                m_in_args[i] = new PyConvLinkIn(core::BaseLink::InitLink(std::string("in_") + std::to_string(i),
                                                                         "TPython Type converter",
                                                                         this));
                m_inputs_trigger->addInput(m_in_args[i]);
                m_required_trigger->addLink(m_in_args[i]);
            }
        }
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

            for (;i<m_out_args.size();i++) {
                m_out_args[i] = new PyConvLinkOut(core::BaseLink::InitLink(std::string("out_") + std::to_string(i),
                                                                         "TPython Type converter",
                                                                         this));
            }
        }
    }

private:
    std::vector<PyConvLinkIn*> m_in_args;
    std::vector<PyConvLinkOut*> m_out_args;
    core::TaskInput_OnModification::SPtr m_inputs_trigger;
    core::TaskRequirement_Connected::SPtr m_required_trigger;
};

}
