#include "clsClientCard.hpp"
#include <iostream>

using namespace std;

void clsClientCard::Show(clsBankClient &Client)
{
    cout << "----------------- Bank Client Info ------------" << endl;
    cout << "Name:           " << Client.getFirstName() + " " + Client.getLastName() << endl;
    cout << "Phone Number:   " << Client.getPhoneNumber() << endl;
    cout << "Email:          " << Client.getEmail() << endl;
    cout << "Mode:           " << static_cast<int>(Client.getMode()) << endl;
    cout << "Account Number: " << Client.getAccount_Number() << endl;
    cout << "Accout Balance: " << Client.getAccout_Balance() << endl;
    cout << "------------------------------------------------" << endl;
}
