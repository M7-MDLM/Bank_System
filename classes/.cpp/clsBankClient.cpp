#include "../.h/clsBankClient.h"
#include <stdexcept>
#include <string>
#include <vector>
#include <iostream>
#include <algorithm>
#include <fstream>
#include <cctype>
#include <sstream>
#include "../../../lib/MyFilesLib.h"
#include "../../../lib/MyStringLib.h"

using namespace std;
// namespace
// {



// }

static clsBankClient FindClient(const string &AccountNumber)
{
    fstream ClientFile;
    ClientFile.open("Bank_System/data/Client.txt", ios::in);
    if (!ClientFile.is_open())
    {
        ClientFile.clear();
        ClientFile.open("data/Client.txt", ios::in);
    }
    if (!ClientFile.is_open())
        throw runtime_error("Unable to open Client.txt from the workspace or project directory");

    const string SearchedAccountNumber = clsString::Trim(AccountNumber);
    string Line;
    while (getline(ClientFile, Line))
    {
        vector<string> Fields = clsString::SplitString(Line, "#//#");
        if (Fields.size() != 7 || Fields[4] != SearchedAccountNumber)
            continue;

        try
        {
            size_t ParsedCharacters = 0;
            double Balance = stod(Fields[6], &ParsedCharacters); // string to double
            if (ParsedCharacters != Fields[6].length())
                throw runtime_error("Invalid client balance in data/Client.txt");

            return clsBankClient(clsBankClient::enMode::UpdateMode,
                                 Fields[0], Fields[1], Fields[3], Fields[2],
                                 Fields[5], Fields[4], Balance); // return it as object
        }
        catch (const invalid_argument &)
        {
            throw runtime_error("Invalid client balance in data/Client.txt");
        }
        catch (const out_of_range &)
        {
            throw runtime_error("Client balance is out of range in data/Client.txt");
        }
    }

    return clsBankClient();
}

clsBankClient::clsBankClient(enMode Mode, string FirstName, string LastName,
                             string PhoneNumber, string Email,
                             string Pin_Code,
                             string Account_Number, double Accout_Balance)
    : clsPerson(FirstName, LastName, PhoneNumber, Email)
{
    this->Mode = Mode;
    this->Pin_Code = Pin_Code;
    this->Account_Number = Account_Number;
    this->Accout_Balance = Accout_Balance;
}
clsBankClient::clsBankClient(enMode Mode, clsPerson person,
                             string Pin_Code, string Account_Number,
                             double Accout_Balance) : clsPerson(person)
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

clsBankClient clsBankClient::Find_Client(string Account_Number)
{
    return FindClient(Account_Number);
}
clsBankClient clsBankClient::Find_Client(string Account_Number, string Pin_Code)
{
    clsBankClient Client = Find_Client(Account_Number);
    if ((!Client.IsEmpty()) && (Client.getPin_Code() == clsString::Trim(Pin_Code)))
        return Client;
    // else
    Client.setMode(enMode::EmptyMode);
    return Client;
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
