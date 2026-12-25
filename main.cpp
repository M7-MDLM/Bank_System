#include <exception>
#include <iostream>
#include "frontend/screens/main/clsMainScreen.hpp"

int main()
{
    try
    {
        clsMainScreen::ShowMainMenu();
    }
    catch (const std::exception &Error)
    {
        std::cerr << "\nError: " << Error.what() << "\nPress Enter to exit...";
        std::cin.clear();
        std::cin.get();
        return 1;
    }
    return 0;
}
 