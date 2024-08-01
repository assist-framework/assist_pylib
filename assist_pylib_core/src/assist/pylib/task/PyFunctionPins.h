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
    , m_entry(NULL)
    , nb_event(0) {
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
            nb_event++;
            m_link_out->endEdit();
        }
    }

    unsigned getNbEvent(BaseConnectable * c) const override {
        if (c == getLinked()) return nb_event;
        return 0;
    }

private:
    core::InternalDataContainer m_internalData;
    core::BaseDataContainer * m_link_out;
    bool m_disconnectionState;
    core::TypeConvFactory::TypeConvEntry::SPtr m_entry;
    unsigned nb_event;
};

}
