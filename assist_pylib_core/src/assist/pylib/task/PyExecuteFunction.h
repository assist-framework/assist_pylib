#pragma once

#include <assist/pylib/AssistPython.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/core/components/RTScheduler.h>
#include <sys/stat.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/type/FileName.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::pylib {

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

        delDataInput(NULL);
    }

    core::BaseDataContainer * getLinked() const override {
        return m_link_in;
    }

    bool isValid() const { return hasInput(); }

    bool hasInput() const override { return getLinked() != NULL; }

    bool hasOutput() const override { return false; }

    void getInputs(std::vector<BaseConnectable *> & c) const override {
        if (getLinked()) c.push_back(getLinked());
    }

    void getOutputs(std::vector<BaseConnectable *> & ) const override {}

    void getDataInputs(std::vector<core::BaseDataContainer *> & c) const override {
        if (getLinked()) c.push_back(getLinked());
    }

    void getDataOutputs(std::vector<core::BaseDataContainer *> & ) const override {}

    void delDataInput(core::BaseDataContainer * = NULL) override {
        if (m_link_in) {
            m_disconnectionState = true;
            m_link_in->delListner(this);
            if (m_owner) m_owner->notify_disconnection(this,m_link_in);
            m_link_in = NULL;
            m_disconnectionState = false;
        }
        m_entry=NULL;
    }

    void delDataOutput(core::BaseDataContainer * = NULL) override {}

    bool isConnected() const {
        return (!m_disconnectionState) && (getLinked() != NULL);
    }

    bool canAddInput(BaseConnectable * t) override {
        return core::TypeConvFactory::hasInputOutput(t->getTypeInfo(),typeid(PyObject*));
    }

    bool canAddOutput(BaseConnectable * ) override { return false; }

    void addDataInput(core::BaseDataContainer * l) override {
        if (l==NULL) return;
        if (!canAddInput(l)) return;
        delDataInput(l);

        m_link_in = l;

        if (m_link_in) {
            m_link_in->addListner(this);
            if (m_owner) m_owner->notify_connection(this,m_link_in);
            m_entry = core::TypeConvFactory::getEntry(m_link_in->getTypeInfo(),typeid(PyObject*));
        }
    }

    void addDataOutput(core::BaseDataContainer * ) override {}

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

        delDataOutput(NULL);
    }

    core::BaseDataContainer * getLinked() const override {
        return m_link_out;
    }

    void getInputs(std::vector<BaseConnectable *> & ) const override {}

    void getOutputs(std::vector<BaseConnectable *> & c) const override {
        if (getLinked()) c.push_back(getLinked());
    }

    void getDataInputs(std::vector<core::BaseDataContainer *> & ) const override {}

    void getDataOutputs(std::vector<core::BaseDataContainer *> & c) const override {
        if (getLinked()) c.push_back(getLinked());
    }

    bool isValid() const { return hasOutput(); }

    bool hasInput() const override { return false; }

    bool hasOutput() const override { return getLinked() != NULL; }

    void delDataInput(core::BaseDataContainer * = NULL) override {}

    void delDataOutput(core::BaseDataContainer * = NULL) override {
        if (m_link_out) {
            m_disconnectionState = true;
            m_link_out->delListner(this);
            if (m_owner) m_owner->notify_disconnection(this,m_link_out);
            m_link_out = NULL;
            m_disconnectionState = false;
        }
        m_entry=NULL;
    }

    bool isConnected() const {
        return (!m_disconnectionState) && (getLinked() != NULL);
    }

    bool canAddInput(BaseConnectable * ) override { return false; }

    bool canAddOutput(BaseConnectable *  t) override {
        return core::TypeConvFactory::hasInputOutput(typeid(PyObject*),t->getTypeInfo());
    }

    void addDataInput(core::BaseDataContainer * ) override {}

    void addDataOutput(core::BaseDataContainer * l) override {
        if (l==NULL) return;
        if (!canAddOutput(l)) return;
        delOutput(l);

        m_link_out = l;

        if (m_link_out) {
            m_link_out->addListner(this);
            if (m_owner) m_owner->notify_connection(this,m_link_out);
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
    SignalIn<core::TaskEvent_Any> d_signal;
    Params<DataPyFunction> d_function;
    Params<unsigned> p_in_args;
    Params<unsigned> p_out_args;

    PyExecuteFunction()
    : d_signal(initLink(&d_signal,"signal","Execute on mofification of signal"))
    , d_function(initParams(&d_function,"function","Link to funciton"))
    , p_in_args(initParams(&p_in_args, (unsigned) 0, "input","number of input params"))
    , p_out_args(initParams(&p_out_args,(unsigned) 0, "ouput","types of output params")) {

        m_required_trigger = core::TaskRequirement_Connected::SPtr(new core::TaskRequirement_Connected({}));
        m_inputs_trigger = core::TaskInput_OnModification::SPtr(new core::TaskInput_OnModification({}));

        installTask("PyExecuteFunction", std::bind(&PyExecuteFunction::execute,this,std::placeholders::_1))
        .addRequirements(m_required_trigger)
        .addInputs(core::TaskInput_OnAnyEvent::create({&d_signal}));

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

            if (res == Py_None) {
                if (m_out_args.size() != 0)
                    std::cerr << "The python function has return NONE but the PyExecuteFunction has "  << m_out_args.size() << " output arguments" << std::endl;
                return;
            }

            if (PyTuple_Check(res) == false) {
                if (m_out_args.size() != 1) {
                    std::cerr << "The python function has return ONE argument but the PyExecuteFunction has "  << m_out_args.size() << " output arguments" << std::endl;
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
                    std::cerr << "The python function has return " << Py_SIZE(res) << " arguments but the PyExecuteFunction has "  << m_out_args.size() << " output arguments" << std::endl;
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
