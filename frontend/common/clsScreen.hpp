#pragma once
#include <iostream>
#include <string>

using namespace std;

class clsScreen
{
protected:
    static void _ClearScreen();

    // every screen starts here: clear, then draw the same centered header
    static void _DrawScreenHeader(const string &Title, const string &SubTitle = "")
    {
        _ClearScreen();
        const string Margin(37, ' '), Line(43, '=');
        cout << Margin << Line << "\n";
        _PrintCentered(Margin, Title);
        if (!SubTitle.empty())
            _PrintCentered(Margin, SubTitle);
        cout << Margin << Line << "\n\n";
    }

    static void _Pause()
    {
        cout << "\nPress Enter to continue...";
        cin.get();
    }

private:
    static void _PrintCentered(const string &Margin, const string &Text)
    {
        const size_t Spaces = Text.length() < 43 ? (43 - Text.length()) / 2 : 0;
        cout << Margin << string(Spaces, ' ') << Text << "\n";
    }
};
