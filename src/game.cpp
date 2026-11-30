#include <iostream>


#include "audio.hpp"
#include "levels.hpp"
#include "game.hpp"
#include "fx.hpp"
#include "input.hpp"

#include "lib/myconsole.h"

using namespace std;

// buffer system to prevent flickering
// [y][x] is the system blame @hashir not me 
char prevBuffer[500][500] = {{'\0'}}; // edited it to 500 by 500
char newBuffer[500][500] = {{'\0'}};

void mainMenuLoop() {
    
    bool shouldRun = true;

    int prevCols = 0, prevLines = 0;
    int newCols = 0, newLines = 0;
    int playerXPos = 10; int playerYPos = 10; // off-screen doesn't draw;
    int keys = 0;

    while (shouldRun) {
        GetMaxWindowSize(newCols, newLines);
        
        // if window is resized we have to do this :/
        if (newCols != prevCols || newLines != prevLines) {
            ClearScreen();

            resetBuffer(prevBuffer, newLines, newCols);        
            
            prevCols = newCols;
            prevLines = newLines;
        }

        resetBuffer(newBuffer, newLines, newCols);        
        PlaceCursor(1, 1); // was (0,0) test changed it 

        newBuffer[playerYPos][playerXPos] = ' ';
        int key = handleMainMenuInput(playerXPos, playerYPos, shouldRun);

        if (key <= -200 && key >= -205) { 
            shouldRun = false;
            currentLevelIndex = key + 205;
            gameLoop();
        } 
        paintMainMenu(newBuffer);
        newBuffer[playerYPos][playerXPos] = '@';

        renderBuffer(prevBuffer, newBuffer, playerXPos, playerYPos, true);
        updateFx(prevBuffer);
        cout.flush();
        ConsoleSleep(16.67f);
    }
    ClearScreen();
    resetBuffer(prevBuffer,newLines, newCols);
    resetBuffer(newBuffer,newLines, newCols);
    
}

void gameLoop() {

    bool shouldRun = true;


    int prevCols = 0, prevLines = 0;
    int newCols = 0, newLines = 0;
    int keysObtained = 0;
    
    
    int playerXPos = 1, playerYPos = 1;
    changeCurrentLevel(levels[currentLevelIndex], playerXPos, playerYPos);
    ClearScreen();
    startPlayingBGMusic();

    while (shouldRun) {
        GetMaxWindowSize(newCols, newLines);
        
        // if window is resized we have to do this :/
        if (newCols != prevCols || newLines != prevLines) {
            ClearScreen();

            resetBuffer(prevBuffer, newLines, newCols);        
            
            prevCols = newCols;
            prevLines = newLines;
        }

        resetBuffer(newBuffer, newLines, newCols);        
        PlaceCursor(1, 1); // was (0,0) test changed it 

        int keyCode = handleInput(playerXPos, playerYPos, keysObtained, shouldRun, currentLevelIndex);

        if (keyCode == -200) {
            ClearScreen();
            resetBuffer(prevBuffer,newLines, newCols);
            resetBuffer(newBuffer,newLines, newCols);
        }


        paintMap(playerXPos, playerYPos, newBuffer);
        paintUI(keyCode, newBuffer, keysObtained);

        renderBuffer(prevBuffer, newBuffer, playerXPos, playerYPos);
        updateFx(prevBuffer);
        cout.flush();
        ConsoleSleep(16.67f);
    }

    mainMenuLoop();
    
}

void paintMap(int &playerXPos, int &playerYPos, char newBuffer[500][500]) {
    for (int i = 0; i < currentLevelSize; i++) {
        for (int j = 0; j < currentLevelSize; j++) {
            newBuffer[i][j] = currentLevel[i][j];
        }
    }    
    newBuffer[playerYPos][playerXPos] = '@';
    
}

