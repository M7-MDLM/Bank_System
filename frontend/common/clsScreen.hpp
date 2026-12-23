#pragma once
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

class clsScreen
{
protected:
    static void _ClearScreen()
    {
#ifdef _WIN32
        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_SCREEN_BUFFER_INFO bufferInfo;

        if (console != INVALID_HANDLE_VALUE &&
            GetConsoleScreenBufferInfo(console, &bufferInfo))
        {
            const COORD home = {0, 0};
            const DWORD cellCount =
                static_cast<DWORD>(bufferInfo.dwSize.X) *
                static_cast<DWORD>(bufferInfo.dwSize.Y);
            DWORD cellsWritten = 0;

            if (FillConsoleOutputCharacter(
                    console, ' ', cellCount, home, &cellsWritten) &&
                FillConsoleOutputAttribute(
                    console, bufferInfo.wAttributes, cellCount, home, &cellsWritten))
            {
                SetConsoleCursorPosition(console, home);
                return;
            }
        }
#endif
        cout << "\x1B[3J\x1B[2J\x1B[H" << flush;
    }

    static void _DrawScreenHeader(string Title, string SubTitle = "")
    {
        cout << "\t\t\t\t\t______________________________________";
        cout << "\n\n\t\t\t\t\t  " << Title;
        if (SubTitle != "")
        {
            cout << "\n\t\t\t\t\t  " << SubTitle;
        }
        cout << "\n\t\t\t\t\t______________________________________\n\n";
    }
};
