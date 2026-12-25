#include "clsLoginScreen.hpp"
#include "../../../shared/MyStringLib.h"
#include <iostream>
#include <string>

using namespace std;

clsBankClient clsLoginScreen::Login()
{
    _DrawScreenHeader("Login");
    string AccountNumber = clsString::Trim(clsString::ReadString("Enter account number (empty to cancel): "));
    while (!AccountNumber.empty() && !clsBankClient::IsClientExist(AccountNumber))
    {
        cout << "\nAccount number was not found.\n";
        AccountNumber = clsString::Trim(clsString::ReadString("Enter a valid account number (empty to cancel): "));
    }
    if (AccountNumber.empty())
        return clsBankClient();

    clsBankClient Client = clsBankClient::Find_Client(AccountNumber);

    for (short Attempts = 3; Attempts > 0; --Attempts)
    {
        string PinCode;
        cout << "Enter PIN code: ";
        if (!getline(cin, PinCode))
            return clsBankClient();

        if (PinCode == Client.getPin_Code())
            return Client;

        cout << "Incorrect PIN code. Attempts remaining: " << Attempts - 1 << '\n';
    }

    cout << "Login failed.\n";
    return clsBankClient();
}
