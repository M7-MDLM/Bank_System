#include "../include/bank_client.hpp"
#include "../include/client_repository.hpp"
#include <stdexcept>
#include <string>
#include <vector>
#include <fstream>
#include <filesystem>
#include "../../shared/MyStringLib.h"
#include "../../shared/MyVectorLib.h"
using namespace std;
clsBankClient::clsBankClient(enMode Mode, string FirstName, string LastName, string PhoneNumber, string Email, string Pin_Code, string Account_Number, double Accout_Balance)
    : clsPerson(FirstName, LastName, PhoneNumber, Email)
{
    this->Mode = Mode;
    this->Pin_Code = Pin_Code;
    this->Account_Number = Account_Number;
    this->Accout_Balance = Accout_Balance;
}
clsBankClient::clsBankClient(enMode Mode, clsPerson person, string Pin_Code, string Account_Number, double Accout_Balance) : clsPerson(person)
{
    this->Mode = Mode;
    this->Pin_Code = Pin_Code;
    this->Account_Number = Account_Number;
    this->Accout_Balance = Accout_Balance;
}
clsBankClient::clsBankClient() : Mode(enMode::EmptyMode), Accout_Balance(0) {}

bool clsBankClient::IsEmpty() { return (this->Mode == enMode::EmptyMode); }
void clsBankClient::setAccout_Balance(double Accout_Balance) { this->Accout_Balance = Accout_Balance; }

void clsBankClient::setMode(enMode Mode) { this->Mode = Mode; }
void clsBankClient::setAccount_Number(string Account_Number) { this->Account_Number = Account_Number; }
void clsBankClient::setPin_Code(string Pin_Code) { this->Pin_Code = Pin_Code; }
clsBankClient::enMode clsBankClient::getMode() { return this->Mode; }
string clsBankClient::getAccount_Number() { return this->Account_Number; }
string clsBankClient::getPin_Code() { return this->Pin_Code; }
double clsBankClient::getAccout_Balance() { return this->Accout_Balance; }
string clsBankClient::getFullName()
{
    return getFirstName() + " " + getLastName();
}

bool clsBankClient::IsClientExist(const string &accountNumber)
{
    clsBankClient Client1 = clsBankClient::Find_Client(accountNumber);
    return (!Client1.IsEmpty());
}
clsBankClient clsBankClient::Find_Client(string Account_Number) { return clsClientRepository::Find(Account_Number); }
clsBankClient clsBankClient::Find_Client(string Account_Number, string Pin_Code)
{
    clsBankClient Client = Find_Client(Account_Number);
    if (!Client.IsEmpty() &&
        Client.Account_Number == clsString::Trim(Account_Number) &&
        Client.Pin_Code == Pin_Code)
        return Client;
    return clsBankClient();
}
clsBankClient::enSave clsBankClient::save()
{
    switch (Mode)
    {
    case enMode::EmptyMode:
    {
        if (IsEmpty())
            return enSave::enFailedEmptyObject;
        break;
    }
    case enMode::AddNewMode:
    {
        if (clsBankClient::IsClientExist(Account_Number))
        {
            return clsBankClient::enSave::enFailedEmptyObject;
        }
        else
        {
            Add_New_Client();
            this->Mode = enMode::UpdateMode;
            return enSave::enSuccessSave;
        }
        break;
    }
    case enMode::UpdateMode:
    {
        Update_Client();
        return enSave::enSuccessSave;
        break;
    }
    default:
    {
        return enSave::enFailedEmptyObject;
        break;
    }
    }
    return enSave::enFailedSave;
}
void clsBankClient::Add_New_Client()
{
    const filesystem::path FilePath = clsClientRepository::GetFilePath();
    ofstream ClientFile(FilePath, ios::out | ios::app);
    if (!ClientFile.is_open())
        throw runtime_error("Unable to open client data file: " + FilePath.string());

    ClientFile << clsClientRepository::ToLine(*this) << '\n';
    if (!ClientFile)
        throw runtime_error("Failed to write client data file: " + FilePath.string());
}
bool clsBankClient::Delete_Client()
{
    const filesystem::path FilePath = clsClientRepository::GetFilePath();
    vector<clsBankClient> Clients = clsClientRepository::Load(FilePath);
    for (int i = 0; i < clsVector<clsBankClient>::Size(Clients); i++)
    {
        if (Clients[i].getAccount_Number() == Account_Number)
        {
            clsVector<clsBankClient>::RemoveByIndex(Clients, i);
            return clsClientRepository::Save(Clients, FilePath);
        }
    }
    return false;
}
vector<clsBankClient> clsBankClient::GetClientsList()
{
    const filesystem::path FilePath = clsClientRepository::GetFilePath();
    return clsClientRepository::Load(FilePath);
}
double clsBankClient::GetTotal_Balances()
{
    vector<clsBankClient> vClient = clsBankClient::GetClientsList();
    if (vClient.size() == 0)
        return 0;
    double total = 0;
    for (clsBankClient &s : vClient)
        total += s.getAccout_Balance();
    return total;
}
void clsBankClient::Update_Client()
{
    const filesystem::path FilePath = clsClientRepository::GetFilePath();
    vector<clsBankClient> Clients = clsClientRepository::Load(FilePath);
    bool ClientFound = false;
    for (clsBankClient &Client : Clients)
    {
        if (Client.getAccount_Number() == this->Account_Number)
        {
            Client = *this;
            ClientFound = true;
            break;
        }
    }

    if (!ClientFound)
        throw runtime_error("Cannot update client: account number was not found.");
    if (!clsClientRepository::Save(Clients, FilePath))
        throw runtime_error("Failed to save client data file: " + FilePath.string());
}
clsBankClient clsBankClient::GetAddNewClientObject(string AccountNumber)
{
    return clsBankClient(clsBankClient::enMode::AddNewMode, "", "", "", "", "", AccountNumber, 0);
}
void clsBankClient::Deposit(double Amount)
{
    Accout_Balance += Amount;
    save();
}
bool clsBankClient::Withdraw(double Amount)
{
    if (Amount > Accout_Balance)
        return false;
    // else
    Accout_Balance -= Amount;
    save();
    return true;
}