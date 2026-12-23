#include "clsEndScreen.hpp"
#include <iostream>

using namespace std;

void clsEndScreen::Show()
{
    _DrawScreenHeader("Goodbye");
    cout << "Thank you for using the Bank System.\n";
}
