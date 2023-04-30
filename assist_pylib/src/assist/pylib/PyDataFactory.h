#pragma once

#include <string>
#include <vector>
#include <iostream>
#include <assist/core/model/Base.h>
#include <assist/core/helper/NameDecoder.h>
#include <assist/core/model/DataNode.h>
#include <assist/core/model/links/BaseLinks.h>
#include <assist/core/model/links/DataLinks.h>

namespace assist::pylib {

//class BaseObjectDescription {
//public:
//     std::string className;
//     std::string templateName;
//     std::map<std::string, std::string> attributes;

//     void setAttribute(const std::string name, const std::string val) {
//        attributes[name] = val;
//     }

//	 std::string getAttribute(const std::string name) const {
//		 std::map<std::string, std::string>::const_iterator it;
//	 	if((it = attributes.find(name)) != attributes.cend())
//        	return it->second;
//		 else
//		 	return std::string("");
//     }

//};

class PyClassEntry {
public:
    typedef std::function<core::BaseDataLinkIn*(const char * name, const char * help)> CreatFunc_BaseDataLinkIn;
    typedef std::function<core::BaseDataLinkOut*(const char * name, const char * help)> CreatFunc_BaseDataLinkOut;
    typedef std::function<core::BaseDataLinkInOut*(const char * name, const char * help)> CreatFunc_BaseDataLinkInOut;
    typedef std::function<core::BaseDataLinkContainer*(const char * name, const char * help,core::BaseLinkContainer * owner)> CreatFunc_BaseDataDataOut;

    PyClassEntry() {}

    PyClassEntry(const PyClassEntry & c)
    : _classname(c._classname)
    , _namespace(c._namespace)
    , _templateName(c._templateName)
    , _creatorFuncLinkIn(c._creatorFuncLinkIn)
    , _creatorFuncLinkOut(c._creatorFuncLinkOut)
    , _creatorFuncLinkInOut(c._creatorFuncLinkInOut)
    , _creatorFuncDataOut(c._creatorFuncDataOut) {}

    PyClassEntry(const std::string & name, const std::string & name_space, const std::string & templateName,
                 CreatFunc_BaseDataLinkIn f_in,CreatFunc_BaseDataLinkOut f_out,CreatFunc_BaseDataLinkInOut f_inout,CreatFunc_BaseDataDataOut f_dataout)
    : _classname(name)
    , _namespace(name_space)
    , _templateName(templateName)
    , _creatorFuncLinkIn(f_in)
    , _creatorFuncLinkOut(f_out)
    , _creatorFuncLinkInOut(f_inout)
    , _creatorFuncDataOut(f_dataout) {}

    PyClassEntry & operator=(const PyClassEntry & e) {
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

class PyDataFactory {
    friend class Context;
    friend class RegisterObject;

public:
    typedef std::map<std::string,std::map<std::string, PyClassEntry> > EntryMap;

    static PyDataFactory* getInstance();

    const EntryMap & getEntries() { return m_entries; }


//    core::BaseDataLinkIn * create_link_in(const ClassEntry & entry) {
//        BaseNode *  res = entry._creatorFunc();
//        if (res == NULL) return NULL;

//        res->m_className = entry._classname;
//        res->m_templateName = entry._templateName;
//        res->setName(entry._classname + std::to_string((long)res));

//        return res;
//    }

private:

    void addData(const std::string & class_name,const std::string & name_space,const std::string & templateName,
                 PyClassEntry::CreatFunc_BaseDataLinkIn creatorFunc_link_in,
                 PyClassEntry::CreatFunc_BaseDataLinkOut creatorFunc_link_out,
                 PyClassEntry::CreatFunc_BaseDataLinkInOut creatorFunc_link_inout,
                 PyClassEntry::CreatFunc_BaseDataDataOut creatorFunc_dataout) {
//        auto it = m_data_entries.find(class_name);
//        if (it!=m_entries.cend()) {
//            std::map<std::string,ClassEntry > & creationMap = it->second;
//            auto it_template = creationMap.find(templateName);
//            if (it_template!=creationMap.cend()) {
//                std::cerr << "Error " << class_name << " is already registered for template" << templateName << std::endl;
//            }

//            creationMap[templateName] = ClassEntry(class_name,name_space,templateName,creatorFunc);
//        } else {
//            m_entries[class_name][templateName] = ClassEntry(class_name,name_space,templateName,creatorFunc);
//        }
    }

//    BaseNode * createObject(BaseObjectDescription* arg) {
//        auto it = m_entries.find(arg->className);
//        if (it == m_entries.cend()) {
//            std::cerr << "Error class "  << arg->className << " is not registered" << std::endl;
//            return NULL;
//        }

//        std::map<std::string,ClassEntry> & entry = it->second;

//        if (arg->templateName.empty()) {
//            return createObject(entry.cbegin()->second,arg);
//        }

//        auto it_template = entry.find(arg->templateName);

//        if (it_template == entry.cend()) {
//            std::cerr << "Error : " << arg->className << " has no template " << arg->templateName << " registered " << std::endl;
//            return NULL;
//        }

//        return createObject(it_template->second,arg);
//    }


//    BaseNode * createObject(const ClassEntry & entry, BaseObjectDescription * desc) {
//        BaseNode *  res = createObject(entry);

//        for (auto it=desc->attributes.cbegin();it!=desc->attributes.cend();it++) {
//            res->setAttribute(it->first.c_str(),it->second.c_str());
//        }

//        return res;
//    }

private:
    EntryMap m_entries;

    PyDataFactory() {}

};

class PyDataRegisterObject {
public:

    PyDataRegisterObject(const std::string& /*description*/) {}

    template<class T>
    static core::BaseDataLinkIn * create_link_in(const char * name, const char * help) {
        return new DataLinkIn<T>(name,help);
    }

    template<class T>
    static core::BaseDataLinkOut * create_link_out(const char * name, const char * help) {
        return new DataLinkOut<T>(name,help);
    }

    template<class T>
    static core::BaseDataLinkInOut * create_link_inout(const char * name, const char * help) {
        return new DataLinkInOut<T>(name,help);
    }

    template<class T>
    static core::BaseDataLinkContainer * create_data_out(const char * name, const char * help,core::BaseLinkContainer * owner) {
        return new DataOut<T>(typename core::DataLinkContainer<T>::InitData(name,help,owner));
    }

    template<class RealObject>
    PyDataRegisterObject& add() {
        std::string name = core::helper::NameDecoder::decodeClassName(typeid(RealObject));
        std::string name_space = core::helper::NameDecoder::decodeNamespaceName(typeid(RealObject));
        std::string templateName = core::helper::NameDecoder::decodeTemplateName(typeid(RealObject));

        PyDataFactory::getInstance()->addData(name,name_space,templateName,
                                              &create_link_in<RealObject>,
                                              &create_link_out<RealObject>,
                                              &create_link_inout<RealObject>,
                                              &create_data_out<RealObject>);

        return *this;
    }

    operator int() { return 0; }

};

}
