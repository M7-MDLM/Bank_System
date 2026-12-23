#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <filesystem>

using namespace std;

///////////////////////////////////////////////////////////////////////////
//////////////////////////// clsFile /////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
/*
  طرق الاستخدام:

  1) بدون object (دوال static)، واسم الملف string أو const char* أو filesystem::path:
        clsFile::AddRecordToFile("data.txt", "Ali#//#123");
        clsFile::AddRecordToFile("data.txt", vecOfRecords);       // عدة سجلات دفعة واحدة
        vector<string> v;
        clsFile::LoadDataFromFileToVector("data.txt", v);
        clsFile::PrintFileContent("data.txt");

  2) مع object، وبدون اسم ملف في البداية:
        clsFile F;
        F.SetFileName("data.txt");       // أو F.FileName = "data.txt"  (MSVC)
        F.AddRecordToFile("Ali#//#123");

  3) مع object، واسم الملف في البداية:
        clsFile F("data.txt");
        F.PrintFileContent();
*/

class clsFile
{
private:
    filesystem::path _FileName;

public:
    // =====================================================================
    //                           Constructors
    //   كلها اختيارية: بدون اسم، أو string، أو const char*، أو path
    // =====================================================================
    clsFile();
    clsFile(const string &FileName);
    clsFile(const char *FileName);
    clsFile(const filesystem::path &FileName);

    // =====================================================================
    //                              Properties
    // =====================================================================
    void SetFileName(const filesystem::path &FileName);
    string GetFileName() const;
#if defined(_MSC_VER) && !defined(__clang__)
    __declspec(property(get = GetFileName, put = SetFileName)) string FileName;
#endif

    // =====================================================================
    //                              Exists
    // =====================================================================
    static bool Exists(const filesystem::path &FileName);
    bool Exists() const;
    // =====================================================================
    //                          AddRecordToFile
    //   يضيف سجلًا في نهاية الملف (وينشئ الملف إذا لم يكن موجودًا)
    //   يرجع false عند الفشل (وتبقى رسالة الخطأ كما في الأصل)
    // =====================================================================
    static bool AddRecordToFile(const filesystem::path &FileName, const string &Record);

    // عدة سجلات دفعة واحدة (يفتح الملف مرة واحدة)
    static bool AddRecordToFile(const filesystem::path &FileName, const vector<string> &Records);

    bool AddRecordToFile(const string &Record) const;
    bool AddRecordToFile(const vector<string> &Records) const;

    // =====================================================================
    //                       LoadDataFromFileToVector
    //   يضيف أسطر الملف إلى نهاية الـ vector (لا يفرغه) كما في الأصل
    //   يرجع false إذا تعذر فتح الملف
    // =====================================================================
    static bool LoadDataFromFileToVector(const filesystem::path &FileName, vector<string> &vFileContent);
    // نسخة ترجع vector جديدًا (فارغ إذا تعذر فتح الملف)
    static vector<string> LoadDataFromFile(const filesystem::path &FileName);

    bool LoadDataFromFileToVector(vector<string> &vFileContent) const;
    vector<string> LoadDataFromFile() const;
    // =====================================================================
    //                           PrintFileContent
    // =====================================================================
    static bool PrintFileContent(const filesystem::path &FileName);

    bool PrintFileContent() const;

    // =====================================================================
    //                           SaveVectorToFile
    //   يستبدل محتوى الملف بالـ vector (الأسطر الفارغة تُتجاهل كما في الأصل)
    // =====================================================================
    static bool SaveVectorToFile(const filesystem::path &FileName, const vector<string> &vFileContent);

    bool SaveVectorToFile(const vector<string> &vFileContent) const;

    // =====================================================================
    //                         DeleteRecordFromFile
    //   يحذف كل سطر يطابق RecordName تمامًا
    //   يرجع true إذا حُذف سطر واحد على الأقل
    //   (أُصلح: إذا كان الملف غير موجود لا يُنشأ ملف فارغ بالخطأ)
    // =====================================================================
    static bool DeleteRecordFromFile(const filesystem::path &FileName, const string &RecordName);

    bool DeleteRecordFromFile(const string &RecordName) const;

    // =====================================================================
    //                          UpdateRecordInFile
    //   يستبدل كل سطر يطابق Record بـ UpdateTo
    //   يرجع true إذا تغيّر سطر واحد على الأقل
    // =====================================================================
    static bool UpdateRecordInFile(const filesystem::path &FileName, const string &Record, const string &UpdateTo);

    bool UpdateRecordInFile(const string &Record, const string &UpdateTo) const;
};