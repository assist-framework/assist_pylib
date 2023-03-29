#pragma once

#include <assist/pylib/Ros2Python.h>
#include <iostream>
#include <fstream>
#include <string>

namespace assist::python {

class DataScript {
public:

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

    void execute() const {
        Ros2Python::executeCommand(m_script);
    }

private:
    std::string m_script;
};

}
