#include "../.h/clsBankClient.h"
#include <stdexcept>
#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <filesystem>
#include "../../lib/MyStringLib.h"
#include "../../lib/MyVectorLib.h"
using namespace std;
namespace
{
    static filesystem::path GetClientFilePath()
    {
        vector<filesystem::path> FilePaths;
        error_code Error;
        filesystem::path SourcePath = filesystem::absolute(filesystem::path(__FILE__), Error);
        if (!Error)
        {
            filesystem::path ProjectRoot = SourcePath.parent_path().parent_path().parent_path();
            FilePaths.push_back(ProjectRoot / "data" / "Client.txt");
        }

        const filesystem::path CurrentDirectory = filesystem::current_path();
        FilePaths.push_back(CurrentDirectory / "data" / "Client.txt");
        FilePaths.push_back(CurrentDirectory / "Bank_System" / "data" / "Client.txt");
        FilePaths.push_back(CurrentDirectory / ".." / ".." / "data" / "Client.txt");

        for (const filesystem::path &FilePath : FilePaths)
        {
            Error.clear();
            if (filesystem::is_regular_file(FilePath, Error) && !Error)
                return FilePath;
        }

        throw runtime_error("Unable to locate Client.txt. Current directory: " +
                            CurrentDirectory.string());
    }
    static double _ParseBalance(const string &Field)
    {
        size_t ParsedCharacters = 0;
        double Balance;
        try
        {
            Balance = stod(Field, &ParsedCharacters);
        }
        catch (const invalid_argument &)
        {
            throw runtime_error("Invalid client balance in data/Client.txt");
        }
        catch (const out_of_range &)
        {
            throw runtime_error("Client balance is out of range in data/Client.txt");
        }

        if (ParsedCharacters != Field.length())
            throw runtime_error("Invalid client balance in data/Client.txt");
        return Balance;
    }
    static clsBankClient _ConvertLineToObject(const string &Line, size_t LineNumber,
                                               const filesystem::path &FilePath)
    {
        vector<string> Fields = clsString::SplitStringKeepEmptyParts(Line, "#//#");
        if (Fields.size() != 7)
            throw runtime_error("Invalid client record at line " + to_string(LineNumber) +
                                " in " + FilePath.string());

        double Balance = _ParseBalance(Fields[6]);

        return clsBankClient(clsBankClient::enMode::UpdateMode,
                             Fields[0], Fields[1], Fields[3], Fields[2],
                             Fields[5], Fields[4], Balance);
    }
    static clsBankClient _GetEmptyClientObject()
    {
        return clsBankClient(clsBankClient::enMode::EmptyMode, "", "", "", "", "", "", 0);
    }
    static string _ConvertClientObjectToLine(clsBankClient Client, const string &Separator = "#//#")
    {
        string stClientRecord = "";
        stClientRecord += Client.getFirstName() + Separator;
        stClientRecord += Client.getLastName() + Separator;
        stClientRecord += Client.getEmail() + Separator;
        stClientRecord += Client.getPhoneNumber() + Separator;
        stClientRecord += Client.getAccount_Number() + Separator;
        stClientRecord += Client.getPin_Code() + Separator;
        stClientRecord += to_string(Client.getAccout_Balance());
        return stClientRecord;
    }
    static vector<clsBankClient> _LoadClientDataFromFile(const filesystem::path &FilePath)
    {
        ifstream ClientFile(FilePath);
        if (!ClientFile.is_open())
            throw runtime_error("Unable to open client data file: " + FilePath.string());

        vector<clsBankClient> Clients;
        string Line;
        size_t LineNumber = 0;
        while (getline(ClientFile, Line))
        {
            ++LineNumber;
            if (!Line.empty())
                Clients.push_back(_ConvertLineToObject(Line, LineNumber, FilePath));
        }
        if (ClientFile.bad())
            throw runtime_error("Failed while reading client data file: " + FilePath.string());
        return Clients;
    }
    static bool _SaveClientDataToFile(const vector<clsBankClient> &Clients, const filesystem::path &FilePath)
    {
        ofstream ClientFile(FilePath, ios::out | ios::trunc);
        if (!ClientFile.is_open())
            return false;

        for (const clsBankClient &Client : Clients)
            ClientFile << _ConvertClientObjectToLine(Client) << '\n';

        ClientFile.close();
        return ClientFile.good();
    }
    static clsBankClient _FindClient(const string &AccountNumber)
    {
        const filesystem::path FilePath = GetClientFilePath();
        ifstream ClientFile(FilePath);
        if (!ClientFile.is_open())
            throw runtime_error("Unable to open client data file: " + FilePath.string());

        const string SearchedAccountNumber = clsString::Trim(AccountNumber);
        string Line;
        size_t LineNumber = 0;
        while (getline(ClientFile, Line))
        {
            ++LineNumber;
            if (Line.empty())
                continue;

            vector<string> Fields = clsString::SplitStringKeepEmptyParts(Line, "#//#");
            if (Fields.size() != 7)
                throw runtime_error("Invalid client record at line " + to_string(LineNumber) +
                                    " in " + FilePath.string());
            if (Fields[4] == SearchedAccountNumber)
                return _ConvertLineToObject(Line, LineNumber, FilePath);
        }
        if (ClientFile.bad())
            throw runtime_error("Failed while reading client data file: " + FilePath.string());
        return clsBankClient();
    }
}
bool clsBankClient::IsClientExist(const string &accountNumber)
{
    clsBankClient Client1 = clsBankClient::Find_Client(accountNumber);
    return (!Client1.IsEmpty());
}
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
clsBankClient clsBankClient::Find_Client(string Account_Number) { return _FindClient(Account_Number); }
clsBankClient clsBankClient::Find_Client(string Account_Number, string Pin_Code)
{
    clsBankClient Client = Find_Client(Account_Number);
    if (!Client.IsEmpty() &&
        Client.Account_Number == clsString::Trim(Account_Number) &&
        Client.Pin_Code == Pin_Code)
        return Client;
    return _GetEmptyClientObject();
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
    const filesystem::path FilePath = GetClientFilePath();
    ofstream ClientFile(FilePath, ios::out | ios::app);
    if (!ClientFile.is_open())
        throw runtime_error("Unable to open client data file: " + FilePath.string());

    ClientFile << _ConvertClientObjectToLine(*this) << '\n';
    if (!ClientFile)
        throw runtime_error("Failed to write client data file: " + FilePath.string());
}

