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
        disconnect(m_link_in);
    }

    core::BaseDataSignal * getLinked() const override { return m_link_in; }

    bool isConnected() const override {
        return getLinked() != NULL;
    }

    bool canConnect(core::BaseDataSignal* l, std::stringstream* = nullptr) const override {
        if (!l) return false;

        const void* src = l->getValueVoid();
        PyObject* dummy = nullptr;

        auto entry = core::TypeConvFactory::getEntry(l->getDataTypeInfo(), src,
                                                     typeid(PyObject*), &dummy);

        return entry != NULL;
    }

    void connect(core::BaseDataSignal* l) override {
        if (!l) return;

        const void* src = l->getValueVoid();
        PyObject* dummy = nullptr;

        m_entry = core::TypeConvFactory::getEntry(l->getDataTypeInfo(), src,typeid(PyObject*), &dummy);
        if (m_entry == NULL) return;

        if (m_link_in) disconnect(m_link_in);
        m_link_in = l;

        validate_input_path(l);
        m_link_in->add_delete_callback(this,[this]() { disconnect(m_link_in); });
        signal_connection.notify_event(this,m_link_in);
    }

    void disconnect(core::BaseDataSignal*) override {
        m_entry = NULL;

        if (! m_link_in) return;

        m_link_in->del_delete_callback(this);
        auto l = m_link_in;
        m_link_in = NULL;
        signal_disconnection.notify_event(this,l);
    }

    PyObject * getPy() {
        PyObject * res = NULL;
        if (m_entry && m_link_in) {
            m_entry->conv(m_link_in->getValueVoid(),&res);
        }

        return res;
    }

    const std::type_info& getDataTypeInfo() const override { return typeid(*this); }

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
        disconnect(m_link_out);
    }

    core::BaseDataSignal * getLinked() const override { return m_link_out; }

    bool isConnected() const override {
        return getLinked() != NULL;
    }

    bool canConnect(core::BaseDataSignal* l, std::stringstream* = nullptr) const override {
        if (!l) return false;

        PyObject* src = nullptr;
        void* dst = l->beginEditVoid();

        auto entry = core::TypeConvFactory::getEntry(typeid(PyObject*), &src,l->getDataTypeInfo(), dst);

        l->endEdit();

        return entry != NULL;
    }

    void connect(core::BaseDataSignal* l) override {
        if (!l) return;

        PyObject* dummy = nullptr;

        m_entry = core::TypeConvFactory::getEntry(typeid(PyObject*),&dummy,l->getDataTypeInfo(),const_cast<void*>(l->getValueVoid()));
        if (m_entry == NULL) return;

        if (m_link_out) disconnect(m_link_out);
        m_link_out = l;

        validate_output_path(l);
        m_link_out->add_delete_callback(this, [this]() { disconnect(m_link_out); });
        signal_connection.notify_event(this, m_link_out);
    }

    void disconnect(core::BaseDataSignal*) override {
        m_entry = NULL;

        if (! m_link_out) return;

        m_link_out->del_delete_callback(this);
        auto l = m_link_out;
        m_link_out = NULL;
        signal_disconnection.notify_event(this,l);
    }

    const std::type_info& getDataTypeInfo() const override { return typeid(*this); }

    const std::type_info & getTypeInfo() const override {
        return typeid(PyConvLinkOut);
    }

    core::InternalDataContainer & internalData() override { return m_internalData; }

    void writePy(PyObject * obj) {
        if (m_entry && m_link_out) {
            m_entry->conv(&obj,m_link_out->beginEditVoid());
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
