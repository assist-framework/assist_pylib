#include <ros2/python/Ros2Python.h>
//#include <ncurses.h>
//#include <stdio.h>
#include <thread>
#include <unistd.h>
#include <termios.h>
#include <ros2/flow/helper/Scheduler.h>
#include <ros2/flow/helper/PluginRepository.h>

namespace ros2::python {

int getch() {
        int buf = 0;
        struct termios old;// = {0,0,0,0,0,0,0,0,0};
        if (tcgetattr(0, &old) < 0)
                perror("tcsetattr()");
        old.c_lflag &= ~ICANON;
        old.c_lflag &= ~ECHO;
        old.c_cc[VMIN] = 1;
        old.c_cc[VTIME] = 0;
        if (tcsetattr(0, TCSANOW, &old) < 0)
                perror("tcsetattr ICANON");
        if (read(0, &buf, 1) < 0)
                perror ("read()");
        old.c_lflag |= ICANON;
        old.c_lflag |= ECHO;
        if (tcsetattr(0, TCSADRAIN, &old) < 0)
                perror ("tcsetattr ~ICANON");

        return (buf);
}

static void python_terminal() {
    std::vector<std::string> history;
    unsigned id=0,left=0;

    while (true) {
        std::string str;

        std::cout << ">>>" << std::flush;
        while (true) {
            int c = getch();

            if (c==27) {
                int code1 = getch();
                if (code1 == 91) { // arrow keys
                    int code2 = getch();
                    if (code2 == 65) { // key up
                        if (id) id--;
                        if (id<history.size()) str = history[id];
                    } else if (code2 == 66) { // key up
                        if (history.empty() || id>=history.size()-1) {
                            id = history.size();
                            str.clear();
                        } else {
                            id++;
                            str = history[id];
                        }
                    } else if (code2 == 68) { // key left
                        if (left<str.size()) left++;
                    } else if (code2 == 67) { // key right
                        if (left) left--;
                    } else if (code2 == 51) { // nothing it's for suppr
                    } else if (code2 == 70) {
                        left=0;
                    } else if (code2 == 72) {
                        left=str.size();
                    } else std::cout << "CODE1:" << code2 << std::endl;
                } //else std::cout << "PLOP:" << code1 << std::endl;
            } else if (c == 127) { // backspace
                if (!str.empty() && left<str.size())
                    str.erase(str.size()-left-1,1);
            } else if (c == 126) { // suppr
                if (!str.empty() && left>0) {
                    str.erase(str.size()-left,1);
                    left--;
                }
            } else if (c == 10) break;
            else str.insert(str.length()-left, 1, c);

            printf("\33[2K\r");// clear line
            std::cout << "\r>>>" << str;
            for (unsigned i=0;i<left;i++) std::cout << "\033[1D"; // shift cursor
            std::cout << std::flush;
        }

        history.push_back(str);
        id=history.size();
        left=0;

        std::cout << std::endl;
        Ros2Python::executeCommand(str);
    }
}

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    ros2::flow::helper::PluginRepository::registerPlugin("ros2_python");

    if (! Py_IsInitialized())
        Ros2PythonModule::initModule();

    if (PyErr_Occurred()) {
        PyErr_PrintEx(0);
        PyErr_Clear(); // this will reset the error indicator so you can run Python code again
    }

    //key listener thread
//    new std::thread([=]() {
//        python_terminal();
//    });
}

}
