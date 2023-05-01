#pragma once

#include <string>
#include <vector>
#include <iostream>
#include <assist/core/model/Base.h>
#include <assist/core/helper/NameDecoder.h>
#include <assist/core/model/DataNode.h>
#include <assist/core/model/links/BaseLinks.h>
#include <assist/core/model/links/DataLinks.h>

namespace assist::core {



class LinkFactory {
    friend class Context;
    friend class LinkRegisterFactory;

    struct CreatorLink {
        CreatorLink(const char * n) : _className(n) {}
        CreatorLink(const char * n,const char * t) : _className(n), _templateName(t) {}

        std::string _className;
        std::string _templateName;
    };

    class LinkClassEntry {
    public:
        typedef std::function<core::BaseDataLinkIn*(const core::BaseLink::InitLink &)> CreatFunc_BaseDataLinkIn;
        typedef std::function<core::BaseDataLinkOut*(const core::BaseLink::InitLink &)> CreatFunc_BaseDataLinkOut;
        typedef std::function<core::BaseDataLinkInOut*(const core::BaseLink::InitLink &)> CreatFunc_BaseDataLinkInOut;
        typedef std::function<core::BaseDataLinkContainer*(const core::BaseDataLinkContainer::InitData &)> CreatFunc_BaseDataDataOut;

        LinkClassEntry() {}

        LinkClassEntry(const LinkClassEntry & c)
        : _classname(c._classname)
        , _namespace(c._namespace)
        , _templateName(c._templateName)
        , _creatorFuncLinkIn(c._creatorFuncLinkIn)
        , _creatorFuncLinkOut(c._creatorFuncLinkOut)
        , _creatorFuncLinkInOut(c._creatorFuncLinkInOut)
        , _creatorFuncDataOut(c._creatorFuncDataOut) {}

        LinkClassEntry(const std::string & name, const std::string & name_space, const std::string & templateName,
                       CreatFunc_BaseDataLinkIn f_in,CreatFunc_BaseDataLinkOut f_out,CreatFunc_BaseDataLinkInOut f_inout,CreatFunc_BaseDataDataOut f_dataout)
        : _classname(name)
        , _namespace(name_space)
        , _templateName(templateName)
        , _creatorFuncLinkIn(f_in)
        , _creatorFuncLinkOut(f_out)
        , _creatorFuncLinkInOut(f_inout)
        , _creatorFuncDataOut(f_dataout) {}

        LinkClassEntry & operator=(const LinkClassEntry & e) {
            _classname = e._classname;
            _namespace = e._namespace;
            _templateName = e._templateName;
            _creatorFuncLinkIn = e._creatorFuncLinkIn;
            _creatorFuncLinkOut = e._creatorFuncLinkOut;
            _creatorFuncLinkInOut = e._creatorFuncLinkInOut;
            _creatorFuncDataOut = e._creatorFuncDataOut;
            return *this;
        }

        std::string _classname;
        std::string _namespace;
        std::string _templateName;
        CreatFunc_BaseDataLinkIn _creatorFuncLinkIn;
        CreatFunc_BaseDataLinkOut _creatorFuncLinkOut;
        CreatFunc_BaseDataLinkInOut _creatorFuncLinkInOut;
        CreatFunc_BaseDataDataOut _creatorFuncDataOut;
    };

public:
    typedef std::map<std::string, std::map<std::string, LinkClassEntry> > EntryMap;

    static LinkFactory* getInstance();

    static const EntryMap & getEntries() {
        return getInstance()->m_data_entries;
    }

    static core::BaseDataLinkIn * create_link_in(const CreatorLink & link_ars,const char * name,const char * help,core::BaseLinkContainer * owner) {
        LinkClassEntry * entry = getEnty(link_ars);
        if (entry==NULL) {
            std::cerr << "Error class "  << link_ars._className << " is not registered for template = " << link_ars._templateName << std::endl;
            return NULL;
        }

        return entry->_creatorFuncLinkIn(core::BaseLink::InitLink (name,help,owner));
    }


//    BaseNode * createObject(const ClassEntry & entry, BaseObjectDescription * desc) {
//        BaseNode *  res = createObject(entry);

//        for (auto it=desc->attributes.cbegin();it!=desc->attributes.cend();it++) {
//            res->setAttribute(it->first.c_str(),it->second.c_str());
//        }

//        return res;
//    }

private:

    void addData(const std::string & class_name,const std::string & name_space,const std::string & templateName,
                 LinkClassEntry::CreatFunc_BaseDataLinkIn creatorFunc_link_in,
                 LinkClassEntry::CreatFunc_BaseDataLinkOut creatorFunc_link_out,
                 LinkClassEntry::CreatFunc_BaseDataLinkInOut creatorFunc_link_inout,
                 LinkClassEntry::CreatFunc_BaseDataDataOut creatorFunc_dataout) {
        auto it = m_data_entries.find(templateName);
        if (it!=m_data_entries.cend()) {
            std::map<std::string, LinkClassEntry> & class_template_data = m_data_entries[class_name];

            auto it_template = class_template_data.find(templateName);
            if (it_template!=class_template_data.cend()) {
                std::cerr << "Error " << class_name << " has already registered template " << templateName << std::endl;
            }

            class_template_data[templateName] = LinkClassEntry(class_name,name_space,templateName,
                                                               creatorFunc_link_in,creatorFunc_link_out,creatorFunc_link_inout,creatorFunc_dataout);
        } else {
            m_data_entries[class_name][templateName] = LinkClassEntry(class_name,name_space,templateName,
                                                                      creatorFunc_link_in,creatorFunc_link_out,creatorFunc_link_inout,creatorFunc_dataout);
        }
    }

    static LinkClassEntry * getEnty(const CreatorLink & link_ars) {
        auto it = getInstance()->m_data_entries.find(link_ars._className);
        if (it == getInstance()->m_data_entries.cend()) return NULL;

        auto it_template = it->second.find(link_ars._templateName);
        if (it_template == it->second.end()) return NULL;

        return &it_template->second;
    }

private:
    EntryMap m_data_entries;

    LinkFactory() {}

};

class LinkRegisterFactory {
public:

    LinkRegisterFactory(const std::string& /*description*/) {}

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
    LinkRegisterFactory& add() {
        std::string name = core::helper::NameDecoder::decodeClassName(typeid(RealObject));
        std::string name_space = core::helper::NameDecoder::decodeNamespaceName(typeid(RealObject));
        std::string templateName = core::helper::NameDecoder::decodeTemplateName(typeid(RealObject));

        LinkFactory::getInstance()->addData(name,name_space,templateName,
                                            &create_link_in<RealObject>,
                                            &create_link_out<RealObject>,
                                            &create_link_inout<RealObject>,
                                            &create_data_out<RealObject>);

        return *this;
    }

    operator int() { return 0; }

};

}
