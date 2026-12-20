#pragma once
#include <random>
#include <string>
#include <vector>
#include <iostream>
#include <stdexcept>
#include <algorithm>
#include "MyDateLib.h"
using namespace std;

///////////////////////////////////////////////////////////////////////////
//////////////////////////// clsRandom ///////////////////////////////////
///////////////////////////////////////////////////////////////////////////
/*
  طرق الاستخدام:

  1) بدون object (دوال static):
        int N = clsRandom::RandomIntNumber(1, 100);
        string Key = clsRandom::GenerateKey();
        clsRandom::FillArrayWithRandomNumbers(arr, 10, 1, 50);   // مصفوفة عادية
        clsRandom::FillArrayWithRandomNumbers(vec, 1, 50);       // vector<int>

  2) مع object، وبدون قيم في البداية (المدى الافتراضي 1..100):
        clsRandom R;
        int N = R.RandomIntNumber();

  3) مع object، وبمدى في البداية:
        clsRandom R(10, 20);
        R.FillArrayWithRandomNumbers(arr, 5);    // كلها بين 10 و 20

  ملاحظات:
    - المولّد يُهيَّأ تلقائيًا عند أول استخدام، فلا تحتاج InitializeRandom().
      استدعاؤها اختياري لإعادة التهيئة، و InitializeRandom(Seed) تعطي نتائج ثابتة
      متكررة (مفيدة للاختبار).
    - الدوال التي لها قيمة افتراضية (GenerateKey, GenerateKeys) بقيت static فقط.
*/

class clsRandom
{
public:
    enum enCharType
    {
        SmallLetter = 1,
        CapitalLetter = 2,
        Digit = 3,
        SpecialCharacter = 4,
        MixChars = 5
    };

private:
    int _From = 1;
    int _To = 100;

    static mt19937 &_Engine()
    {
        static mt19937 Engine{random_device{}()};
        return Engine;
    }

public:
    // =====================================================================
    //                           Constructors
    //   كلها اختيارية: بدون قيم (1..100) أو مدى محدد
    // =====================================================================
    clsRandom() {}

    clsRandom(int From, int To) : _From(min(From, To)), _To(max(From, To)) {}

    // =====================================================================
    //                              Properties
    // =====================================================================
    void SetFrom(int From) { _From = From; }
    int GetFrom() const { return _From; }

    void SetTo(int To) { _To = To; }
    int GetTo() const { return _To; }

    void SetRange(int From, int To)
    {
        _From = min(From, To);
        _To = max(From, To);
    }

#if defined(_MSC_VER) && !defined(__clang__)
    __declspec(property(get = GetFrom, put = SetFrom)) int From;
    __declspec(property(get = GetTo, put = SetTo)) int To;
#endif

    // =====================================================================
    //                          InitializeRandom
    // =====================================================================
    static void InitializeRandom()
    {
        _Engine().seed(random_device{}());
    }

    static void InitializeRandom(unsigned int Seed)
    {
        _Engine().seed(Seed);
    }

    // =====================================================================
    //   RandomIntNumber / RandomZeroOrOne / RandomBool / RollDice
    //   (أُصلح: كان rand() % n يعطي توزيعًا غير متساوٍ، وينهار إذا From > To)
    // =====================================================================
    static int RandomIntNumber(int From, int To)
    {
        if (From > To)
            swap(From, To);
        return uniform_int_distribution<int>(From, To)(_Engine());
    }

    static  void Swap(int& A, int& B)
    {
        int Temp;

        Temp = A;
        A = B;
        B = Temp;
    }

    static  void Swap(double& A, double& B)
    {
        double Temp;

        Temp = A;
        A = B;
        B = Temp;
    }

    static  void Swap(bool& A, bool& B)
    {
        bool Temp;

        Temp = A;
        A = B;
        B = Temp;
    }

    static  void Swap(char& A, char& B)
    {
        char Temp;

        Temp = A;
        A = B;
        B = Temp;
    }

    static  void Swap(string& A, string& B)
    {
        string Temp;

        Temp = A;
        A = B;
        B = Temp;
    }

    static  void Swap(clsDate& A, clsDate& B)
    {
        clsDate::SwapDates(A, B);

    }

