#pragma once

#include <assist/core/type/Vec.h>
#include <assist/core/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/core/Context.h>
#include <assist/pylib/Ros2Python.h>
#include <unistd.h>
#include <fcntl.h>
#include <fstream>

#define BUFFER_SIZE 4086

namespace assist::pylib {

class PythonTerminal : public visual::BaseCustomGUI {
public:

    PythonTerminal() {
//        m_bottom_height = 200;
        m_height = 600;//ImGui::GetContentRegionAvail().y - m_bottom_height;
        m_id = 0;
        m_buf.resize(BUFFER_SIZE);
        m_ask_focus = false;
        m_ask_scroll = false;
    }

    void draw() {

//        ImGui::BeginChild("PythonTerminal");
//        float w = ImGui::GetContentRegionAvail().x;

        visual::Splitter("##PythonSplitter", false, 4.0f, &m_height, &m_bottom_height, 200.0f, 100.0f);
        m_bottom_height=ImGui::GetContentRegionAvail().y - m_height - 10;

        ImGui::BeginChild("PythonLog", ImVec2(0, m_height),true);
            showTerminal();
        ImGui::EndChild();
//        ImGui::SameLine();

        ImGui::BeginChild("PythonCommand", ImVec2(0, m_bottom_height),true);
            showCommand();
        ImGui::EndChild();

//        ImGui::EndChild();



    }

    void showTerminal() {
        ImGui::Text("%s",m_terminal.str().c_str());

        if (m_ask_scroll) {
            ImGui::SetScrollHereY(1.0f);
            m_ask_scroll = false;
        }
    }

    void showCommand() {
        ImGuiInputTextFlags input_text_flags = ImGuiInputTextFlags_NoHorizontalScroll | ImGuiInputTextFlags_AllowTabInput;
        ImVec2 size(ImGui::GetContentRegionAvail().x,m_bottom_height-20);


        if (ImGui::GetIO().KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_Enter)) {
            execute();
            m_buf.clear();
            m_buf.resize(BUFFER_SIZE);
            ImGui::InputTextMultiline("PythonHistory", m_buf.data(), 0, size, input_text_flags);
            m_ask_focus = true;
            m_ask_scroll = true;
            return;
        }

        if (m_ask_focus) {
            ImGui::SetKeyboardFocusHere(0); // Auto focus previous widget
            m_ask_focus=false;
        }

        if (ImGui::GetIO().KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_UpArrow)) {
            if (m_id) m_id--;
            if (m_id<m_history.size()) {
                m_buf.clear();
                m_buf.resize(BUFFER_SIZE);
                strncpy(m_buf.data(),m_history[m_id].data(),m_history[m_id].size());
            }
            m_ask_focus = true;
            ImGui::InputTextMultiline("PythonHistory", m_buf.data(), 0, size, input_text_flags);
        } else if (ImGui::GetIO().KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_DownArrow)) {
            if (m_history.empty() || m_id>=m_history.size()-1) {
                m_id = m_history.size();
                m_buf.clear();
                m_buf.resize(BUFFER_SIZE);
            } else {
                m_id++;
                m_buf.clear();
                m_buf.resize(BUFFER_SIZE);
                strncpy(m_buf.data(),m_history[m_id].data(),m_history[m_id].size());
            }
            m_ask_focus = true;
            ImGui::InputTextMultiline("PythonHistory", m_buf.data(), 0, size, input_text_flags);
        } else {
            ImGui::InputTextMultiline("PythonEdit", m_buf.data(), m_buf.size(), size, input_text_flags);
        }
    }

    void execute() {

        m_terminal << "$ " <<  m_buf.data() << std::endl;

        // redirect the log to catch C style print
        std::string file("/tmp/assist_log");
//        file += this;

//        int ofd = fileno(stdout);
        int saved_stdout = dup(1);
        int saved_stderr = dup(2);
//        printf("PREV OUT = %d\n",saved_stdout);
//        printf("PREV ERR = %d\n",saved_stderr);

        fflush(stdout);
        fflush(stderr);

        int log = open(file.c_str(), O_WRONLY | O_TRUNC | O_CREAT, S_IRUSR | S_IRGRP | S_IWGRP | S_IWUSR);
        dup2(log, STDOUT_FILENO);
        dup2(log, 1);
        dup2(log, 2);


//        std::streambuf* old_cout = std::cout.rdbuf();
//        std::streambuf* old_cerr = std::cerr.rdbuf();
//        std::streambuf* old_clog = std::clog.rdbuf();
//        std::ifstream filecpp("/tmp/assist_log");


//        std::cout.rdbuf( filecpp.rdbuf() );
//        std::cerr.rdbuf( filecpp.rdbuf() );
//        std::clog.rdbuf( filecpp.rdbuf() );

        python::Ros2Python::executeCommand(m_buf.data());

//        // Restore old cout.
//        std::cout.rdbuf( old_cout );
//        std::cerr.rdbuf( old_cerr );
//        std::clog.rdbuf( old_clog );

        fflush(stdout);
        fflush(stderr);

        //read the file to osstream
        std::string line;
        std::ifstream inFile;
        inFile.open(file.c_str());
        while(getline(inFile, line))
            m_terminal<<line<<"\n";

        close(log);

        dup2(saved_stdout, 1);
        dup2(saved_stderr, 2);
        close(saved_stdout);
        close(saved_stderr);

        m_history.push_back(m_buf.data());
        m_id=m_history.size();

        fflush(stdout);
        fflush(stderr);
    }

private:
    std::vector<char> m_buf;
    float m_height,m_bottom_height;
    std::stringstream m_terminal;
    std::vector<std::string> m_history;
    unsigned m_id;
    bool m_ask_focus;
    bool m_ask_scroll;
};

}
