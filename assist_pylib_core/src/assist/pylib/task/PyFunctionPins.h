#pragma once

#include <assist/pylib/AssistPython.h>
#include <assist/core/model/nodes/TaskNode.h>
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
    PyConvLinkIn(std::string name,const char * desc,core::BaseLinkContainer * owner)
    : BaseDataLinkIn(core::BaseInitLink(name.c_str(),desc,owner))
    , m_allocator(core::BaseAllocator::create_InputLink(owner,this))
    , m_name(std::move(name))
    , m_internalData(this)
    , m_link_in(NULL)
    , m_entry(NULL) {}

    core::BaseDataContainer * getLinked() const override { return m_link_in; }

    bool isValid() const { return hasInput(); }

    bool hasInput() const override { return getLinked() != NULL; }

    bool hasOutput() const override { return false; }

    void delInput(core::BaseConnectable * = NULL) override {
        if (m_link_in) {
            if (m_owner) m_owner->notify_disconnection(this,m_link_in);

            doDelInput(m_link_in);
            m_link_in->doDelOutput(this);

            m_link_in = NULL;
        }
        m_entry=NULL;
    }

    void delOutput(core::BaseConnectable * = NULL) override {}

    bool isConnected() const {
        return getLinked() != NULL;
    }

    bool canAddInput(BaseConnectable * c) override {
        auto l = dynamic_cast<core::BaseDataContainer*>(c);
        if (l==NULL) return false;
        return core::TypeConvFactory::hasInputOutput(c->getTypeInfo(),typeid(PyObject*));
    }

    bool canAddOutput(BaseConnectable * ) override { return false; }

    void addInput(core::BaseConnectable * c) override {
        auto l = dynamic_cast<core::BaseDataContainer*>(c);
        if (l==NULL) return;
        if (!canAddInput(l)) return;
        delInput(l);

        m_link_in = l;

        if (m_link_in) {
            if (m_owner) m_owner->notify_connection(this,m_link_in);
            m_entry = core::TypeConvFactory::getEntry(m_link_in->getTypeInfo(),typeid(PyObject*));

            doAddInput(m_link_in);
            m_link_in->doAddOutput(this);
        }
    }

    void addOutput(core::BaseConnectable * ) override {}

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
    core::BaseAllocator::UPtr m_allocator;
    std::string m_name;
    core::InternalDataContainer m_internalData;
    core::BaseDataContainer * m_link_in;
    core::TypeConvFactory::TypeConvEntry::SPtr m_entry;

    const core::BaseAllocator::UPtr & getAllocator() const override { return m_allocator; }
};

class PyConvLinkOut : public core::BaseDataLinkOut {
public:
    PyConvLinkOut(std::string name,const char * desc,core::BaseLinkContainer * owner)
    : BaseDataLinkOut(core::BaseInitLink(name.c_str(),desc,owner))
    , m_allocator(core::BaseAllocator::create_OutputLink(owner,this))
    , m_name(std::move(name))
    , m_internalData(this)
    , m_link_out(NULL)
    , m_entry(NULL)
    , nb_event(0) {}

    core::BaseDataContainer * getLinked() const override { return m_link_out; }

    bool isValid() const { return hasOutput(); }

    bool hasInput() const override { return false; }

    bool hasOutput() const override { return getLinked() != NULL; }

    void delInput(core::BaseConnectable * = NULL) override {}

    void delOutput(core::BaseConnectable * = NULL) override {
        if (m_link_out) {
            if (m_owner) m_owner->notify_disconnection(this,m_link_out);

            doDelOutput(m_link_out);
            m_link_out->doDelInput(this);

            m_link_out = NULL;
        }
        m_entry=NULL;
    }

    bool isConnected() const {
        return getLinked() != NULL;
    }

    bool canAddInput(BaseConnectable * ) override { return false; }

    bool canAddOutput(BaseConnectable * c) override {
        auto l = dynamic_cast<core::BaseDataContainer*>(c);
        if (l==NULL) return false;
        return core::TypeConvFactory::hasInputOutput(typeid(PyObject*),l->getTypeInfo());
    }

    void addInput(core::BaseConnectable * ) override {}

    void addOutput(core::BaseConnectable * c) override {
        auto l = dynamic_cast<core::BaseDataContainer*>(c);
        if (l==NULL) return;
        if (!canAddOutput(l)) return;
        delOutput(l);

        m_link_out = l;

        if (m_link_out) {
            if (m_owner) m_owner->notify_connection(this,m_link_out);
            m_entry = core::TypeConvFactory::getEntry(typeid(PyObject*),m_link_out->getTypeInfo());

            doAddOutput(m_link_out);
            m_link_out->doAddInput(this);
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

    unsigned getNbEvent(BaseConnectable * c) const override {
        if (c == getLinked()) return nb_event;
        return 0;
    }

private:
    core::BaseAllocator::UPtr m_allocator;
    std::string m_name;
    core::InternalDataContainer m_internalData;
    core::BaseDataContainer * m_link_out;
    core::TypeConvFactory::TypeConvEntry::SPtr m_entry;
    unsigned nb_event;

    const core::BaseAllocator::UPtr & getAllocator() const override { return m_allocator; }

};

}
