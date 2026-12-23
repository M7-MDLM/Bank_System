#include "clsDeleteClientScreen.hpp"
#include "clsClientCard.hpp"
#include "../../../backend/include/bank_client.hpp"
#include "../../../shared/InputValidate.h"
#include <iostream>
#include <string>

using namespace std;

void clsDeleteClientScreen::Show()
{
    _DrawScreenHeader("Delete Client");const string AccountNumber = clsInputValidate::ReadValidString("Enter account number: ", clsInputValidate::IsAlphaNumeric,"Enter a valid account number.\n");

    if (!clsBankClient::IsClientExist(AccountNumber)){
        cout << "Client doesn't exist.\n";
        return;
    }

    clsBankClient Client = clsBankClient::Find_Client(AccountNumber);
    clsClientCard::Show(Client);

    bool ConfirmDelete = false;
    if (!clsInputValidate::TryReadYesNo("Are you sure you want to delete this client? (y/n)\n",ConfirmDelete, 3)){
        cout << "Deletion cancelled: no valid confirmation was entered.\n";
        return;
    }

    if (!ConfirmDelete)
    {
        cout << "Deletion cancelled.\n";
        return;
    }

    if (Client.Delete_Client())
        cout << "Client deleted successfully.\n";
    else
        cout << "Error: client was not deleted.\n";
}
