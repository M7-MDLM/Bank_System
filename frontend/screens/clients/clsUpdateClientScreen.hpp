#pragma once

#include "../../common/clsScreen.hpp"
#include "../../../backend/include/bank_client.hpp"

class clsUpdateClientScreen : protected clsScreen
{
private:
    enum enUpdateClient
    {
        phonenumber = 1,
        email = 2,
        PINcode = 3,
        exit = 4
    };
    enUpdateClient UpdateResult;

public:
    static void Show();
};
