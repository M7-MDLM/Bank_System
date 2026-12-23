#pragma once

#include "../../common/clsScreen.hpp"

class clsMainScreen : protected clsScreen
{
private:
    enum class enMainMenuOption
    {
        ListClients = 1,
        AddNewClient,
        DeleteClient,
        UpdateClient,
        FindClient,
        Transactions,
        ManageUsers,
        Exit
    };

    static short _ReadMainMenuOption();
    static bool _PerformMainMenuOption(enMainMenuOption Option);
    static void _GoBackToMainMenu();

public:
    static void ShowMainMenu();
};
