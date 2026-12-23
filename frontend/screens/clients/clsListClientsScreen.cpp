#include "clsListClientsScreen.hpp"
#include "../../../shared/MyStringLib.h"
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

void clsListClientsScreen::_PrintClientRecordLine(clsBankClient &Client)
{
    cout << "| " << setw(15) << left << Client.getAccount_Number();
    cout << "| " << setw(25) << left << Client.getFullName();
    cout << "| " << setw(12) << left << Client.getPhoneNumber();
    cout << "| " << setw(20) << left << Client.getEmail();
    cout << "| " << setw(10) << left << Client.getPin_Code();
    cout << "| " << setw(7) << left << Client.getAccout_Balance() << endl;
}

void clsListClientsScreen::_PrintHeader()
{
    cout << "________________________________________________________________________________________\n";
    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(25) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(20) << "Email";
    cout << "| " << left << setw(10) << "PIN";
    cout << "| " << left << setw(7) << "Balance" << '\n';
    cout << "________________________________________________________________________________________\n";
}

void clsListClientsScreen::Show()
{
    _DrawScreenHeader("Client List");
    const vector<clsBankClient> Clients = clsBankClient::GetClientsList();
    cout << "\nClient List (" << Clients.size() << ") Client(s).\n";
    _PrintHeader();

    if (Clients.empty())
    {
        cout << "No clients available.\n";
        return;
    }

    for (clsBankClient Client : Clients)
        _PrintClientRecordLine(Client);
}