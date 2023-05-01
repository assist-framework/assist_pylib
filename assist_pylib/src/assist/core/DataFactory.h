#pragma once

#include <string>
#include <vector>
#include <iostream>
#include <assist/core/model/Base.h>
#include <assist/core/helper/NameDecoder.h>
#include <assist/core/model/DataNode.h>
#include <assist/core/model/links/BaseLinks.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/ObjectFactory.h>

namespace assist::core {

class DataFactory {
    friend class Context;

    class DataClassEntry {
    public:
        typedef std::function<core::BaseDataNode*()> CreatFunc_BaseDataNode;
        typedef std::function<core::BaseDataLinkIn*(const core::BaseLink::InitLink &)> CreatFunc_BaseDataLinkIn;
        typedef std::function<core::BaseDataLinkOut*(const core::BaseLink::InitLink &)> CreatFunc_BaseDataLinkOut;
        typedef std::function<core::BaseDataLinkInOut*(const core::BaseLink::InitLink &)> CreatFunc_BaseDataLinkInOut;
        typedef std::function<core::BaseDataLinkContainer*(const core::BaseDataLinkContainer::InitData &)> CreatFunc_BaseDataDataOut;

        DataClassEntry() {}

        DataClassEntry(const DataClassEntry & c)
        : _classname(c._classname)
        , _namespace(c._namespace)
        , _templateName(c._templateName)
        , _creatorFuncData(c._creatorFuncData)
        , _creatorFuncLinkIn(c._creatorFuncLinkIn)
        , _creatorFuncLinkOut(c._creatorFuncLinkOut)
        , _creatorFuncLinkInOut(c._creatorFuncLinkInOut)
        , _creatorFuncDataOut(c._creatorFuncDataOut) {}

        DataClassEntry(const std::string & name, const std::string & name_space, const std::string & templateName,
                       CreatFunc_BaseDataNode f_data,CreatFunc_BaseDataLinkIn f_in,CreatFunc_BaseDataLinkOut f_out,CreatFunc_BaseDataLinkInOut f_inout,CreatFunc_BaseDataDataOut f_dataout)
        : _classname(name)
        , _namespace(name_space)
        , _templateName(templateName)
        , _creatorFuncData(f_data)
        , _creatorFuncLinkIn(f_in)
        , _creatorFuncLinkOut(f_out)
        , _creatorFuncLinkInOut(f_inout)
        , _creatorFuncDataOut(f_dataout) {}

        DataClassEntry & operator=(const DataClassEntry & e) {
            _classname = e._classname;
            _namespace = e._namespace;
            _templateName = e._templateName;
            _creatorFuncData = e._creatorFuncData;
            _creatorFuncLinkIn = e._creatorFuncLinkIn;
            _creatorFuncLinkOut = e._creatorFuncLinkOut;
            _creatorFuncLinkInOut = e._creatorFuncLinkInOut;
            _creatorFuncDataOut = e._creatorFuncDataOut;
            return *this;
        }

        std::string _classname;
        std::string _namespace;
        std::string _templateName;
        CreatFunc_BaseDataNode _creatorFuncData;
        CreatFunc_BaseDataLinkIn _creatorFuncLinkIn;
        CreatFunc_BaseDataLinkOut _creatorFuncLinkOut;
        CreatFunc_BaseDataLinkInOut _creatorFuncLinkInOut;
        CreatFunc_BaseDataDataOut _creatorFuncDataOut;
    };

public:
    typedef std::map<std::string, std::map<std::string, DataClassEntry> > EntryMap;

    static DataFactory* getInstance();

    static const EntryMap & getEntries() {
        return getInstance()->m_data_entries;
    }

    static core::BaseDataNode * create_data(core::BaseObjectDescription * data_ars) {
        DataClassEntry * entry = getEnty(data_ars);
        if (entry==NULL) {
            std::cerr << "Error class "  << data_ars->className << " is not registered for template = " << data_ars->templateName << std::endl;
            return NULL;
        }

        return entry->_creatorFuncData();
    }

    static core::BaseDataLinkIn * create_link_in(core::BaseObjectDescription * args,core::BaseLinkContainer * owner) {
        DataClassEntry * entry = getEnty(args);
        if (entry==NULL) {
            std::cerr << "Error class "  << args->className << " is not registered for template = " << args->templateName << std::endl;
            return NULL;
        }

        return entry->_creatorFuncLinkIn(core::BaseLink::InitLink(args->getAttribute("name"),
                                                                  args->getAttribute("help"),
                                                                  owner));
    }

    static core::BaseDataLinkInOut * create_link_inout(core::BaseObjectDescription * args,core::BaseLinkContainer * owner) {
        DataClassEntry * entry = getEnty(args);
        if (entry==NULL) {
            std::cerr << "Error class "  << args->className << " is not registered for template = " << args->templateName << std::endl;
            return NULL;
        }

        return entry->_creatorFuncLinkInOut(core::BaseLink::InitLink(args->getAttribute("name"),
                                                                     args->getAttribute("help"),
                                                                     owner));
    }

