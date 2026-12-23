#pragma once

#include "../../common/clsScreen.hpp"
#include "../../../backend/include/bank_client.hpp"
#include <vector>

class clsListClientsScreen : protected clsScreen
{
private:
    static void _PrintHeader();
    static void _PrintClientRecordLine(clsBankClient &Client);

public:
    static void Show();
};