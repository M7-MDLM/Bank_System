#include "clsMainScreen.hpp"
#include "../clients/clsListClientsScreen.hpp"
#include "../clients/clsAddClientScreen.hpp"
#include "../clients/clsDeleteClientScreen.hpp"
#include "../clients/clsUpdateClientScreen.hpp"
#include "../clients/clsFindClientScreen.hpp"
#include "../transactions/clsTransactionsScreen.hpp"
#include "../users/clsManageUsersScreen.hpp"
#include "clsEndScreen.hpp"
#include "../../../shared/InputValidate.h"
#include <iomanip>
#include <iostream>

using namespace std;

short clsMainScreen::_ReadMainMenuOption()
{
    cout << "Choose an option [1-8]: ";
    return static_cast<short>(clsInputValidate::ReadIntNumberBetween(1, 8));
}

void clsMainScreen::_GoBackToMainMenu()
{
    cout << "\nPress Enter to return to the main menu...";
    cin.get();
}

bool clsMainScreen::_PerformMainMenuOption(enMainMenuOption Option)
{
    switch (Option){
    case enMainMenuOption::ListClients:{
        clsListClientsScreen::Show();
        _GoBackToMainMenu();
        return true;
    }
    case enMainMenuOption::AddNewClient:{
        clsAddClientScreen::Show();
        _GoBackToMainMenu();
        return true;
    }
    case enMainMenuOption::DeleteClient:
    {
        clsDeleteClientScreen::Show();
        _GoBackToMainMenu();
        return true;
    }
    case enMainMenuOption::UpdateClient:
    {
        clsUpdateClientScreen::Show();
        _GoBackToMainMenu();
        return true;
    }
    case enMainMenuOption::FindClient:
    {
        clsFindClientScreen::Show();
        _GoBackToMainMenu();
        return true;
    }
    case enMainMenuOption::Transactions:
    {
        clsTransactionsScreen::Show();
        return true;
    }
    case enMainMenuOption::ManageUsers:
    {
        clsManageUsersScreen::Show();
        _GoBackToMainMenu();
        return true;
    }
    case enMainMenuOption::Exit:
    {
        clsEndScreen::Show();
        return false;
    }
    }

    return false;
}

void clsMainScreen::ShowMainMenu()
{
    bool Continue = true;
    while (Continue){
        _DrawScreenHeader("Main Menu");
        cout << setw(37) << left << "" << "\t[1] Show Client List.\n";
        cout << setw(37) << left << "" << "\t[2] Add New Client.\n";
        cout << setw(37) << left << "" << "\t[3] Delete Client.\n";
        cout << setw(37) << left << "" << "\t[4] Update Client Info.\n";
        cout << setw(37) << left << "" << "\t[5] Find Client.\n";
        cout << setw(37) << left << "" << "\t[6] Transactions.\n";
        cout << setw(37) << left << "" << "\t[7] Manage Users.\n";
        cout << setw(37) << left << "" << "\t[8] Exit.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        const enMainMenuOption Option = static_cast<enMainMenuOption>(_ReadMainMenuOption());
        Continue = _PerformMainMenuOption(Option);
    }
}