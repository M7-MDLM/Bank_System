#include "clsWithDrawScreen.hpp"
#include "../../../shared/MyStringLib.h"
#include "../../../shared/InputValidate.h"
#include "../clients/clsClientCard.hpp"
#include <iostream>
#define MaxAmount 10000
using namespace std;

void clsWithDrawScreen::Show()
{
    _DrawScreenHeader("Withdraw Screen");
    short temp = 3;
    string AccountNumber;
    for (short Attempts = 3;; --Attempts)
    {
        AccountNumber = clsString::Trim(clsString::ReadString("Enter account number (empty to cancel): "));
        if (AccountNumber.empty())
            return;
        if (clsBankClient::IsClientExist(AccountNumber))
            break;
        cout << "Account [" << AccountNumber << "] doesn't exist.\n";
        if (Attempts == 1)
            return;
    }
    clsBankClient Client = clsBankClient::Find_Client(AccountNumber);
    _DrawScreenHeader("Withdraw Screen");
    clsClientCard::Show(Client);
    double Amount = 0;
    cout << "\nPlease enter withdraw amount? ";
    Amount = clsInputValidate::ReadDblNumberBetween(0, MaxAmount);
    while (Amount <= 0)
    {
        cout << "Amount must be greater than 0: ";
        Amount = clsInputValidate::ReadDblNumberBetween(0, MaxAmount);
    }
    if (Amount > Client.getAccout_Balance())
    {
        cout << "\nInsufficient balance. Your balance is: " << Client.getAccout_Balance() << '\n';
        return;
    }
    bool result = clsInputValidate::ReadYesNo("\nAre you sure you want to perform this transaction?(Y/N) ");
    if (result)
    {
        if (Client.Withdraw(Amount))
        {
            cout << "\nAmount Withdrew Successfully.\n";
            cout << "\nNew Balance Is: " << Client.getAccout_Balance();
        }
        else
        {
            cout << "\nCannot withdraw, Insuffecient Balance!\n";
            cout << "\nAmout to withdraw is: " << Amount;
            cout << "\nYour Balance is: " << Client.getAccout_Balance();
        }
    }
    else
    {
        cout << "\nOperation was cancelled.\n";
    }
}
