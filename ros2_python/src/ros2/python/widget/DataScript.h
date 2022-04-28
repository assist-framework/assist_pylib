#pragma once

#include <ros2/python/Ros2Python.h>
#include <sofa/core/objectmodel/BaseObject.h>
#include <sofa/core/objectmodel/DataFileName.h>
#include <sofa/simulation/AnimateEndEvent.h>
#include <sofa/simulation/AnimateBeginEvent.h>
#include <iostream>
#include <fstream>
#include <string>

namespace sofa {

namespace sofaterminal {

class DataScript {
public:

    DataScript() : m_function(std::bind(&DataScript::doNothing,this)) {}

    DataScript(std::function<void()> f) : m_function(f) {}

    friend std::istream& operator >> ( std::istream& in, DataScript & d) {
        d.m_script = std::string(std::istreambuf_iterator<char>(in), {});

//        std::string line;
//        while (std::getline(in, line)) {
//            d.m_script.append(line).append("\n");
//        }
        return in;
    }

    friend std::ostream& operator << ( std::ostream& out, const DataScript & d) {
        out << d.m_script;
        return out;
    }

    const std::string & getScript() const {
        return m_script;
    }

    void setScript(const std::string & script) {
        m_script = script;
    }

    void runScript() const {
        m_function();
    }

    // trim from start
    static inline std::string &ltrim(std::string &s) {
        s.erase(s.begin(), std::find_if(s.begin(), s.end(),
                std::not1(std::ptr_fun<int, int>(std::isspace))));
        return s;
    }

    // trim from end
    static inline std::string &rtrim(std::string &s) {
        s.erase(std::find_if(s.rbegin(), s.rend(),
                std::not1(std::ptr_fun<int, int>(std::isspace))).base(), s.end());
        return s;
    }

    // trim from both ends
    static inline void trim(std::string &s) {
        s = ltrim(rtrim(s));
    }

private:
    std::string m_script;
    std::function<void()> m_function;

    void doNothing() {}
};

}

}
