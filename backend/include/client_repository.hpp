#pragma once
#include "bank_client.hpp"
#include <filesystem>
#include <string>
#include <vector>

// Reads and writes backend/data/clients.txt
class clsClientRepository
{
public:
    static std::filesystem::path GetFilePath();
    static std::string ToLine(clsBankClient Client, const std::string &Separator = "#//#");
    static std::vector<clsBankClient> Load(const std::filesystem::path &FilePath);
    static bool Save(const std::vector<clsBankClient> &Clients, const std::filesystem::path &FilePath);
    static clsBankClient Find(const std::string &AccountNumber);
};
