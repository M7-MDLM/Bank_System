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
#include <cstdlib>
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
    cout << "\nPress any key to return to the main menu...\n";
    system("pause");
}

bool clsMainScreen::_PerformMainMenuOption(enMainMenuOption Option)
{
    switch (Option){
    case enMainMenuOption::ListClients:{
        _ClearScreen();
        clsListClientsScreen::Show();
        _GoBackToMainMenu();
        return true;
    }
    case enMainMenuOption::AddNewClient:{
        _ClearScreen();
        clsAddClientScreen::Show();
        _GoBackToMainMenu();
        return true;
    }
    case enMainMenuOption::DeleteClient:
    {
        _ClearScreen();
        clsDeleteClientScreen::Show();
        _GoBackToMainMenu();
        return true;
    }
    case enMainMenuOption::UpdateClient:
    {
        _ClearScreen();
        clsUpdateClientScreen::Show();
        _GoBackToMainMenu();
        return true;
    }
    case enMainMenuOption::FindClient:
    {
        _ClearScreen();
        clsFindClientScreen::Show();
        _GoBackToMainMenu();
        return true;
    }
    case enMainMenuOption::Transactions:
    {
        _ClearScreen();
        clsTransactionsScreen::Show();
        _GoBackToMainMenu();
        return true;
    }
    case enMainMenuOption::ManageUsers:
    {
        _ClearScreen();
        clsManageUsersScreen::Show();
        _GoBackToMainMenu();
        return true;
    }
    case enMainMenuOption::Exit:
    {
        _ClearScreen();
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
        _ClearScreen();
        _DrawScreenHeader("\t\tMain Screen");
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t\tMain Menu\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Show Client List.\n";
        cout << setw(37) << left << "" << "\t[2] Add New Client.\n";
        cout << setw(37) << left << "" << "\t[3] Delete Client.\n";
        cout << setw(37) << left << "" << "\t[4] Update Client Info.\n";
        cout << setw(37) << left << "" << "\t[5] Find Client.\n";
        cout << setw(37) << left << "" << "\t[6] Transactions.\n";
        cout << setw(37) << left << "" << "\t[7] Manage Users.\n";
        cout << setw(37) << left << "" << "\t[8] Exit.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        const auto Option = static_cast<enMainMenuOption>(_ReadMainMenuOption());
        Continue = _PerformMainMenuOption(Option);
    }
}