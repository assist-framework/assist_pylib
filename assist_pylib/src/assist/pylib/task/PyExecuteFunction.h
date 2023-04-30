#pragma once

#include <assist/pylib/Ros2Python.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/helper/FileRepository.h>
#include <sys/stat.h>
#include <assist/pylib/Ros2Python.h>
#include <assist/core/type/FileName.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::python {

class PyFunctionArgument {
public:

    friend std::istream& operator >> ( std::istream& in, PyFunctionArgument & d) {
        std::string tempVal;
        d.m_types.clear();

        while(std::getline(in, tempVal, ',')) {
            d.m_types.push_back(tempVal.substr(tempVal.find_first_not_of(" ")));
        }
        return in;
    }

    friend std::ostream& operator << ( std::ostream& out, const PyFunctionArgument & d) {
        for (unsigned i=0;i<d.m_types.size();i++) {
            out << d.m_types[i] ;
            if(i<(d.m_types.size()-1))
                out << ", ";
        }
        return out;
    }

    void addType(const std::string & type) {
        m_types.push_back(type);
    }

    void delType(unsigned i) {
        m_types.erase(m_types.begin()+i);
    }

    const std::vector<std::string>& getTypes() const {
        return m_types;
    }

private:
    std::vector<std::string> m_types;
};

class DataPyFunction : public core::ParametricContainer {
public:

    core::Params<std::string> d_module;
    core::Params<std::string> d_function;

    friend std::istream& operator >> ( std::istream& in, DataPyFunction & d) {
        d.d_function.setValue(std::string(std::istreambuf_iterator<char>(in), {}));
        return in;
    }

    friend std::ostream& operator << ( std::ostream& out, const DataPyFunction & d) {
        out << d.d_function.getValue();
        return out;
    }

    DataPyFunction()
    : d_module(initParams(&d_module,std::string("__main__"), "module","Filename of the script"))
    , d_function(initParams(&d_function,"function","Filename of the script")) {}

    void setFunction(assist::python::ModuleCommand c) {
        d_function.setValue(c.toString());
    }

    std::string getFunctionName() const {
        return d_function.getValue();
    }

    assist::python::ModuleCommand getFunction() const {
        return Ros2Python::getPyFunction(d_function.getValue().c_str(),d_module.getValue().c_str());
    }

    const std::string & getModule() const {
        return d_module.getValue();
    }

    void setModule(const char * m) {
        d_module.setValue(m);
    }

};

class PyExecuteFunction : public assist::core::TaskNode {
public:

    Signal d_signal;
    Params<PyFunctionArgument> p_in_args;
    Params<PyFunctionArgument> p_inout_args;
    Params<PyFunctionArgument> p_out_args;

//    Params<DataPyFunction> d_function;

    PyExecuteFunction()
    : d_signal(initLink(&d_signal,"signal","Filename of the script"))
    , p_in_args(initParams(&p_in_args,"input","types of input params"))
    , p_inout_args(initParams(&p_inout_args,"inout","types of inout params"))
    , p_out_args(initParams(&p_out_args,"ouput","types of output params"))
//    , d_function(initParams(&d_function,"function","Link to funciton"))
    {
//        installTask({ &d_signal }, std::bind(&PyExecuteFunction::execute,this))
//        .addPolicy<core::TaskPolicy_Required>(std::list<core::BaseLink*>{&d_function});

        p_in_args.addCallback([&](){
            auto it=getInputLinks().cbegin();
            unsigned i=0;
            while (it!=getInputLinks().cend() && i<p_in_args.getValue().getTypes().size()) {
                std::cout << "IN LOOP" << std::endl;
                bool same_type = core::helper::NameDecoder::decodeFullName((*it)->getTypeInfo()) == p_in_args.getValue().getTypes()[i];
                std::cout << core::helper::NameDecoder::decodeFullName((*it)->getTypeInfo()) << " vs "  << p_in_args.getValue().getTypes()[i] << " ==> " << same_type << std::endl;
                if (!same_type) break;
                it++;
                i++;
            }
            std::cout << "CREATE AT INDEX" << i << std::endl;

            std::vector<core::BaseDataLinkIn*> m_to_delete;
            for (;it!=getInputLinks().cend();it++)
                m_to_delete.push_back(*it);

            std::cout << "TO DELETE INPUT = " << m_to_delete.size() << std::endl;
            for (unsigned i=0;i<m_to_delete.size();i++)
                unregisterInputLink(m_to_delete[i]);

            for (;i<p_in_args.getValue().getTypes().size();i++) {
                std::cout << "CREATE " << p_in_args.getValue().getTypes()[i] << std::endl;

            }


//            for (unsigned i=p_in_args.getValue().getTypes().size();i++) {

//            }
        });
    }

    void execute ()	{
//        d_function.getValue().getFunction().execute();
    }
};

}
