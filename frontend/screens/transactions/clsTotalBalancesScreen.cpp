#include "clsTotalBalancesScreen.hpp"
#include "../../../shared/MyStringLib.h"
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

void clsTotalBalancesScreen::Show()
{
    _DrawScreenHeader("Total Balances");
    const vector<clsBankClient> Clients = clsBankClient::GetClientsList();

    cout << "\nTotal Balances List (" << Clients.size() << ") Client(s).\n";
    cout << "____________________________________________________________\n";
    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(25) << "Client Name";
    cout << "| " << left << setw(12) << "Balance\n";
    cout << "____________________________________________________________\n";

    for (clsBankClient Client : Clients)
    {
        cout << "| " << setw(15) << left << Client.getAccount_Number();
        cout << "| " << setw(25) << left << Client.getFullName();
        cout << "| " << setw(12) << left << Client.getAccout_Balance() << '\n';
    }

    const double Total = clsBankClient::GetTotal_Balances();
    cout << "Total balances: " << Total << '\n';
    cout << clsString::ConvertNumToText(static_cast<long long>(Total)) << '\n';
}
