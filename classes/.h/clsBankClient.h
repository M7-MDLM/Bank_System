#pragma once
#include "../.h/clsPerson.h"
#include <string>

class clsBankClient : public clsPerson
{

public:
    enum class enMode
    {
        EmptyMode = 0,
        UpdateMode = 1
    };

private:
    enMode Mode;
    std::string Account_Number;
    std::string Pin_Code;
    double Accout_Balance;
    bool IsEmptyMode() { return (this->Mode == enMode::EmptyMode); }

public:
    void setAccout_Balance(double Accout_Balance);

    void setMode(enMode Mode);
    void setAccount_Number(std::string Account_Number);
    void setPin_Code(std::string Pin_Code);

    enMode getMode();
    std::string getAccount_Number();
    std::string getPin_Code();
    double getAccout_Balance();

    void Find_Client();

    void Update_Client();

    void Add_New_Client();

    void Delete_Client();

    void List_Clients();

    void Total_Balances();

    void Print();
    clsBankClient(std::string FirstName, std::string LastName,
                  std::string PhoneNumber, std::string Email,
                  enMode Mode, std::string Pin_Code,
                  std::string Account_Number, double Accout_Balance);
    clsBankClient(clsPerson person, enMode Mode,
                  std::string Pin_Code, std::string Account_Number,
                  double Accout_Balance);
    clsBankClient();
};