#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ros2/python/Ros2Python.h>

namespace sofa {

namespace sofaterminal {

class DataTerminal {
public:

    DataTerminal() {}

    friend std::istream& operator >> ( std::istream& in, DataTerminal & str) {
        std::string token;
        while (std::getline(in, token)) {
            trim(token);
            str.m_history.push_back(token);
        }

        return in;
    }

    friend std::ostream& operator << ( std::ostream& out, const DataTerminal &  ) { return out; }

    void addHistory(const std::string & s) {
        m_history.push_back((s));
    }

    const std::string & getCommand() const {
        return m_history.back();
    }

    const std::vector<std::string> & getHistory() const {
        return m_history;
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
    std::vector<std::string> m_history;
};

}

}
