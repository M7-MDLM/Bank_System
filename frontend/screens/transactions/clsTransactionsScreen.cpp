#include "clsTransactionsScreen.hpp"
#include "clsTotalBalancesScreen.hpp"
#include "clsDepositScreen.hpp"
#include "clsWithDrawScreen.hpp"
#include "../../../shared/InputValidate.h"
#include <iostream>

using namespace std;

void clsTransactionsScreen::_ShowDepositScreen()
{
    clsDepositScreen::Show();
    _Pause();
}

void clsTransactionsScreen::_ShowWithdrawScreen()
{
    clsWithDrawScreen::Show();
    _Pause();
}

void clsTransactionsScreen::_ShowTotalBalancesScreen()
{
    clsTotalBalancesScreen::Show();
    _Pause();
}

clsTransactionsScreen::enTransactionsScreen clsTransactionsScreen::ReadTransactionsMenueOption()
{
    cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 4]? ";
    enTransactionsScreen number = static_cast<enTransactionsScreen>(clsInputValidate::ReadIntNumberBetween(1, 4));
    return number;
}
void clsTransactionsScreen::Show()
{
    while (true)
    {
        _DrawScreenHeader("Transactions Screen");

        cout << setw(37) << left << "" << "\t[1] Deposit.\n";
        cout << setw(37) << left << "" << "\t[2] Withdraw.\n";
        cout << setw(37) << left << "" << "\t[3] Total Balances.\n";
        cout << setw(37) << left << "" << "\t[4] Main Menu.\n";
        cout << setw(37) << left << "" << "===========================================\n";
        const enTransactionsScreen number = ReadTransactionsMenueOption();
        if (number == enTransactionsScreen::enGoBackToMainMenue)
            return;
        _PerformTransactionsMenueOption(number);
    }
}
void clsTransactionsScreen::_PerformTransactionsMenueOption(clsTransactionsScreen::enTransactionsScreen TransactionsMenueOption)
{
    switch (TransactionsMenueOption)
    {
    case enTransactionsScreen::eDeposit:
        _ShowDepositScreen();
        break;
    case enTransactionsScreen::eWithDraw:
        _ShowWithdrawScreen();
        break;
    case enTransactionsScreen::eTotalBalances:
        _ShowTotalBalancesScreen();
        break;
    default:
        break;
    }
}
