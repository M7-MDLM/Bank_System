#pragma once

#include "../../common/clsScreen.hpp"
#include "../../../backend/include/bank_client.hpp"

class clsClientCard : protected clsScreen
{
public:
    static void Show(clsBankClient &Client);
};
