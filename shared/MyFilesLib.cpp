#include "MyFilesLib.h"

clsFile::clsFile() = default;

clsFile::clsFile(const string &FileName) : _FileName(FileName) {}

clsFile::clsFile(const char *FileName) : _FileName(FileName ? FileName : "") {}

clsFile::clsFile(const filesystem::path &FileName) : _FileName(FileName) {}

void clsFile::SetFileName(const filesystem::path &FileName)
{
    _FileName = FileName;
}

string clsFile::GetFileName() const
{
    return _FileName.string();
}

bool clsFile::Exists(const filesystem::path &FileName)
{
    error_code ec;
    return filesystem::is_regular_file(FileName, ec);
}

bool clsFile::Exists() const
{
    return Exists(_FileName);
}

bool clsFile::AddRecordToFile(const filesystem::path &FileName, const string &Record)
{
    ofstream MyFile(FileName, ios::out | ios::app);
    if (!MyFile.is_open())
    {
        cout << "Failed to open file: " << FileName.string() << endl;
        return false;
    }

    MyFile << Record << endl;
    MyFile.close();
    return MyFile.good();
}

bool clsFile::AddRecordToFile(const filesystem::path &FileName, const vector<string> &Records)
{
    ofstream MyFile(FileName, ios::out | ios::app);
    if (!MyFile.is_open())
    {
        cout << "Failed to open file: " << FileName.string() << endl;
        return false;
    }

    for (const string &Record : Records)
        MyFile << Record << endl;

    MyFile.close();
    return MyFile.good();
}

bool clsFile::AddRecordToFile(const string &Record) const
{
    return AddRecordToFile(_FileName, Record);
}

bool clsFile::AddRecordToFile(const vector<string> &Records) const
{
    return AddRecordToFile(_FileName, Records);
}

bool clsFile::LoadDataFromFileToVector(const filesystem::path &FileName, vector<string> &vFileContent)
{
    ifstream MyFile(FileName);
    if (!MyFile.is_open())
        return false;

    string Line;
    while (getline(MyFile, Line))
        vFileContent.push_back(Line);

    return !MyFile.bad();
}

vector<string> clsFile::LoadDataFromFile(const filesystem::path &FileName)
{
    vector<string> vFileContent;
    LoadDataFromFileToVector(FileName, vFileContent);
    return vFileContent;
}

bool clsFile::LoadDataFromFileToVector(vector<string> &vFileContent) const
{
    return LoadDataFromFileToVector(_FileName, vFileContent);
}

vector<string> clsFile::LoadDataFromFile() const
{
    return LoadDataFromFile(_FileName);
}

bool clsFile::PrintFileContent(const filesystem::path &FileName)
{
    ifstream MyFile(FileName);
    if (!MyFile.is_open())
        return false;

    string Line;
    bool IsFirstLine = true;
    while (getline(MyFile, Line))
    {
        if (!IsFirstLine)
            cout << "--------------------\n";

        cout << Line << endl;
        IsFirstLine = false;
    }

    if (IsFirstLine)
        cout << "The file is empty.\n";

    return !MyFile.bad();
}

bool clsFile::PrintFileContent() const
{
    return PrintFileContent(_FileName);
}

bool clsFile::SaveVectorToFile(const filesystem::path &FileName, const vector<string> &vFileContent)
{
    ofstream MyFile(FileName, ios::out);
    if (!MyFile.is_open())
        return false;

    for (const string &Line : vFileContent)
    {
        if (!Line.empty())
            MyFile << Line << endl;
    }

    MyFile.close();
    return MyFile.good();
}

bool clsFile::SaveVectorToFile(const vector<string> &vFileContent) const
{
    return SaveVectorToFile(_FileName, vFileContent);
}

bool clsFile::DeleteRecordFromFile(const filesystem::path &FileName, const string &RecordName)
{
    vector<string> vFileContent;
    if (!LoadDataFromFileToVector(FileName, vFileContent))
        return false;

    bool Deleted = false;
    for (string &Record : vFileContent)
    {
        if (Record == RecordName)
        {
            Record.clear();
            Deleted = true;
        }
    }

    return Deleted && SaveVectorToFile(FileName, vFileContent);
}

bool clsFile::DeleteRecordFromFile(const string &RecordName) const
{
    return DeleteRecordFromFile(_FileName, RecordName);
}

bool clsFile::UpdateRecordInFile(const filesystem::path &FileName, const string &Record, const string &UpdateTo)
{
    vector<string> vFileContent;
    if (!LoadDataFromFileToVector(FileName, vFileContent))
        return false;

    bool Updated = false;
    for (string &Line : vFileContent)
    {
        if (Line == Record)
        {
            Line = UpdateTo;
            Updated = true;
        }
    }

    return Updated && SaveVectorToFile(FileName, vFileContent);
}

bool clsFile::UpdateRecordInFile(const string &Record, const string &UpdateTo) const
{
    return UpdateRecordInFile(_FileName, Record, UpdateTo);
}