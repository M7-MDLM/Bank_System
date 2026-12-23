#pragma once

#include "../../common/clsScreen.hpp"
#include "../../../backend/include/bank_client.hpp"

class clsAddClientScreen : protected clsScreen
{
private:
    static void _ReadNewClientInfo(clsBankClient &Client);

public:
    static void Show();
};