    static core::BaseDataLinkOut * create_link_out(core::BaseObjectDescription * args,core::BaseLinkContainer * owner) {
        DataClassEntry * entry = getEnty(args);
        if (entry==NULL) {
            std::cerr << "Error class "  << args->className << " is not registered for template = " << args->templateName << std::endl;
            return NULL;
        }

        return entry->_creatorFuncLinkOut(core::BaseLink::InitLink(args->getAttribute("name"),
                                                                   args->getAttribute("help"),
                                                                   owner));
    }


    static core::BaseDataLinkContainer * create_data_out(core::BaseObjectDescription * args,core::BaseLinkContainer * owner) {
        DataClassEntry * entry = getEnty(args);
        if (entry==NULL) {
            std::cerr << "Error class "  << args->className << " is not registered for template = " << args->templateName << std::endl;
            return NULL;
        }

        return entry->_creatorFuncDataOut(core::BaseDataLinkContainer::InitData(args->getAttribute("name"),
                                                                                args->getAttribute("help"),
                                                                                owner));
    }


    template<class T>
    static core::BaseDataNode * create_data() {
        return new DataNode<T>();
    }

    template<class T>
    static core::BaseDataLinkIn * create_link_in(const core::BaseLink::InitLink & init) {
        return new DataLinkIn<T>(init);
    }

    template<class T>
    static core::BaseDataLinkOut * create_link_out(const core::BaseLink::InitLink & init) {
        return new DataLinkOut<T>(init);
    }

    template<class T>
    static core::BaseDataLinkInOut * create_link_inout(const core::BaseLink::InitLink & init) {
        return new DataLinkInOut<T>(init);
    }

    template<class T>
    static core::BaseDataLinkContainer * create_data_out(const core::BaseDataLinkContainer::InitData & init) {
        return new DataOut<T>(init);
    }

    template<class RealObject>
    inline void add() {
        std::string name = core::helper::NameDecoder::decodeClassName(typeid(RealObject));
        std::string name_space = core::helper::NameDecoder::decodeNamespaceName(typeid(RealObject));
        std::string templateName = core::helper::NameDecoder::decodeTemplateName(typeid(RealObject));

        DataFactory::getInstance()->addEntry(name,name_space,templateName,
                                             &create_data<RealObject>,
                                             &create_link_in<RealObject>,
                                             &create_link_out<RealObject>,
                                             &create_link_inout<RealObject>,
                                             &create_data_out<RealObject>);
    }

private:
    void addEntry(const std::string & class_name,const std::string & name_space,const std::string & templateName,
                  DataClassEntry::CreatFunc_BaseDataNode creatorFunc_data,
                  DataClassEntry::CreatFunc_BaseDataLinkIn creatorFunc_link_in,
                  DataClassEntry::CreatFunc_BaseDataLinkOut creatorFunc_link_out,
                  DataClassEntry::CreatFunc_BaseDataLinkInOut creatorFunc_link_inout,
                  DataClassEntry::CreatFunc_BaseDataDataOut creatorFunc_dataout) {
        auto it = m_data_entries.find(templateName);
        if (it!=m_data_entries.cend()) {
            std::map<std::string, DataClassEntry> & class_template_data = m_data_entries[class_name];

            auto it_template = class_template_data.find(templateName);
            if (it_template!=class_template_data.cend()) {
                std::cerr << "Error " << class_name << " has already registered template " << templateName << std::endl;
            }

            class_template_data[templateName] = DataClassEntry(class_name,name_space,templateName,
                                                               creatorFunc_data,creatorFunc_link_in,creatorFunc_link_out,creatorFunc_link_inout,creatorFunc_dataout);
        } else {
            m_data_entries[class_name][templateName] = DataClassEntry(class_name,name_space,templateName,
                                                                      creatorFunc_data,creatorFunc_link_in,creatorFunc_link_out,creatorFunc_link_inout,creatorFunc_dataout);
        }
    }

    static DataClassEntry * getEnty(core::BaseObjectDescription * link_ars) {
        auto it = getInstance()->m_data_entries.find(link_ars->className);
        if (it == getInstance()->m_data_entries.cend()) return NULL;

        auto it_template = it->second.find(link_ars->templateName);
        if (it_template == it->second.end()) return NULL;

        return &it_template->second;
    }

private:
    EntryMap m_data_entries;

    DataFactory() {}

};

class DataRegisterFactory {
public:

    DataRegisterFactory(const std::string& /*description*/) {}

    template<class RealObject>
    DataRegisterFactory& add() {
        DataFactory::getInstance()->add<RealObject>();
        return *this;
    }

    operator int() { return 0; }

};

}
