#pragma once

#include "../../common/clsScreen.hpp"
#include "../../../backend/include/bank_client.hpp"

class clsLoginScreen : protected clsScreen
{
public:
    static clsBankClient Login();
};
