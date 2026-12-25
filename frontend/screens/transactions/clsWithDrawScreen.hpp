#pragma once

#include "../../common/clsScreen.hpp"
#include "../../../backend/include/bank_client.hpp"

class clsWithDrawScreen : protected clsScreen
{
public:
    static void Show();
};
