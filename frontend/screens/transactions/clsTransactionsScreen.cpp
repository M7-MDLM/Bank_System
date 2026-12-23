#include "clsTransactionsScreen.hpp"
#include "clsTotalBalancesScreen.hpp"
#include "../../../shared/InputValidate.h"
#include <iostream>

using namespace std;

void clsTransactionsScreen::Show()
{
    _DrawScreenHeader("Transactions");
    cout << "[1] Total balances\n"
         << "[0] Back\n";

    if (clsInputValidate::ReadIntNumberBetween(0, 1) == 1)
    {
        _ClearScreen();
        clsTotalBalancesScreen::Show();
    }
}
