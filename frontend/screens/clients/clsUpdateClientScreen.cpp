#include "clsUpdateClientScreen.hpp"
#include "clsClientCard.hpp"
#include "../auth/clsLoginScreen.hpp"
#include "../../../shared/InputValidate.h"
#include <iostream>
#include <string>

using namespace std;

void clsUpdateClientScreen::Show()
{
    _DrawScreenHeader("Update Client");
    clsBankClient Client = clsLoginScreen::Login();
    if (Client.IsEmpty())
        return;

    _DrawScreenHeader("Update Client");
    clsClientCard::Show(Client);
    cout << "\n[1] Update phone number\n"
         << "[2] Update email address\n"
         << "[3] Update PIN code\n"
         << "[0] Cancel\n";
    const enUpdateClient Choice = static_cast<clsUpdateClientScreen::enUpdateClient>(clsInputValidate::ReadIntNumberBetween(0, 3));

    switch (Choice)
    {
    case clsUpdateClientScreen::enUpdateClient::exit:
    {
        return;
    }
    case clsUpdateClientScreen::enUpdateClient::phonenumber:
    {
        Client.setPhoneNumber(clsInputValidate::ReadPhoneNumber("Enter new phone number: "));
        break;
    }
    case clsUpdateClientScreen::enUpdateClient::email:
    {
        Client.setEmail(clsInputValidate::ReadEmail("Enter new email address: "));
        break;
    }
    case clsUpdateClientScreen::enUpdateClient::PINcode:
    {
        Client.setPin_Code(clsInputValidate::ReadValidString(
            "Enter a new 4-digit PIN: ",
            [](const string &PinCode)
            {
                return PinCode.length() == 4 && clsInputValidate::IsDigitsOnly(PinCode);
            },
            "PIN code must contain exactly four digits.\n"));
        break;
    }
    }

    Client.setMode(clsBankClient::enMode::UpdateMode);
    if (Client.save() == clsBankClient::enSave::enSuccessSave)
        cout << "Client changes saved successfully.\n";
    else
        cout << "Unable to save client changes.\n";
}
