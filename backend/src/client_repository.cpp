#include "../include/client_repository.hpp"
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include "../../shared/MyStringLib.h"

using namespace std;

namespace
{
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
            throw runtime_error("Invalid client balance in backend/data/clients.txt");
        }
        catch (const out_of_range &)
        {
            throw runtime_error("Client balance is out of range in backend/data/clients.txt");
        }

        if (ParsedCharacters != Field.length())
            throw runtime_error("Invalid client balance in backend/data/clients.txt");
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
}

filesystem::path clsClientRepository::GetFilePath()
{
    vector<filesystem::path> FilePaths;
    error_code Error;
    filesystem::path SourcePath = filesystem::absolute(filesystem::path(__FILE__), Error);
    if (!Error)
    {
        filesystem::path ProjectRoot = SourcePath.parent_path().parent_path().parent_path();
        FilePaths.push_back(ProjectRoot / "backend" / "data" / "clients.txt");
    }

    const filesystem::path CurrentDirectory = filesystem::current_path();
    FilePaths.push_back(CurrentDirectory / "backend" / "data" / "clients.txt");
    FilePaths.push_back(CurrentDirectory / "Bank_System" / "backend" / "data" / "clients.txt");

    for (const filesystem::path &FilePath : FilePaths)
    {
        Error.clear();
        if (filesystem::is_regular_file(FilePath, Error) && !Error)
            return FilePath;
    }

    throw runtime_error("Unable to locate backend/data/clients.txt. Current directory: " +
                        CurrentDirectory.string());
}

string clsClientRepository::ToLine(clsBankClient Client, const string &Separator)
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

vector<clsBankClient> clsClientRepository::Load(const filesystem::path &FilePath)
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

bool clsClientRepository::Save(const vector<clsBankClient> &Clients, const filesystem::path &FilePath)
{
    ofstream ClientFile(FilePath, ios::out | ios::trunc);
    if (!ClientFile.is_open())
        return false;

    for (const clsBankClient &Client : Clients)
        ClientFile << ToLine(Client) << '\n';

    ClientFile.close();
    return ClientFile.good();
}

clsBankClient clsClientRepository::Find(const string &AccountNumber)
{
    const filesystem::path FilePath = GetFilePath();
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