void paintMainMenu(char newBuffer[500][500]) {
    int cols = 0, lines = 0;
    GetMaxWindowSize(cols, lines);
    int top = 3, bottom = lines - 3;

    int centerCol = cols / 2;
    int centerLine = lines  / 2;

    // Top border
    newBuffer[top][0] = '\1';
    newBuffer[top][cols - 1] = '\2';

    // Bottom border
    newBuffer[bottom][0] = '\3';
    newBuffer[bottom][cols - 1] = '\4';

    // Side borders
    for (int i = top + 1; i < bottom; i++) {
        newBuffer[i][0] = '|';
        newBuffer[i][cols - 1] = '|';
    }

    // fill bottom and top
    for(int c = 1; c <= cols - 2; c++) {
        // top and bottom need -
        newBuffer[top][c] = '-';
        newBuffer[bottom][c] = '-';
    }

    // centered jadoo text
    char strTitle[20] = "Jadoo - A Maze game"; // size is 19, w/o \0
    for (int c = centerCol - 10; c < centerCol + 10; c++) {
        newBuffer[top - 1][c] = strTitle[c - centerCol + 10];
    }

    char strQuit[18] = "press 'q' fo quif"; 
    for (int c = centerCol - 9; c < centerCol + 9; c++) {
        newBuffer[bottom + 1][c] = strQuit[c - centerCol + 9];
    }
    
    char strLevel[42] = "Fouch a number fo choose a level fo play"; 
    for (int c = centerCol - 21; c < centerCol + 21; c++) {
        newBuffer[bottom - 1][c] = strLevel[c - centerCol + 21];
    }

    int levelNumberDiff =  (cols - 2) / 7;

    newBuffer[centerLine][levelNumberDiff] = '1';
    newBuffer[centerLine][levelNumberDiff * 2] = '2';
    newBuffer[centerLine][levelNumberDiff * 3] = '3';
    newBuffer[centerLine][levelNumberDiff * 4] = '4';
    newBuffer[centerLine][levelNumberDiff * 5] = '5';
    newBuffer[centerLine][levelNumberDiff * 6] = '6';
        
}

void paintUI(int keyCode, char newBuffer[500][500], int &keysObtained) {
    int cols = 0, lines = 0;
    GetMaxWindowSize(cols, lines);

    // renaming for ease
    int top = lines - 3;
    int mid = lines - 2;
    int bottom = lines - 1;

    // Top border
    newBuffer[top][0] = '\1';
    newBuffer[top][cols - 1] = '\2';

    // Bottom border
    newBuffer[bottom][0] = '\3';
    newBuffer[bottom][cols - 1] = '\4';

    // Side borders
    newBuffer[mid][0] = '|';
    newBuffer[mid][cols - 1] = '|';

    // fill bottom, top and mid
    for(int c = 1; c <= cols - 2; c++) {
        // top and bottom need -
        newBuffer[top][c] = '-';
        newBuffer[bottom][c] = '-';
        // middle will need text later
        newBuffer[mid][c] = ' ';
    }

    char str[100] = "Keys obfained: b / Key pressed: c";

    for (int c = 1; c <= cols - 2 && str[c - 1] != '\0'; c++) {
        newBuffer[mid][c] = str[c - 1];
    }

    newBuffer[mid][16] = keysObtained;
    newBuffer[mid][33] = keyCode;
    
    
}

void renderBuffer(char prevBuffer[500][500], char newBuffer[500][500], int & playerXPos, int &playerYPos, bool isMainMenu) {
    int cols = 0, lines = 0;
    GetMaxWindowSize(cols, lines);
    // renaming for ease
    int top = lines - 3, mid = lines - 2, bottom = lines - 1;

    for (int i = 0; i < lines && i < 500; i++) {
        for (int j = 0; j < cols && j < 500; j++) {

            char newChar = newBuffer[i][j];
            char prevChar = prevBuffer[i][j];

            if (newChar == prevChar)
                ; // skip drawing

            else 
                specialDraw(newChar, j, i);

            // fixes the UI to render an integer instead of the character :o
            if (i == mid && j == 16 && !isMainMenu) {
                PlaceCursor(j + 1, i + 1);
                cout << (int)newChar;
            }

            prevBuffer[i][j] = newBuffer[i][j];
        }
    }
}

void resetBuffer(char buffer[500][500], int newLines, int newCols, char resetWith) {
    for (int i = 0; i < newLines; i++)
        for (int j = 0; j < newCols; j++)
            buffer[i][j] = resetWith;
}

