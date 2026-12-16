#include "../.h/clsBankClient.h"
#include <stdexcept>
#include <string>
#include <vector>
#include <iostream>
#include <algorithm>
#include <fstream>
using namespace std;
clsBankClient::clsBankClient(string FirstName, string LastName,
                             string PhoneNumber, string Email,
                             enMode Mode, string Pin_Code,
                             string Account_Number, double Accout_Balance)
    : clsPerson(FirstName, LastName, PhoneNumber, Email)
{
    this->Mode = Mode;
    this->Pin_Code = Pin_Code;
    this->Account_Number = Account_Number;
    this->Accout_Balance = Accout_Balance;
}
clsBankClient::clsBankClient(clsPerson person,
                             enMode Mode, string Pin_Code, string Account_Number,
                             double Accout_Balance) : clsPerson(person)
{
    this->Mode = Mode;
    this->Pin_Code = Pin_Code;
    this->Account_Number = Account_Number;
    this->Accout_Balance = Accout_Balance;
}
clsBankClient::clsBankClient() : Mode(enMode::EmptyMode), Accout_Balance(0) {}
void clsBankClient::setAccout_Balance(double Accout_Balance) { this->Accout_Balance = Accout_Balance; }

void clsBankClient::setMode(enMode Mode) { this->Mode = Mode; }
void clsBankClient::setAccount_Number(string Account_Number) { this->Account_Number = Account_Number; }
void clsBankClient::setPin_Code(string Pin_Code) { this->Pin_Code = Pin_Code; }

clsBankClient::enMode clsBankClient::getMode() { return this->Mode; }
string clsBankClient::getAccount_Number() { return this->Account_Number; }
string clsBankClient::getPin_Code() { return this->Pin_Code; }
double clsBankClient::getAccout_Balance() { return this->Accout_Balance; }

void clsBankClient::Find_Client()
{
}

void clsBankClient::Update_Client()
{
}

void clsBankClient::Add_New_Client() {}

void clsBankClient::Delete_Client()
{
}

void clsBankClient::List_Clients() {}

void clsBankClient::Total_Balances()
{
}
void clsBankClient::Print()
{
    cout << "----------------- Bank Client Info ------------" << endl;
    cout << "Name:           " << clsPerson::getFirstName() + " " + clsPerson::getLastName() << endl;
    cout << "Phone Number:   " << clsPerson::getPhoneNumber() << endl;
    cout << "Email:          " << clsPerson::getEmail() << endl;
    cout << "Mode:           " << static_cast<int>(getMode()) << endl;
    cout << "Pin Code:       " << getPin_Code() << endl;
    cout << "Account Number: " << getAccount_Number() << endl;
    cout << "Accout Balance: " << getAccout_Balance() << endl;
    cout << "------------------------------------------------" << endl;
}
