#ifdef _WIN32
#include <windows.h>
#endif
#include "clsScreen.hpp"
#include <cstdlib>

void clsScreen::_ClearScreen()
{
    cout.flush();
#ifdef _WIN32
    HANDLE Console = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD Mode = 0;
    if (!GetConsoleMode(Console, &Mode) ||
        !SetConsoleMode(Console, Mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING))
    {
        system("cls");
        return;
    }
#endif
    cout << "\x1B[2J\x1B[3J\x1B[H" << flush;
}
