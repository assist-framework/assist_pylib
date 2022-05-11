#include <ros2/python/Ros2Python.h>
//#include <ncurses.h>
//#include <stdio.h>
#include <thread>
#include <unistd.h>
#include <termios.h>

//#define KEY_UP 72
//#define KEY_DOWN 80
//#define KEY_LEFT 77
//#define KEY_RIGHT 75


namespace ros2::python {


static std::vector<std::string> m_commands;
static unsigned m_history=0;
//static bool s_running;
static std::string writing;

void sig_ha(int signum) {
//    std::cout << "SIG ACTION" << std::endl;
    exit(0);
}

int getch() {
        int buf = 0;
        struct termios old = {0};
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


static int initPlugin() {

    if (! Py_IsInitialized())
        Ros2PythonModule::initModule();

//    //key listener thread
//    new std::thread([=]() {
//        int i = 0;

//        while( 1 ) {
//        initscr();
//        raw();
//        keypad( stdscr, TRUE );
//        noecho();
//         i = getch();

//         mvprintw( 0, 0, "%d    ", i );
//         getch();
//         endwin();
//        }


//    });


//    //key listener thread
//    new std::thread([=]() {
//        while (true) {
//            std::string str="";
//            std::cout << ">>> ";
//            bool read_line = true;

//            while (read_line) {
////                    char c = getch();

////                    std::cout << "char c" << c << std::endl;

////                    switch(c) {
////                    case KEY_UP:
////                        std::cout << std::endl << "Up" << std::endl;//key up
////                        break;
////                    case KEY_DOWN:
////                        std::cout << std::endl << "Down" << std::endl;   // key down
////                        break;
////                    case KEY_LEFT:
////                        std::cout << std::endl << "Right" << std::endl;  // key right
////                        break;
////                    case KEY_RIGHT:
////                        std::cout << std::endl << "Left" << std::endl;  // key left
////                        break;
////                    default:
////                        std::cout << std::endl << "NULL" << std::endl;  // any other key
////                        break;
////                    }
////                    if (c == '\n') read_line=false;
////                    else str += c;
//            }

//            executeCommand(str);
//        }
//    });

//    Ros2Python::initPythonContext();


//    //key listener thread
//    new std::thread([=]() {
//        while (true) {
//            std::string str="";
//            std::cout << ">>> ";
//            bool read_line = true;

//            while (read_line) {
//                char c = getchar();

//                std::cout << "char c" << c << std::endl;

//                if (c == '\n') read_line=false;
//                else str += c;
//            }

//            std::cout << "str" << std::endl;
////            executeCommand(str);
//        }
//    });


    //key listener thread
    new std::thread([=]() {
        struct sigaction newact, old;
        newact.sa_handler = sig_ha;
////        sigemptyset(&newact.sa_mask);
////        newact.sa_flags = 0;
        sigaction(SIGINT,&newact,&old);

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
                            if (id>=history.size()-1) {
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
                        } //else std::cout << "CODE1:" << code2 << std::endl;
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
                else str += c;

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
//        sigaction(SIGINT,&old,&newact);
    });

    return 0;
}

int init =initPlugin();

}
