#pragma once

#include <assist/pylib/Ros2Python.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/helper/FileRepository.h>
#include <sys/stat.h>
#include <assist/pylib/Ros2Python.h>
#include <assist/core/type/FileName.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::python {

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
    , d_function(initParams(&d_function,"function","Filename of the script"))	{
//        d_function.addCallback([&](){
//            std::cout << "Function changed " << d_function.getValue() << std::endl;;
//        });
	}

    void setFunction(assist::python::ModuleCommand c) {
        m_function = c;
        d_function.setValue(m_function.toString());
    }

    std::string getFunctionName() const {
        return d_function.getValue();
    }

    const assist::python::ModuleCommand & getFunction() const {
        if (! m_function.isValid()) {
            m_function = Ros2Python::getPyFunction(d_function.getValue().c_str(),d_module.getValue().c_str());
        }

        return m_function;
    }

    const std::string & getModule() const {
        return d_module.getValue();
    }

    void setModule(const char * m) {
        d_module.setValue(m);
    }

private:
    mutable assist::python::ModuleCommand m_function;
};

}
