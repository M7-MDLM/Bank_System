#include "clsFindClientScreen.hpp"
#include "clsClientCard.hpp"
#include "../../../backend/include/bank_client.hpp"
#include "../../../shared/InputValidate.h"
#include <iostream>
#include <string>

using namespace std;

void clsFindClientScreen::Show()
{
    _DrawScreenHeader("Find Client");
    const string AccountNumber = clsInputValidate::ReadValidString(
        "Enter account number: ", clsInputValidate::IsAlphaNumeric,
        "Enter a valid account number.\n");
    clsBankClient Client = clsBankClient::Find_Client(AccountNumber);

    if (Client.IsEmpty())
    {
        cout << "Client doesn't exist.\n";
        return;
    }

    clsClientCard::Show(Client);
}
