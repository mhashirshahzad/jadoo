#include "game.hpp"
#include <windows.h>
#include <iostream>
using namespace std;

int main(int argc, char **argv) {
    // hides terminal cursor
    cout << "\033[?25l";

    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    #endif
    mainMenuLoop();
    return 0;
}