bool clsBankClient::Delete_Client()
{
    const filesystem::path FilePath = GetClientFilePath();
    vector<clsBankClient> Clients = _LoadClientDataFromFile(FilePath);
    for (int i = 0; i < clsVector<clsBankClient>::Size(Clients); i++)
    {
        if (Clients[i].getAccount_Number() == Account_Number)
        {
            clsVector<clsBankClient>::RemoveByIndex(Clients, i);
            return _SaveClientDataToFile(Clients, FilePath);
        }
    }
    return false;
}

vector<clsBankClient> clsBankClient::GetClientsList()
{
    const filesystem::path FilePath = GetClientFilePath();
    return _LoadClientDataFromFile(FilePath);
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
void clsBankClient::Print()
{
    cout << "----------------- Bank Client Info ------------" << endl;
    cout << "Name:           " << clsPerson::getFirstName() + " " + clsPerson::getLastName() << endl;
    cout << "Phone Number:   " << clsPerson::getPhoneNumber() << endl;
    cout << "Email:          " << clsPerson::getEmail() << endl;
    cout << "Mode:           " << static_cast<int>(getMode()) << endl;
    cout << "Account Number: " << getAccount_Number() << endl;
    cout << "Accout Balance: " << getAccout_Balance() << endl;
    cout << "------------------------------------------------" << endl;
}

void clsBankClient::Update_Client()
{
    const filesystem::path FilePath = GetClientFilePath();
    vector<clsBankClient> Clients = _LoadClientDataFromFile(FilePath);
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
    if (!_SaveClientDataToFile(Clients, FilePath))
        throw runtime_error("Failed to save client data file: " + FilePath.string());
}
clsBankClient clsBankClient::GetAddNewClientObject(string AccountNumber)
{
    return clsBankClient(clsBankClient::enMode::AddNewMode, "", "", "", "", "", AccountNumber, 0);
}
