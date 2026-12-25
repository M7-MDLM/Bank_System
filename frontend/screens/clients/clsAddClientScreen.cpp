#include "clsAddClientScreen.hpp"
#include "clsClientCard.hpp"
#include "../../../shared/InputValidate.h"
#include "../../../shared/MyStringLib.h"
#include <iostream>
#include <string>

using namespace std;

void clsAddClientScreen::_ReadNewClientInfo(clsBankClient &Client)
{
    Client.setFirstName(clsInputValidate::ReadName("Enter first name: "));
    Client.setLastName(clsInputValidate::ReadName("Enter last name: "));
    Client.setPhoneNumber(clsInputValidate::ReadPhoneNumber("Enter phone number: "));
    Client.setEmail(clsInputValidate::ReadEmail("Enter email: "));
    Client.setPin_Code(clsInputValidate::ReadStringOfKind("Enter PIN code: ", clsString::enCharKind::LetterOrDigit,"Enter a valid PIN code.\n"));
    Client.setAccout_Balance(clsInputValidate::ReadDblNumberBetween(0, 10000));
}

void clsAddClientScreen::Show()
{
    _DrawScreenHeader("Add New Client");
    string AccountNumber;

    for (short Attempts = 3; Attempts > 0; --Attempts) // three temp time to tru to add new account number dosn't exist in file
    {
        AccountNumber = clsString::Trim(clsString::ReadString("Enter account number: "));
        if (!clsInputValidate::IsAlphaNumeric(AccountNumber) || AccountNumber.empty())
        {
            cout << "Use letters and digits only.\n";
            if (Attempts == 1)
                return;
            continue;
        }
        if (!clsBankClient::IsClientExist(AccountNumber))
            break;

        cout << "Account number already exists.\n";
        if (Attempts == 1)
            return;
    }

    clsBankClient Client = clsBankClient::GetAddNewClientObject(AccountNumber);
    _ReadNewClientInfo(Client);
    switch (Client.save())
    {
    case clsBankClient::enSave::enSuccessSave:
    {
        cout << "\nClient added successfully.\n";
        clsClientCard::Show(Client);
        break;
    }
    case clsBankClient::enSave::enFailedEmptyObject:
    {
        cout << "\nClient was not saved because the client data is empty.\n";
        break;
    }
    case clsBankClient::enSave::enFaildAccountNumberExists:
    {
        cout << "\nClient was not saved because the account number is already used.\n";
        break;
    }
    default:
    {
        cout << "\nUnable to save the client.\n";
        break;
    }
    }
}
