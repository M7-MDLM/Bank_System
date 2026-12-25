#pragma once

#include "../../common/clsScreen.hpp"

class clsTransactionsScreen : protected clsScreen
{

private:
    enum enTransactionsScreen
    {
        eDeposit = 1,
        eWithDraw = 2,
        eTotalBalances = 3,
        enGoBackToMainMenue = 4
    };

protected:
    enTransactionsScreen TransactionsScreen;
    static void _ShowDepositScreen();
    static void _ShowWithdrawScreen();
    static void _ShowTotalBalancesScreen();

public:
    static void Show();
    static enTransactionsScreen ReadTransactionsMenueOption();
    static void _PerformTransactionsMenueOption(enTransactionsScreen TransactionsMenueOption);
};