    int RandomIntNumber() const { return RandomIntNumber(_From, _To); }

    static int RandomZeroOrOne() { return RandomIntNumber(0, 1); }

    static bool RandomBool() { return RandomIntNumber(0, 1) == 1; }

    static int RollDice() { return RandomIntNumber(1, 6); }

    // =====================================================================
    //                         GetRandomCharacter
    // =====================================================================
    static char GetRandomCharacter(enCharType CharType)
    {
        switch (CharType)
        {
            // updated this method to accept mixchars
            if (CharType == MixChars)
            {
                // Capital/Samll/Digits only
                CharType = (enCharType)RandomIntNumber(1, 3);
            }

        case SmallLetter:
            return char(RandomIntNumber(97, 122)); // a-z

        case CapitalLetter:
            return char(RandomIntNumber(65, 90)); // A-Z

        case Digit:
            return char(RandomIntNumber(48, 57)); // 0-9

        case SpecialCharacter:
            return char(RandomIntNumber(33, 47)); // رموز خاصة

        default:
            return 'A'; // احتياط
        }
    }

    // =====================================================================
    //                            GenerateWord
    // =====================================================================
    static string GenerateWord(enCharType CharType, short Length)
    {
        string Word;
        for (int i = 0; i < Length; i++)
            Word += GetRandomCharacter(CharType);
        return Word;
    }

    // =====================================================================
    //                    GenerateKey / GenerateKeys
    // =====================================================================
    static string GenerateKey(enCharType CharType = CapitalLetter)
    {
        string Key;
        Key = GenerateWord(CharType, 4) + "-";
        Key += GenerateWord(CharType, 4) + "-";
        Key += GenerateWord(CharType, 4) + "-";
        Key += GenerateWord(CharType, 4);
        return Key;
    }

    // يطبع المفاتيح (كما في الأصل)
    static void GenerateKeys(short NumberOfKeys, enCharType CharType = CapitalLetter)
    {
        for (int i = 1; i <= NumberOfKeys; i++)
        {
            cout << "Key [" << i << "] : ";
            cout << GenerateKey(CharType) << endl;
        }
    }

    // نسخة ترجع المفاتيح في vector بدل الطباعة
    static vector<string> GenerateKeysList(int NumberOfKeys, enCharType CharType = CapitalLetter)
    {
        vector<string> Keys;
        for (int i = 0; i < NumberOfKeys; i++)
            Keys.push_back(GenerateKey(CharType));
        return Keys;
    }

    // =====================================================================
    //                    FillArrayWithRandomNumbers
    //   static: المدى يُمرَّر.  instance: يستخدم مدى الـ object.
    // =====================================================================
    static void FillArrayWithRandomNumbers(int arr[], int arrLength, int From, int To)
    {
        for (int i = 0; i < arrLength; i++)
            arr[i] = RandomIntNumber(From, To);
    }

    static void FillArrayWithRandomNumbers(vector<int> &v, int From, int To)
    {
        for (int &Item : v)
            Item = RandomIntNumber(From, To);
    }

    void FillArrayWithRandomNumbers(int arr[], int arrLength) const
    {
        FillArrayWithRandomNumbers(arr, arrLength, _From, _To);
    }

    void FillArrayWithRandomNumbers(vector<int> &v) const
    {
        FillArrayWithRandomNumbers(v, _From, _To);
    }

    // =====================================================================
    //                     FillArrayWithRandomWords / Keys
    // =====================================================================
    static void FillArrayWithRandomWords(string arr[], int arrLength, enCharType CharType, int WordLength)
    {
        for (int i = 0; i < arrLength; i++)
            arr[i] = GenerateWord(CharType, WordLength);
    }

    static void FillArrayWithRandomWords(vector<string> &v, enCharType CharType, int WordLength)
    {
        for (string &Item : v)
            Item = GenerateWord(CharType, WordLength);
    }

    static void FillArrayWithRandomKeys(string arr[], int arrLength, enCharType CharType)
    {
        for (int i = 0; i < arrLength; i++)
            arr[i] = GenerateKey(CharType);
    }

    static void FillArrayWithRandomKeys(vector<string> &v, enCharType CharType)
    {
        for (string &Item : v)
            Item = GenerateKey(CharType);
    }
};