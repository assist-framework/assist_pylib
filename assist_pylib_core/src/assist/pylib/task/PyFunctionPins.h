#pragma once

#include <assist/pylib/AssistPython.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/core/components/RTScheduler.h>
#include <sys/stat.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/type/FileName.h>
#include <assist/core/model/tasks/TaskRequirements.h>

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
    PyConvLinkIn(const char * name,const char * desc,core::BaseLinkContainer * owner)
    : BaseDataLinkIn(core::BaseInitLink(name,desc,owner))
    , m_internalData(this)
    , m_link_in(NULL)
    , m_entry(NULL) {}

    Sentinelle destroySentinelle() const override { return Sentinelle(this); }

    virtual ~PyConvLinkIn() {
        destroySentinelle();
        delInput(m_link_in);
    }

    core::BaseDataSignal * getLinked() const override { return m_link_in; }

    void delInput(core::BaseConnectable * c) {
        if (c==NULL) return;
        if (m_link_in == c) {
            m_link_in->del_delete_callback(this);
            auto prev = m_link_in;
            m_link_in = NULL;
            signal_disconnection.notify_event(this,prev);
        }
        m_entry=NULL;
    }

    bool isConnected() const override {
        return getLinked() != NULL;
    }

    bool canConnect(core::BaseDataSignal* , std::stringstream* = nullptr) const override { return false; }

    void connect(core::BaseDataSignal*) override {}

    void disconnect(core::BaseDataSignal*) override {}

    bool canAddInput(BaseConnectable * c) {
        auto l = dynamic_cast<core::BaseDataSignal*>(c);
        if (l==NULL) return false;
        return core::TypeConvFactory::hasInputOutput(c->getTypeInfo(),typeid(PyObject*));
    }

    void addInput(core::BaseConnectable * c) {
        auto l = dynamic_cast<core::BaseDataSignal*>(c);
        if (l==NULL) return;
        if (!canAddInput(l)) return;
        delInput(l);

        m_link_in = l;

        m_entry = core::TypeConvFactory::getEntry(m_link_in->getTypeInfo(),typeid(PyObject*));
        m_link_in->add_delete_callback(this,[this]() { delInput(m_link_in); });
        signal_connection.notify_event(this,m_link_in);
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
    core::BaseDataSignal * m_link_in;
    core::TypeConvFactory::TypeConvEntry::SPtr m_entry;
};

class PyConvLinkOut : public core::BaseDataLinkOut {
public:
    PyConvLinkOut(const char * name,const char * desc,core::BaseLinkContainer * owner)
    : BaseDataLinkOut(core::BaseInitLink(name,desc,owner))
    , m_internalData(this)
    , m_link_out(NULL)
    , m_entry(NULL)
    , nb_event(0) {}

    Sentinelle destroySentinelle() const override { return Sentinelle(this); }

    virtual ~PyConvLinkOut() {
        destroySentinelle();
        delOutput(m_link_out);
    }

    core::BaseDataSignal * getLinked() const override { return m_link_out; }

    void delOutput(core::BaseConnectable * c) {
        if (m_link_out == c) {
            m_link_out->del_delete_callback(this);
            auto prev = m_link_out;
            m_link_out = NULL;
            signal_disconnection.notify_event(this,prev);
        }
        m_entry=NULL;
    }

    bool isConnected() const override {
        return getLinked() != NULL;
    }

    bool canConnect(core::BaseDataSignal* , std::stringstream* = nullptr) const override { return false; }

    void connect(core::BaseDataSignal*) override {}

    void disconnect(core::BaseDataSignal*) override {}

    bool canAddOutput(BaseConnectable * c) {
        auto l = dynamic_cast<core::BaseDataSignal*>(c);
        if (l==NULL) return false;
        return core::TypeConvFactory::hasInputOutput(typeid(PyObject*),l->getTypeInfo());
    }

    void addOutput(core::BaseConnectable * c) {
        auto l = dynamic_cast<core::BaseDataSignal*>(c);
        if (l==NULL) return;
        if (!canAddOutput(l)) return;
        delOutput(l);

        m_link_out = l;

        if (m_link_out) {
            m_entry = core::TypeConvFactory::getEntry(typeid(PyObject*),m_link_out->getTypeInfo());
            m_link_out->add_delete_callback(this,[this] { delOutput(m_link_out); });
            signal_connection.notify_event(this,m_link_out);
        }
    }

    const std::type_info & getTypeInfo() const override {
        return typeid(PyConvLinkOut);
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

    // unsigned getNbEvent() const override {
    //     return nb_event;
    // }

private:
    core::InternalDataContainer m_internalData;
    core::BaseDataSignal * m_link_out;
    core::TypeConvFactory::TypeConvEntry::SPtr m_entry;
    unsigned nb_event;
};

}