void specialDraw(char newChar, int j, int i) {
    
    switch (newChar) {
        case '@':
            PrintColoredCharAtPoint(j + 1, i + 1, newChar, CONSOLE_BG_RED);
            break;
        case 'k':
            PrintColoredCharAtPoint(j + 1, i + 1, newChar, CONSOLE_GREEN);
            break;
        case 'D':
            PrintColoredCharAtPoint(j + 1, i + 1, newChar, CONSOLE_RED);
            break;
        case 'E':
            PrintColoredCharAtPoint(j + 1, i + 1, newChar, CONSOLE_GREEN | CONSOLE_RED);
            break;
        case 'b':
            PrintColoredCharAtPoint(j + 1, i + 1, newChar, CONSOLE_BLUE);
            break;
        case 'g':
            PrintColoredCharAtPoint(j + 1, i + 1, newChar, CONSOLE_GREEN);
            break;
        case 'v':
            PrintColoredCharAtPoint(j + 1, i + 1, newChar, CONSOLE_RED | CONSOLE_BLUE);
            break;
        // case 'T': case '.':
        //     break;

        // ASCII blocks and walls ▲ ▼ ▶ ◀ 
        case '*':
            PlaceCursor(j + 1, i + 1);
            cout << "█";
            break;
        case '^':
            PlaceCursor(j + 1, i + 1);
            cout << "ఠ";
            break;
        case 'G':
            SetColorAtPoint(j + 1, i + 1, CONSOLE_GREEN);
            PlaceCursor(j + 1, i + 1);
            cout << "▒";
            SetColorAtPoint(j + 1, i + 1, CONSOLE_GREEN);
            cout << "\033[0m";
            break;
        case 'B':
            SetColorAtPoint(j + 1, i + 1, CONSOLE_BLUE);
            PlaceCursor(j + 1, i + 1);
            cout << "▒";
            SetColorAtPoint(j + 1, i + 1, CONSOLE_BLUE);
            cout << "\033[0m";
            break;
        case 'V':
            SetColorAtPoint(j + 1, i + 1, CONSOLE_RED | CONSOLE_BLUE);
            PlaceCursor(j + 1, i + 1);
            cout << "▒";
            SetColorAtPoint(j + 1, i + 1, CONSOLE_RED | CONSOLE_BLUE);
            cout << "\033[0m";
            break;
        case 'O':
            SetColorAtPoint(j + 1, i + 1, CONSOLE_RED | CONSOLE_BLUE);
            PlaceCursor(j + 1, i + 1);
            cout << "໑";
            SetColorAtPoint(j + 1, i + 1, CONSOLE_RED | CONSOLE_BLUE);
            cout << "\033[0m";
            break;
        case 'P':
            SetColorAtPoint(j + 1, i + 1, CONSOLE_BLUE);
            PlaceCursor(j + 1, i + 1);
            cout << "໑";
            SetColorAtPoint(j + 1, i + 1, CONSOLE_BLUE);
            cout << "\033[0m";
            break;
        case 'T':
            SetColorAtPoint(j + 1, i + 1, CONSOLE_RED);
            PlaceCursor(j + 1, i + 1);
            cout << "ၐ";
            SetColorAtPoint(j + 1, i + 1, CONSOLE_RED);
            cout << "\033[0m";
            break;
        case 't':
            SetColorAtPoint(j + 1, i + 1, CONSOLE_RED);
            PlaceCursor(j + 1, i + 1);
            cout << "ၑ";
            SetColorAtPoint(j + 1, i + 1, CONSOLE_RED);
            cout << "\033[0m";
            break;
        case 'F':
            PlaceCursor(j + 1, i + 1);
            cout << "T";
            break;
        case 'f':
            PlaceCursor(j + 1, i + 1);
            cout << "t";
            break;
        // UI
        case '-':
            PlaceCursor(j + 1, i + 1);
            cout << "─";
            break;
        case '\1':
            PlaceCursor(j + 1, i + 1);
            cout << "┌";
            break;
        case '\2':
            PlaceCursor(j + 1, i + 1);
            cout << "┐";
            break;
        case '\3':
            PlaceCursor(j + 1, i + 1);
            cout << "└";
            break;
        case '\4':
            PlaceCursor(j + 1, i + 1);
            cout << "┘";
            break;
        case '|':
            PlaceCursor(j + 1, i + 1);
            cout << "│";
            break;
        default:
            PlaceCursor(j + 1, i + 1);
            cout << newChar;
            break;
    }
}
