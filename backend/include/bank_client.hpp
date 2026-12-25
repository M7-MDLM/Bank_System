#pragma once
#include "person.hpp"
#include <string>
#include <vector>
class clsBankClient : public clsPerson
{

public:
    enum class enMode
    {
        EmptyMode = 0,
        UpdateMode = 1,
        AddNewMode = 2
    };
    enum enSave
    {
        enFailedEmptyObject = 0,
        enSuccessSave = 1,
        enFaildAccountNumberExists = 2,
        enFailedSave = 3
    };

private:
    enMode Mode;
    std::string Account_Number;
    std::string Pin_Code;
    double Accout_Balance;
    // static clsBankClient Find_Client(std::string Account_Number);
    // static clsBankClient Find_Client(std::string Account_Number, std::string Pin_Code);
    void Update_Client();

public:
    bool IsEmpty();
    static clsBankClient Find_Client(std::string Account_Number);
    static clsBankClient Find_Client(std::string Account_Number, std::string Pin_Code);
    static bool IsClientExist(const string &AccountNumber);
    static clsBankClient GetAddNewClientObject(string AccountNumber);
    enSave save();
    void setAccout_Balance(double Accout_Balance);
    void setMode(enMode Mode);
    void setAccount_Number(std::string Account_Number);
    void setPin_Code(std::string Pin_Code);
    enMode getMode();
    std::string getAccount_Number();
    std::string getPin_Code();
    double getAccout_Balance();
    string getFullName();
    void Add_New_Client();
    bool Delete_Client();
    static std::vector<clsBankClient> GetClientsList();
    static double GetTotal_Balances();
    clsBankClient(enMode Mode, std::string FirstName, std::string LastName, std::string PhoneNumber, std::string Email, std::string Pin_Code, std::string Account_Number, double Accout_Balance);
    clsBankClient(enMode Mode, clsPerson person, std::string Pin_Code, std::string Account_Number, double Accout_Balance);
    clsBankClient();
    void Deposit(double Amount);
    bool Withdraw(double Amount);
};