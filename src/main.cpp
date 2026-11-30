#include "game.hpp"
#include <iostream>
using namespace std;

#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char **argv) {
    // hides terminal cursor
    cout << "\033[?25l";

    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    #endif
    mainMenuLoop();
    return 0;
}
