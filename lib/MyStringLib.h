#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <cmath>
#include <stdexcept>
#include <iomanip>
#include <functional>
#include <algorithm>
#include <sstream>

using namespace std;

///////////////////////////////////////////////////////////////////////////
//////////////////////////// clsString ///////////////////////////////////
///////////////////////////////////////////////////////////////////////////
/*
  طرق الاستخدام:

  1) بدون object (دوال static) وبأي نوع نص (string أو "literal" أو clsString):
        clsString::UpperAllLetters("hello");
        clsString::CountWords(S1);
        vector<string> V = clsString::SplitString("a b c", " ");

  2) مع object، وبدون قيمة في البداية (نص فارغ):
        clsString S;
        S.SetValue("hello world");
        S.UpperAllLetters();

  3) مع object، وبقيمة في البداية:
        clsString S("  hello world  ");
        S.Trim().UpperEachLetterOfEachWord();     // تسلسل: الدوال تعدّل الـ object وترجعه
        cout << S << endl;                        // Hello World
        S.CountWords();                           // 2

  النسخ static ترجع نتيجة جديدة ولا تعدّل الأصل (إلا InverAllStringLettersCase
  عند تمرير string عادي كما في الأصل: تعدّله وترجعه).
*/

class clsString
{
public:

    enum enWhatToCount
    {
        SmallLetter = 0,
        CapitalLetter = 1,
        All = 3
    };

    enum class enValidChar
    {
        DigitsOnly = 1,
        LettersOnly = 2,
        LettersAndDigits = 3,
        DecimalNumber = 4
    };

    enum class enCharKind
    {
        Letter = 1,
        Digit = 2,
        LetterOrDigit = 3,
        Capital = 4,
        Small = 5,
        Symbol = 6,
        Space = 7,
        Vowel = 8,
        Consonant = 9
    };

    enum class enAlignment
    {
        Left = 1,
        Right = 2,
        Center = 3
    };

private:

    string _Value;

    static char _Upper(char c) { return static_cast<char>(toupper(static_cast<unsigned char>(c))); }
    static char _Lower(char c) { return static_cast<char>(tolower(static_cast<unsigned char>(c))); }

    // يزيح كل حرف مطبوع (ASCII 32..126) بقيمة حرف المفتاح المقابل له، والمفتاح يتكرر.
    // الأحرف الأخرى (سطر جديد، tab، عربي...) تبقى كما هي ولا تستهلك من المفتاح.
    static string _ShiftTextByKey(string s, const string& Key, bool Encrypt)
    {
        if (Key.empty())
            throw invalid_argument("Key cannot be empty.");

        const int PrintableCount = 95;   // من ' ' إلى '~'
        size_t KeyIndex = 0;

        for (char& c : s)
        {
            unsigned char Original = static_cast<unsigned char>(c);
            if (Original < 32 || Original > 126)
                continue;

            int Shift = static_cast<unsigned char>(Key[KeyIndex % Key.length()]) % PrintableCount;
            if (!Encrypt)
                Shift = PrintableCount - Shift;

            c = static_cast<char>(32 + (Original - 32 + Shift) % PrintableCount);
            KeyIndex++;
        }
        return s;
    }

    // يحوّل رقمًا أقل من 1000 إلى نص (0 يرجع "")
    static string _Below1000(unsigned int N)
    {
        static const string Ones[] = {
            "", "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine",
            "Ten", "Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen", "Sixteen",
            "Seventeen", "Eighteen", "Nineteen"};
        static const string Tens[] = {
            "", "", "Twenty", "Thirty", "Forty", "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"};

        string Result;
        if (N >= 100)
        {
            Result = Ones[N / 100] + " Hundred";
            N %= 100;
        }
        if (N >= 20)
        {
            if (!Result.empty()) Result += " ";
            Result += Tens[N / 10];
            if (N % 10)
                Result += " " + Ones[N % 10];
        }
        else if (N > 0)
        {
            if (!Result.empty()) Result += " ";
            Result += Ones[N];
        }
        return Result;
    }

public:

    // =====================================================================
    //                           Constructors
    //   كلها اختيارية: نص فارغ، أو string، أو "literal"، أو حرف واحد
    // =====================================================================
    clsString() {}
    clsString(const string& Value) : _Value(Value) {}
    clsString(const char* Value) : _Value(Value ? Value : "") {}
    clsString(char Character) : _Value(1, Character) {}

    // =====================================================================
    //                         Properties / Access
    // =====================================================================
    void SetValue(const string& Value) { _Value = Value; }
    const string& GetValue() const { return _Value; }

#if defined(_MSC_VER) && !defined(__clang__)
    __declspec(property(get = GetValue, put = SetValue)) string Value;
#endif

    operator const string&() const { return _Value; }

    size_t Length() const { return _Value.length(); }
    bool IsEmpty() const { return _Value.empty(); }
    void Clear() { _Value.clear(); }

    void Print() const { cout << _Value << endl; }
    friend ostream& operator<<(ostream& os, const clsString& S) { return os << S._Value; }

    // =====================================================================
    //                    IsAllowed / ReadInput / ReadString
    // =====================================================================
    static bool IsAllowed(char ch, enValidChar type)
    {
        unsigned char c = static_cast<unsigned char>(ch);
        switch (type)
        {
        case enValidChar::DigitsOnly:
            return isdigit(c);
        case enValidChar::LettersOnly:
            return isalpha(c);
        case enValidChar::LettersAndDigits:
            return isalnum(c);
        case enValidChar::DecimalNumber:
            return isdigit(c) || ch == '.';
        }
        return false;
    }

    static string ReadInput(const string& message, enValidChar readChar, short numberOfDigit = -1)
    {
        string input;
        cout << message << endl;

        while (true)
        {
            if (!getline(cin, input))
                throw runtime_error("Input ended while reading: " + message);

            bool valid = !input.empty();
            bool hasDigit = false;
            bool hasDecimalPoint = false;
            size_t digitCount = 0;

            for (char ch : input)
            {
                if (!IsAllowed(ch, readChar))
                {
                    valid = false;
                    break;
                }

                if (readChar == enValidChar::DecimalNumber)
                {
                    if (isdigit(static_cast<unsigned char>(ch)))
                    {
                        hasDigit = true;
                        ++digitCount;
                    }
                    else if (ch == '.')
                    {
                        if (hasDecimalPoint)
                        {
                            valid = false;
                            break;
                        }
                        hasDecimalPoint = true;
                    }
                }
            }

            if (readChar == enValidChar::DecimalNumber && !hasDigit)
                valid = false;

            if (valid && readChar == enValidChar::DecimalNumber)
            {
                try
                {
                    size_t parsedCharacters = 0;
                    double value = stod(input, &parsedCharacters);
                    valid = parsedCharacters == input.length() && isfinite(value);
                }
                catch (const invalid_argument&)
                {
                    valid = false;
                }
                catch (const out_of_range&)
                {
                    valid = false;
                }
            }

            if (valid && numberOfDigit > 0)
            {
                if (readChar == enValidChar::DecimalNumber)
                {
                    if (digitCount > static_cast<size_t>(numberOfDigit))
                        valid = false;
                }
                else if (input.length() != static_cast<size_t>(numberOfDigit))
                {
                    valid = false;
                }
            }
            if (valid)
                return input;

            cout << "Invalid input, try again: ";
        }
    }

    // يقرأ ويخزّن النتيجة في الـ object
    clsString& ReadInput(enValidChar readChar, short numberOfDigit = -1)
    {
        _Value = ReadInput("Please enter a value:", readChar, numberOfDigit);
        return *this;
    }

    static string ReadString(const string& prompt)
    {
        string S1;
        cout << prompt;
        if (!getline(cin, S1))
            throw runtime_error("Input ended while reading a string.");
        return S1;
    }

    clsString& ReadString()
    {
        _Value = ReadString("Please enter a string: ");
        return *this;
    }

    // =====================================================================
    //                             SplitString
    //   يتجاهل الأجزاء الفارغة. الفاصل الفارغ يرمي invalid_argument
    //   (كان في الأصل حلقة لا نهائية في إحدى النسختين).
    // =====================================================================
    static vector<string> SplitString(const string& s, const string& Delimiter)
    {
        if (Delimiter.empty())
            throw invalid_argument("Delimiter cannot be empty.");

        vector<string> vString;
        size_t Start = 0, Pos;

        while ((Pos = s.find(Delimiter, Start)) != string::npos)
        {
            if (Pos > Start)
                vString.push_back(s.substr(Start, Pos - Start));
            Start = Pos + Delimiter.length();
        }

        if (Start < s.length())
            vString.push_back(s.substr(Start));

        return vString;
    }

    // النسخة القديمة: تضيف الكلمات إلى نهاية الـ vector
    // (حُذفت الرسالة "Your string wrords are" المطبوعة، وصارت تتجاهل الأجزاء الفارغة)
    static void SplitString(const string& S1, vector<string>& Vector, const string& Split)
    {
        for (string& Word : SplitString(S1, Split))
            Vector.push_back(Word);
    }

    vector<string> SplitString(const string& Delimiter) const { return SplitString(_Value, Delimiter); }

    // =====================================================================
    //                    PrintVector (يطبع بترتيب عكسي كما في الأصل)
    // =====================================================================
    static void PrintVector(const vector<string>& Vector)
    {
        for (int i = static_cast<int>(Vector.size()) - 1; i >= 0; i--)
            cout << "|| " << setw(20) << Vector[i] << endl;
    }

    // =====================================================================
    //                              Join
    // =====================================================================
    // النسخ القديمة: تضيف (الكلمة + الفاصل) إلى S1 لكل عنصر، فيبقى فاصل في النهاية
    static void JoinString_Vector(const vector<string>& Vector, string& S1, const string& split)
    {
        for (const string& s : Vector)
            S1 += s + split;
    }

    static void JoinString_Array(const string arraystring[], int length, string& S1, const string& split)
    {
        for (int i = 0; i < length; i++)
            S1 += arraystring[i] + split;
    }

    // النسخ الجديدة: بدون فاصل في النهاية
    static string JoinString(const vector<string>& vString, const string& Delim)
    {
        string S1;
        for (size_t i = 0; i < vString.size(); i++)
        {
            if (i > 0) S1 += Delim;
            S1 += vString[i];
        }
        return S1;
    }

    static string JoinString(const string arrString[], int Length, const string& Delim)
    {
        string S1;
        for (int i = 0; i < Length; i++)
        {
            if (i > 0) S1 += Delim;
            S1 += arrString[i];
        }
        return S1;
    }

    // =====================================================================
    //                    RemovePunctuationFromString
    // =====================================================================
    static string RemovePunctuationFromString(const string& S1)
    {
        string s2;
        for (char c : S1)
            if (!ispunct(static_cast<unsigned char>(c)))
                s2 += c;
        return s2;
    }

    clsString& RemovePunctuationFromString()
    {
        _Value = RemovePunctuationFromString(_Value);
        return *this;
    }

    // =====================================================================
    //          ReplaceWordInString  (نسختان: built-in و Split)
    //   (أُصلح: النسخة built-in كانت حلقة لا نهائية إذا احتوى البديل على
    //    النص المبحوث عنه، مثل استبدال "a" بـ "aa")
    // =====================================================================
    static string ReplaceWordInStringUsingBultInFunction(string S1, const string& StringToReplace, const string& sReplaceTo)
    {
        if (StringToReplace.empty())
            throw invalid_argument("Search text cannot be empty.");

        size_t Pos = 0;
        while ((Pos = S1.find(StringToReplace, Pos)) != string::npos)
        {
            S1.replace(Pos, StringToReplace.length(), sReplaceTo);
            Pos += sReplaceTo.length();
        }
        return S1;
    }

    // اسم بدون الخطأ الإملائي
    static string ReplaceWordInString(const string& S1, const string& StringToReplace, const string& sReplaceTo)
    {
        return ReplaceWordInStringUsingBultInFunction(S1, StringToReplace, sReplaceTo);
    }

    clsString& ReplaceWordInStringUsingBultInFunction(const string& StringToReplace, const string& sReplaceTo)
    {
        _Value = ReplaceWordInStringUsingBultInFunction(_Value, StringToReplace, sReplaceTo);
        return *this;
    }

    // يستبدل الكلمات الكاملة فقط (مفصولة بمسافات)
    static string ReplaceWordInStringUsingSplit(const string& S1, const string& StringToReplace,
                                                const string& sRepalceTo, bool MatchCase = true)
    {
        vector<string> vString = SplitString(S1, " ");

        for (string& s : vString)
        {
            if (MatchCase)
            {
                if (s == StringToReplace)
                    s = sRepalceTo;
            }
            else
            {
                if (LowerAllLetters(s) == LowerAllLetters(StringToReplace))
                    s = sRepalceTo;
            }
        }

        return JoinString(vString, " ");
    }

    clsString& ReplaceWordInStringUsingSplit(const string& StringToReplace, const string& sRepalceTo, bool MatchCase = true)
    {
        _Value = ReplaceWordInStringUsingSplit(_Value, StringToReplace, sRepalceTo, MatchCase);
        return *this;
    }

    // =====================================================================
    //                          ReverseWordsInString
    // =====================================================================
    static string ReverseWordsInString(const string& S1)
    {
        vector<string> vString = SplitString(S1, " ");
        string S2;
        for (size_t i = vString.size(); i-- > 0;)
        {
            S2 += vString[i];
            if (i > 0) S2 += " ";
        }
        return S2;
    }

    clsString& ReverseWordsInString()
    {
        _Value = ReverseWordsInString(_Value);
        return *this;
    }

    // =====================================================================
    //                       TrimLeft / TrimRight / Trim
    //   (توسّع: تزيل المسافة والـ tab والسطر الجديد، وليس المسافة فقط)
    // =====================================================================
    static string TrimLeft(const string& s)
    {
        size_t i = 0;
        while (i < s.length() && isspace(static_cast<unsigned char>(s[i])))
            i++;
        return s.substr(i);
    }

    static string TrimRight(const string& s)
    {
        size_t n = s.length();
        while (n > 0 && isspace(static_cast<unsigned char>(s[n - 1])))
            n--;
        return s.substr(0, n);
    }

    static string Trim(const string& s) { return TrimRight(TrimLeft(s)); }

    clsString& TrimLeft() { _Value = TrimLeft(_Value); return *this; }
    clsString& TrimRight() { _Value = TrimRight(_Value); return *this; }
    clsString& Trim() { _Value = Trim(_Value); return *this; }

    // =====================================================================
    //                    PrintEachWordInString / CountWords
    // =====================================================================
    static void PrintEachWordInString(const string& s)
    {
        for (const string& Word : SplitString(s, " "))
            cout << Word << endl;
    }
    void PrintEachWordInString() const { PrintEachWordInString(_Value); }

    static int CountWords(const string& s) { return static_cast<int>(SplitString(s, " ").size()); }
    int CountWords() const { return CountWords(_Value); }

    // =====================================================================
    //                       UpperAllLetters / LowerAllLetters
    // =====================================================================
    static string UpperAllLetters(string s1)
    {
        for (char& c : s1) c = _Upper(c);
        return s1;
    }
    clsString& UpperAllLetters() { _Value = UpperAllLetters(_Value); return *this; }

    static string LowerAllLetters(string s1)
    {
        for (char& c : s1) c = _Lower(c);
        return s1;
    }
    clsString& LowerAllLetters() { _Value = LowerAllLetters(_Value); return *this; }

    // =====================================================================
    //                              CountLetter
    // =====================================================================
    static int CountLetter(const string& s, char Letter, bool MatchCase = true)
    {
        int counter = 0;
        for (char c : s)
        {
            if (MatchCase ? c == Letter : _Lower(c) == _Lower(Letter))
                counter++;
        }
        return counter;
    }
    int CountLetter(char Letter, bool MatchCase = true) const { return CountLetter(_Value, Letter, MatchCase); }

    // =====================================================================
    //                         PrintFirstLetterOfEachWord
    // =====================================================================
    static void PrintFirstLetterOfEachWord(const string& s1)
    {
        bool IsFirstLetter = true;
        for (size_t i = 0; i < s1.length(); i++)
        {
            if (s1[i] != ' ' && IsFirstLetter)
                cout << s1[i] << " ";

            IsFirstLetter = (s1[i] == ' ');
        }
    }
    void PrintFirstLetterOfEachWord() const { PrintFirstLetterOfEachWord(_Value); }

    // =====================================================================
    //                    IsVowel / CountVowels / PrintVowelsInString
    // =====================================================================
    static bool IsVowel(char Ch1)
    {
        Ch1 = _Lower(Ch1);
        return (Ch1 == 'a') || (Ch1 == 'e') || (Ch1 == 'i') || (Ch1 == 'o') || (Ch1 == 'u');
    }

    static int CountVowels(const string& s)
    {
        int counter = 0;
        for (char e : s)
            if (IsVowel(e))
                counter++;
        return counter;
    }
    int CountVowels() const { return CountVowels(_Value); }

    static void PrintVowelsInString(const string& s)
    {
        cout << "\nVowels in the string are : ";
        for (char e : s)
            if (IsVowel(e))
                cout << e << " ";
    }
    void PrintVowelsInString() const { PrintVowelsInString(_Value); }

    // =====================================================================
    //             UpperEachLetterOfEachWord / LowerEachLetterOfEachWord
    // =====================================================================
    static string UpperEachLetterOfEachWord(string s1)
    {
        bool IsFirstLetter = true;
        for (size_t i = 0; i < s1.length(); i++)
        {
            if (s1[i] != ' ' && IsFirstLetter)
                s1[i] = _Upper(s1[i]);

            IsFirstLetter = (s1[i] == ' ');
        }
        return s1;
    }
    clsString& UpperEachLetterOfEachWord() { _Value = UpperEachLetterOfEachWord(_Value); return *this; }

    static string LowerEachLetterOfEachWord(string s1)
    {
        bool IsFirstLetter = true;
        for (size_t i = 0; i < s1.length(); i++)
        {
            if (s1[i] != ' ' && IsFirstLetter)
                s1[i] = _Lower(s1[i]);

            IsFirstLetter = (s1[i] == ' ');
        }
        return s1;
    }
    clsString& LowerEachLetterOfEachWord() { _Value = LowerEachLetterOfEachWord(_Value); return *this; }

    // =====================================================================
    //             InvertLetterCase / InverAllStringLettersCase
    //   النسخة (string&) تعدّل النص الممرَّر وترجعه (كما في الأصل)،
    //   والنسخة (const string&) ترجع نسخة جديدة (للنصوص الثابتة).
    // =====================================================================
    static char InvertLetterCase(char c)
    {
        return isupper(static_cast<unsigned char>(c)) ? _Lower(c) : _Upper(c);
    }

    static string InverAllStringLettersCase(string& s)
    {
        for (char& c : s) c = InvertLetterCase(c);
        return s;
    }

    static string InverAllStringLettersCase(const string& s)
    {
        string Copy = s;
        return InverAllStringLettersCase(Copy);
    }

    // اسم بدون الخطأ الإملائي
    static string InvertAllStringLettersCase(const string& s) { return InverAllStringLettersCase(s); }

    clsString& InverAllStringLettersCase()
    {
        InverAllStringLettersCase(_Value);
        return *this;
    }

    // =====================================================================
    //               GetCapitalLerttersCount / GetSmallLerttersCount
    //                          CountCharacters
    //   (ترجع int بدل short حتى لا تفيض مع النصوص الطويلة)
    // =====================================================================
    static int GetCapitalLerttersCount(const string& S1)
    {
        int CapitalCount = 0;
        for (char c : S1)
            if (isupper(static_cast<unsigned char>(c)))
                CapitalCount++;
        return CapitalCount;
    }
    int GetCapitalLerttersCount() const { return GetCapitalLerttersCount(_Value); }

    static int GetSmallLerttersCount(const string& S1)
    {
        int SmallCount = 0;
        for (char c : S1)
            if (islower(static_cast<unsigned char>(c)))
                SmallCount++;
        return SmallCount;
    }
    int GetSmallLerttersCount() const { return GetSmallLerttersCount(_Value); }

    static int CountCharacters(const string& s, enWhatToCount WhatToCount = All)
    {
        if (WhatToCount == All)
            return static_cast<int>(s.length());

        return WhatToCount == CapitalLetter ? GetCapitalLerttersCount(s) : GetSmallLerttersCount(s);
    }
    int CountCharacters(enWhatToCount WhatToCount = All) const { return CountCharacters(_Value, WhatToCount); }

    // =====================================================================
    //                          ConvertNumToText
    //   (توسّع: 0 تعطي "Zero" بدل نص فارغ، والسالب يبدأ بـ "Minus"،
    //    ويدعم حتى Quintillion أي كامل مدى long long)
    // =====================================================================
    static string ConvertNumToText(long long Num)
    {
        if (Num == 0)
            return "Zero";

        static const char* Scales[] = {"", "Thousand", "Million", "Billion", "Trillion", "Quadrillion", "Quintillion"};

        const bool Negative = Num < 0;
        unsigned long long Rest = Negative ? 0ULL - static_cast<unsigned long long>(Num)
                                           : static_cast<unsigned long long>(Num);

        // نقسم الرقم إلى مجموعات من 3 أرقام (من اليمين)
        vector<unsigned int> Groups;
        while (Rest > 0)
        {
            Groups.push_back(static_cast<unsigned int>(Rest % 1000));
            Rest /= 1000;
        }

        string Result;
        for (size_t i = Groups.size(); i-- > 0;)
        {
            if (Groups[i] == 0)
                continue;

            if (!Result.empty()) Result += " ";
            Result += _Below1000(Groups[i]);
            if (i > 0)
                Result += string(" ") + Scales[i];
        }

        return Negative ? "Minus " + Result : Result;
    }

    // =====================================================================
    //                    Search: Contains / StartsWith ...
    //   للبحث بدون حساسية لحالة الأحرف استخدم النسخة static مع false
    // =====================================================================
    static int IndexOf(const string& s, const string& Text, bool MatchCase = true)   // -1 إذا لم يوجد
    {
        size_t Pos = MatchCase ? s.find(Text) : LowerAllLetters(s).find(LowerAllLetters(Text));
        return Pos == string::npos ? -1 : static_cast<int>(Pos);
    }
    int IndexOf(const string& Text) const { return IndexOf(_Value, Text); }

    static bool Contains(const string& s, const string& Text, bool MatchCase = true) { return IndexOf(s, Text, MatchCase) >= 0; }
    bool Contains(const string& Text) const { return Contains(_Value, Text); }

    static bool StartsWith(const string& s, const string& Prefix, bool MatchCase = true)
    {
        if (Prefix.length() > s.length()) return false;
        string Part = s.substr(0, Prefix.length());
        return MatchCase ? Part == Prefix : LowerAllLetters(Part) == LowerAllLetters(Prefix);
    }
    bool StartsWith(const string& Prefix) const { return StartsWith(_Value, Prefix); }

    static bool EndsWith(const string& s, const string& Suffix, bool MatchCase = true)
    {
        if (Suffix.length() > s.length()) return false;
        string Part = s.substr(s.length() - Suffix.length());
        return MatchCase ? Part == Suffix : LowerAllLetters(Part) == LowerAllLetters(Suffix);
    }
    bool EndsWith(const string& Suffix) const { return EndsWith(_Value, Suffix); }

    static int CountWord(const string& s, const string& Word, bool MatchCase = true)   // كلمات كاملة
    {
        int Count = 0;
        for (const string& W : SplitString(s, " "))
            if (MatchCase ? W == Word : LowerAllLetters(W) == LowerAllLetters(Word))
                Count++;
        return Count;
    }
    int CountWord(const string& Word) const { return CountWord(_Value, Word); }

    // =====================================================================
    //                          Remove / Clean
    // =====================================================================
    static string RemoveExtraSpaces(const string& s) { return JoinString(SplitString(s, " "), " "); }
    clsString& RemoveExtraSpaces() { _Value = RemoveExtraSpaces(_Value); return *this; }

    static string RemoveChar(const string& s, char Ch)
    {
        string Result;
        for (char c : s)
            if (c != Ch) Result += c;
        return Result;
    }
    clsString& RemoveChar(char Ch) { _Value = RemoveChar(_Value, Ch); return *this; }

    static string RemoveAllSpaces(const string& s) { return RemoveChar(s, ' '); }
    clsString& RemoveAllSpaces() { _Value = RemoveAllSpaces(_Value); return *this; }

    static string RemoveDigits(const string& s)
    {
        string Result;
        for (char c : s)
            if (!isdigit(static_cast<unsigned char>(c))) Result += c;
        return Result;
    }
    clsString& RemoveDigits() { _Value = RemoveDigits(_Value); return *this; }

    static string RemoveDuplicateWords(const string& s)   // يبقي أول ظهور
    {
        vector<string> Unique;
        for (const string& W : SplitString(s, " "))
        {
            bool Found = false;
            for (const string& U : Unique)
                if (U == W) { Found = true; break; }
            if (!Found) Unique.push_back(W);
        }
        return JoinString(Unique, " ");
    }
    clsString& RemoveDuplicateWords() { _Value = RemoveDuplicateWords(_Value); return *this; }

    // =====================================================================
    //                   Format: Pad / Center / Reverse / Repeat
    // =====================================================================
    static string PadLeft(const string& s, size_t Width, char Fill = ' ')
    {
        return s.length() >= Width ? s : string(Width - s.length(), Fill) + s;
    }
    clsString& PadLeft(size_t Width, char Fill = ' ') { _Value = PadLeft(_Value, Width, Fill); return *this; }

    static string PadRight(const string& s, size_t Width, char Fill = ' ')
    {
        return s.length() >= Width ? s : s + string(Width - s.length(), Fill);
    }
    clsString& PadRight(size_t Width, char Fill = ' ') { _Value = PadRight(_Value, Width, Fill); return *this; }

    static string Center(const string& s, size_t Width, char Fill = ' ')
    {
        if (s.length() >= Width) return s;
        return PadRight(PadLeft(s, s.length() + (Width - s.length()) / 2, Fill), Width, Fill);
    }
    clsString& Center(size_t Width, char Fill = ' ') { _Value = Center(_Value, Width, Fill); return *this; }

    static string Reverse(const string& s) { return string(s.rbegin(), s.rend()); }
    clsString& Reverse() { _Value = Reverse(_Value); return *this; }

    static string Repeat(const string& s, size_t Times)
    {
        string Result;
        for (size_t i = 0; i < Times; i++) Result += s;
        return Result;
    }
    clsString& Repeat(size_t Times) { _Value = Repeat(_Value, Times); return *this; }

    // =====================================================================
    //          IsAllAllowed / RemoveCharacters  (تستخدمها clsInputValidate)
    // =====================================================================
    // true إذا كل الأحرف من النوع المطلوب (والنص ليس فارغاً)
    static bool IsAllAllowed(const string& s, enValidChar type)
    {
        if (s.empty()) return false;
        for (char c : s)
            if (!IsAllowed(c, type)) return false;
        return true;
    }

    // يحذف كل حرف موجود في Chars:  RemoveCharacters("0599-12 34", "- ")
    static string RemoveCharacters(const string& s, const string& Chars)
    {
        string Result;
        for (char c : s)
            if (Chars.find(c) == string::npos) Result += c;
        return Result;
    }
    clsString& RemoveCharacters(const string& Chars) { _Value = RemoveCharacters(_Value, Chars); return *this; }

    // =====================================================================
    //          enCharKind: فحص ومعالجة النص حرفاً حرفاً حسب النوع
    //   Letter, Digit, LetterOrDigit, Capital, Small, Symbol, Space, Vowel, Consonant
    //   مثال:  clsString::HasKind("Ab1!", clsString::enCharKind::Symbol)  -> true
    //          clsString::CountKind(S, clsString::enCharKind::Digit)
    // =====================================================================
    static bool IsCharOfKind(char ch, enCharKind Kind)
    {
        unsigned char c = static_cast<unsigned char>(ch);
        switch (Kind)
        {
        case enCharKind::Letter:        return isalpha(c) != 0;
        case enCharKind::Digit:         return isdigit(c) != 0;
        case enCharKind::LetterOrDigit: return isalnum(c) != 0;
        case enCharKind::Capital:       return isupper(c) != 0;
        case enCharKind::Small:         return islower(c) != 0;
        case enCharKind::Symbol:        return ispunct(c) != 0;
        case enCharKind::Space:         return isspace(c) != 0;
        case enCharKind::Vowel:         return IsVowel(ch);
        case enCharKind::Consonant:     return isalpha(c) && !IsVowel(ch);
        }
        return false;
    }

    static string GetKindName(enCharKind Kind)
    {
        switch (Kind)
        {
        case enCharKind::Letter:        return "Letters";
        case enCharKind::Digit:         return "Digits";
        case enCharKind::LetterOrDigit: return "Letters or digits";
        case enCharKind::Capital:       return "Capital letters";
        case enCharKind::Small:         return "Small letters";
        case enCharKind::Symbol:        return "Symbols";
        case enCharKind::Space:         return "Spaces";
        case enCharKind::Vowel:         return "Vowels";
        case enCharKind::Consonant:     return "Consonants";
        }
        return "";
    }

    // ---------------- Has / IsAll / Count ----------------
    static bool HasKind(const string& s, enCharKind Kind)
    {
        for (char c : s)
            if (IsCharOfKind(c, Kind)) return true;
        return false;
    }
    bool HasKind(enCharKind Kind) const { return HasKind(_Value, Kind); }

    // true إذا كل الأحرف من النوع المطلوب (والنص ليس فارغاً)
    static bool IsAllKind(const string& s, enCharKind Kind)
    {
        if (s.empty()) return false;
        for (char c : s)
            if (!IsCharOfKind(c, Kind)) return false;
        return true;
    }
    bool IsAllKind(enCharKind Kind) const { return IsAllKind(_Value, Kind); }

    // true إذا وُجد كل نوع في القائمة مرة على الأقل (مفيد لكلمات المرور)
    static bool HasAllKinds(const string& s, const vector<enCharKind>& Kinds)
    {
        for (enCharKind Kind : Kinds)
            if (!HasKind(s, Kind)) return false;
        return true;
    }
    bool HasAllKinds(const vector<enCharKind>& Kinds) const { return HasAllKinds(_Value, Kinds); }

    static int CountKind(const string& s, enCharKind Kind)
    {
        int Counter = 0;
        for (char c : s)
            if (IsCharOfKind(c, Kind)) Counter++;
        return Counter;
    }
    int CountKind(enCharKind Kind) const { return CountKind(_Value, Kind); }

    // ---------------- Find / Positions ----------------
    static int FindFirstKind(const string& s, enCharKind Kind)   // -1 إذا لم يوجد
    {
        for (size_t i = 0; i < s.length(); i++)
            if (IsCharOfKind(s[i], Kind)) return static_cast<int>(i);
        return -1;
    }
    int FindFirstKind(enCharKind Kind) const { return FindFirstKind(_Value, Kind); }

    static int FindLastKind(const string& s, enCharKind Kind)    // -1 إذا لم يوجد
    {
        for (size_t i = s.length(); i-- > 0;)
            if (IsCharOfKind(s[i], Kind)) return static_cast<int>(i);
        return -1;
    }
    int FindLastKind(enCharKind Kind) const { return FindLastKind(_Value, Kind); }

    static vector<int> PositionsOfKind(const string& s, enCharKind Kind)
    {
        vector<int> vPositions;
        for (size_t i = 0; i < s.length(); i++)
            if (IsCharOfKind(s[i], Kind)) vPositions.push_back(static_cast<int>(i));
        return vPositions;
    }
    vector<int> PositionsOfKind(enCharKind Kind) const { return PositionsOfKind(_Value, Kind); }

    // ---------------- Keep / Remove / Replace ----------------
    // يرجع الأحرف من هذا النوع فقط:  KeepKind("a1b2", Digit) -> "12"
    static string KeepKind(const string& s, enCharKind Kind)
    {
        string Result;
        for (char c : s)
            if (IsCharOfKind(c, Kind)) Result += c;
        return Result;
    }
    clsString& KeepKind(enCharKind Kind) { _Value = KeepKind(_Value, Kind); return *this; }

    // يحذف الأحرف من هذا النوع:  RemoveKind("a1b2", Digit) -> "ab"
    static string RemoveKind(const string& s, enCharKind Kind)
    {
        string Result;
        for (char c : s)
            if (!IsCharOfKind(c, Kind)) Result += c;
        return Result;
    }
    clsString& RemoveKind(enCharKind Kind) { _Value = RemoveKind(_Value, Kind); return *this; }

    // يستبدل كل حرف من هذا النوع بحرف واحد:  ReplaceKind("a1b2", Digit, '#') -> "a#b#"
    static string ReplaceKind(string s, enCharKind Kind, char With)
    {
        for (char& c : s)
            if (IsCharOfKind(c, Kind)) c = With;
        return s;
    }
    clsString& ReplaceKind(enCharKind Kind, char With) { _Value = ReplaceKind(_Value, Kind, With); return *this; }

    // ---------------- Walk char by char ----------------
    // Action(الحرف, مكانه) يُنفَّذ لكل حرف (أو لكل حرف من النوع المطلوب)
    static void ForEachChar(const string& s, const function<void(char, size_t)>& Action)
    {
        for (size_t i = 0; i < s.length(); i++)
            Action(s[i], i);
    }

    static void ForEachCharOfKind(const string& s, enCharKind Kind, const function<void(char, size_t)>& Action)
    {
        for (size_t i = 0; i < s.length(); i++)
            if (IsCharOfKind(s[i], Kind)) Action(s[i], i);
    }

    static void PrintCharsOfKind(const string& s, enCharKind Kind)
    {
        cout << GetKindName(Kind) << " : ";
        ForEachCharOfKind(s, Kind, [](char c, size_t) { cout << c << " "; });
        cout << endl;
    }
    void PrintCharsOfKind(enCharKind Kind) const { PrintCharsOfKind(_Value, Kind); }

    static void PrintCharStatistics(const string& s)
    {
        static const enCharKind Kinds[] = {enCharKind::Letter, enCharKind::Capital, enCharKind::Small,
                                           enCharKind::Vowel, enCharKind::Consonant, enCharKind::Digit,
                                           enCharKind::Symbol, enCharKind::Space};
        cout << "Total characters : " << s.length() << endl;
        for (enCharKind Kind : Kinds)
            cout << setw(18) << left << GetKindName(Kind) << ": " << CountKind(s, Kind) << endl;
        cout << "Words            : " << GetWords(s).size() << endl;
    }
    void PrintCharStatistics() const { PrintCharStatistics(_Value); }

    // ---------------- Words ----------------
    // الكلمات = تتابع أحرف/أرقام، وأي رمز أو مسافة يفصل بينها:  "Hi, it's 5pm!" -> Hi, it, s, 5pm
    static vector<string> GetWords(const string& s)
    {
        vector<string> vWords;
        string Word;
        for (char c : s)
        {
            if (IsCharOfKind(c, enCharKind::LetterOrDigit))
                Word += c;
            else if (!Word.empty())
            {
                vWords.push_back(Word);
                Word.clear();
            }
        }
        if (!Word.empty()) vWords.push_back(Word);
        return vWords;
    }
    vector<string> GetWords() const { return GetWords(_Value); }

    static int CountRealWords(const string& s) { return static_cast<int>(GetWords(s).size()); }   // بخلاف CountWords لا تتأثر بالرموز
    int CountRealWords() const { return CountRealWords(_Value); }

    // =====================================================================
    //             Convert: نص -> رقم / bool  (بدون استثناءات)
    //   TryConvertTo...  ترجع true عند النجاح وتضع النتيجة في Result
    //   ConvertTo...     ترجع النتيجة، أو DefaultValue عند الفشل
    // =====================================================================
    static bool TryConvertToInt(const string& s, int& Result)
    {
        string S1 = Trim(s);
        if (S1.empty()) return false;

        try
        {
            size_t ParsedCharacters = 0;
            int Value = stoi(S1, &ParsedCharacters);
            if (ParsedCharacters != S1.length()) return false;
            Result = Value;
            return true;
        }
        catch (const invalid_argument&) { return false; }
        catch (const out_of_range&) { return false; }
    }
    bool TryConvertToInt(int& Result) const { return TryConvertToInt(_Value, Result); }

    static int ConvertToInt(const string& s, int DefaultValue = 0)
    {
        int Result;
        return TryConvertToInt(s, Result) ? Result : DefaultValue;
    }
    int ConvertToInt(int DefaultValue = 0) const { return ConvertToInt(_Value, DefaultValue); }

    static bool TryConvertToDouble(const string& s, double& Result)
    {
        string S1 = Trim(s);
        // نمنع النصوص مثل "0x10" و "inf" و "nan" التي يقبلها stod
        if (S1.empty() || S1.find_first_not_of("0123456789+-.eE") != string::npos) return false;

        try
        {
            size_t ParsedCharacters = 0;
            double Value = stod(S1, &ParsedCharacters);
            if (ParsedCharacters != S1.length() || !isfinite(Value)) return false;
            Result = Value;
            return true;
        }
        catch (const invalid_argument&) { return false; }
        catch (const out_of_range&) { return false; }
    }
    bool TryConvertToDouble(double& Result) const { return TryConvertToDouble(_Value, Result); }

    static double ConvertToDouble(const string& s, double DefaultValue = 0.0)
    {
        double Result;
        return TryConvertToDouble(s, Result) ? Result : DefaultValue;
    }
    double ConvertToDouble(double DefaultValue = 0.0) const { return ConvertToDouble(_Value, DefaultValue); }

    // true / yes / y / on / 1   و   false / no / n / off / 0  (بدون حساسية للحالة)
    static bool TryConvertToBool(const string& s, bool& Result)
    {
        string S1 = LowerAllLetters(Trim(s));

        if (S1 == "true" || S1 == "yes" || S1 == "y" || S1 == "on" || S1 == "1")
        {
            Result = true;
            return true;
        }
        if (S1 == "false" || S1 == "no" || S1 == "n" || S1 == "off" || S1 == "0")
        {
            Result = false;
            return true;
        }
        return false;
    }
    bool TryConvertToBool(bool& Result) const { return TryConvertToBool(_Value, Result); }

    static bool ConvertToBool(const string& s, bool DefaultValue = false)
    {
        bool Result;
        return TryConvertToBool(s, Result) ? Result : DefaultValue;
    }
    bool ConvertToBool(bool DefaultValue = false) const { return ConvertToBool(_Value, DefaultValue); }

    // =====================================================================
    //                    Format: تنسيق الأرقام والنصوص
    // =====================================================================
    // 1234567 -> "1,234,567"      -1234 -> "-1,234"
    static string FormatNumberWithCommas(long long Num)
    {
        const bool Negative = Num < 0;
        unsigned long long Rest = Negative ? 0ULL - static_cast<unsigned long long>(Num)
                                           : static_cast<unsigned long long>(Num);
        string Digits = to_string(Rest);
        string Result;

        for (size_t i = 0; i < Digits.length(); i++)
        {
            if (i > 0 && (Digits.length() - i) % 3 == 0) Result += ',';
            Result += Digits[i];
        }
        return Negative ? "-" + Result : Result;
    }

    // 1234567.891 , 2 -> "1,234,567.89"
    static string FormatDecimalWithCommas(double Num, short Decimals = 2)
    {
        ostringstream Stream;
        Stream << fixed << setprecision(Decimals) << Num;

        string Text = Stream.str();
        string Sign = (!Text.empty() && Text[0] == '-') ? "-" : "";
        if (!Sign.empty()) Text = Text.substr(1);

        size_t Dot = Text.find('.');
        string IntegerPart = Text.substr(0, Dot);
        string FractionPart = (Dot == string::npos) ? "" : Text.substr(Dot);

        return Sign + FormatNumberWithCommas(stoll(IntegerPart)) + FractionPart;
    }

    // أول حرف في النص فقط يصير كبيراً:  "hello world" -> "Hello world"
    static string CapitalizeFirstLetter(string s)
    {
        if (!s.empty()) s[0] = _Upper(s[0]);
        return s;
    }
    clsString& CapitalizeFirstLetter() { _Value = CapitalizeFirstLetter(_Value); return *this; }

    // أول حرف من كل كلمة كبير والباقي صغير:  "hELLO wORLD" -> "Hello World"
    static string ConvertToTitleCase(const string& s) { return UpperEachLetterOfEachWord(LowerAllLetters(s)); }
    clsString& ConvertToTitleCase() { _Value = ConvertToTitleCase(_Value); return *this; }

    // يقص النص إلى MaxLength حرف (مع حساب طول Ellipsis):  ("Hello World", 8) -> "Hello..."
    static string TruncateWithEllipsis(const string& s, size_t MaxLength, const string& Ellipsis = "...")
    {
        if (s.length() <= MaxLength) return s;
        if (MaxLength <= Ellipsis.length()) return Ellipsis.substr(0, MaxLength);
        return s.substr(0, MaxLength - Ellipsis.length()) + Ellipsis;
    }
    clsString& TruncateWithEllipsis(size_t MaxLength, const string& Ellipsis = "...")
    {
        _Value = TruncateWithEllipsis(_Value, MaxLength, Ellipsis);
        return *this;
    }

    // يوزّع الكلمات على أسطر طول كل منها لا يزيد عن Width (الكلمة الأطول من Width تبقى في سطر لوحدها)
    static vector<string> WrapTextToLines(const string& s, size_t Width)
    {
        if (Width == 0)
            throw invalid_argument("Width must be greater than zero.");

        vector<string> vLines;
        string Line;

        for (const string& Word : SplitString(s, " "))
        {
            if (!Line.empty() && Line.length() + 1 + Word.length() > Width)
            {
                vLines.push_back(Line);
                Line.clear();
            }
            Line += (Line.empty() ? "" : " ") + Word;
        }

        if (!Line.empty()) vLines.push_back(Line);
        return vLines;
    }
    vector<string> WrapTextToLines(size_t Width) const { return WrapTextToLines(_Value, Width); }

    static string WrapText(const string& s, size_t Width) { return JoinString(WrapTextToLines(s, Width), "\n"); }
    clsString& WrapText(size_t Width) { _Value = WrapText(_Value, Width); return *this; }

    // =====================================================================
    //                              Compare
    // =====================================================================
    static bool EqualsIgnoreCase(const string& s1, const string& s2) { return LowerAllLetters(s1) == LowerAllLetters(s2); }
    bool EqualsIgnoreCase(const string& s2) const { return EqualsIgnoreCase(_Value, s2); }

    // يتجاهل الحالة والمسافات والرموز:  "A man, a plan, a canal: Panama" -> true
    static bool IsPalindrome(const string& s)
    {
        string Clean = LowerAllLetters(KeepKind(s, enCharKind::LetterOrDigit));
        return !Clean.empty() && equal(Clean.begin(), Clean.end(), Clean.rbegin());
    }
    bool IsPalindrome() const { return IsPalindrome(_Value); }

    // نفس الأحرف بترتيب مختلف (يتجاهل الحالة والمسافات والرموز):  "Listen" و "Silent" -> true
    static bool IsAnagram(const string& s1, const string& s2)
    {
        string Clean1 = LowerAllLetters(KeepKind(s1, enCharKind::LetterOrDigit));
        string Clean2 = LowerAllLetters(KeepKind(s2, enCharKind::LetterOrDigit));
        sort(Clean1.begin(), Clean1.end());
        sort(Clean2.begin(), Clean2.end());
        return !Clean1.empty() && Clean1 == Clean2;
    }
    bool IsAnagram(const string& s2) const { return IsAnagram(_Value, s2); }

    // =====================================================================
    //                      Mask / Slug / Escape / Case style
    // =====================================================================
    // يخفي كل النص ما عدا آخر VisibleLast أحرف:  ("1234567890", 4) -> "******7890"
    static string MaskString(const string& s, size_t VisibleLast = 4, char MaskChar = '*')
    {
        if (s.length() <= VisibleLast) return string(s.length(), MaskChar);
        return string(s.length() - VisibleLast, MaskChar) + s.substr(s.length() - VisibleLast);
    }
    clsString& MaskString(size_t VisibleLast = 4, char MaskChar = '*') { _Value = MaskString(_Value, VisibleLast, MaskChar); return *this; }

    // "ahmed@gmail.com" -> "a****@gmail.com"
    static string MaskEmail(const string& s)
    {
        size_t At = s.find('@');
        if (At == string::npos || At == 0) return MaskString(s, 0);
        return s.substr(0, 1) + string(At - 1, '*') + s.substr(At);
    }
    clsString& MaskEmail() { _Value = MaskEmail(_Value); return *this; }

    // "Hello, World! 2026" -> "hello-world-2026"
    static string ConvertToSlug(const string& s)
    {
        vector<string> vWords = GetWords(s);
        for (string& Word : vWords) Word = LowerAllLetters(Word);
        return JoinString(vWords, "-");
    }
    clsString& ConvertToSlug() { _Value = ConvertToSlug(_Value); return *this; }

    // "my var name" -> "my_var_name"
    static string ConvertToSnakeCase(const string& s)
    {
        vector<string> vWords = GetWords(s);
        for (string& Word : vWords) Word = LowerAllLetters(Word);
        return JoinString(vWords, "_");
    }
    clsString& ConvertToSnakeCase() { _Value = ConvertToSnakeCase(_Value); return *this; }

    // "my var name" -> "myVarName"
    static string ConvertToCamelCase(const string& s)
    {
        vector<string> vWords = GetWords(s);
        for (size_t i = 0; i < vWords.size(); i++)
            vWords[i] = (i == 0) ? LowerAllLetters(vWords[i]) : ConvertToTitleCase(vWords[i]);
        return JoinString(vWords, "");
    }
    clsString& ConvertToCamelCase() { _Value = ConvertToCamelCase(_Value); return *this; }

    // يحوّل & < > " ' إلى رموز HTML الآمنة
    static string EscapeHtmlCharacters(const string& s)
    {
        string Result;
        for (char c : s)
        {
            switch (c)
            {
            case '&':  Result += "&amp;";  break;
            case '<':  Result += "&lt;";   break;
            case '>':  Result += "&gt;";   break;
            case '"':  Result += "&quot;"; break;
            case '\'': Result += "&#39;";  break;
            default:   Result += c;
            }
        }
        return Result;
    }
    clsString& EscapeHtmlCharacters() { _Value = EscapeHtmlCharacters(_Value); return *this; }

    // =====================================================================
    //              Caesar cipher (تشفير بسيط للتعلم، وليس للحماية)
    //   يزيح الأحرف الإنجليزية فقط بمقدار Key ويحافظ على الحالة وعلى باقي الرموز
    // =====================================================================
    static string EncryptTextByCaesar(string s, int Key)
    {
        const int Shift = ((Key % 26) + 26) % 26;

        for (char& c : s)
        {
            if (isupper(static_cast<unsigned char>(c)))
                c = static_cast<char>('A' + (c - 'A' + Shift) % 26);
            else if (islower(static_cast<unsigned char>(c)))
                c = static_cast<char>('a' + (c - 'a' + Shift) % 26);
        }
        return s;
    }
    clsString& EncryptTextByCaesar(int Key) { _Value = EncryptTextByCaesar(_Value, Key); return *this; }

    static string DecryptTextByCaesar(const string& s, int Key) { return EncryptTextByCaesar(s, -Key); }
    clsString& DecryptTextByCaesar(int Key) { _Value = DecryptTextByCaesar(_Value, Key); return *this; }

    // =====================================================================
    //          تشفير بمفتاح نصي (Vigenere على الأحرف المطبوعة)
    //   EncryptTextUsingKey("Hello", "key")  ثم  DecryptTextUsingKey بنفس المفتاح
    //   الناتج يبقى أحرفاً مطبوعة، فيصلح للحفظ في ملف نصي. للتعلم فقط وليس للحماية.
    //   المفتاح الفارغ يرمي invalid_argument.
    // =====================================================================
    static string EncryptTextUsingKey(const string& s, const string& Key) { return _ShiftTextByKey(s, Key, true); }
    clsString& EncryptTextUsingKey(const string& Key) { _Value = EncryptTextUsingKey(_Value, Key); return *this; }

    static string DecryptTextUsingKey(const string& s, const string& Key) { return _ShiftTextByKey(s, Key, false); }
    clsString& DecryptTextUsingKey(const string& Key) { _Value = DecryptTextUsingKey(_Value, Key); return *this; }

    // كل حرف في النص يطابق نوعاً واحداً على الأقل من القائمة (والنص ليس فارغاً)
    // مثال: IsAllOfKinds("Ahmed Ali", {enCharKind::Letter, enCharKind::Space}) -> true
    static bool IsAllOfKinds(const string& s, const vector<enCharKind>& Kinds)
    {
        if (s.empty() || Kinds.empty()) return false;

        for (char c : s)
        {
            bool Matched = false;
            for (enCharKind Kind : Kinds)
            {
                if (IsCharOfKind(c, Kind)) { Matched = true; break; }
            }
            if (!Matched) return false;
        }
        return true;
    }
    bool IsAllOfKinds(const vector<enCharKind>& Kinds) const { return IsAllOfKinds(_Value, Kinds); }

    // =====================================================================
    //          Records: سطر في ملف  <->  حقول   (الفاصل الافتراضي #//#)
    //   SplitString تتجاهل الأجزاء الفارغة، لذلك الحقل الفارغ (مثل رقم هاتف غير مدخل)
    //   كان سيُحذف ويُزيح الحقول التالية. هذه النسخة تُبقي الحقول الفارغة.
    //   "Ahmed#//##//#30"  ->  {"Ahmed", "", "30"}
    // =====================================================================
    static vector<string> SplitStringKeepEmptyParts(const string& s, const string& Delimiter)
    {
        if (Delimiter.empty())
            throw invalid_argument("Delimiter cannot be empty.");

        vector<string> vString;
        size_t Start = 0, Pos;

        while ((Pos = s.find(Delimiter, Start)) != string::npos)
        {
            vString.push_back(s.substr(Start, Pos - Start));
            Start = Pos + Delimiter.length();
        }

        vString.push_back(s.substr(Start));
        return vString;
    }
    vector<string> SplitStringKeepEmptyParts(const string& Delimiter) const { return SplitStringKeepEmptyParts(_Value, Delimiter); }

    static vector<string> ConvertLineToRecord(const string& Line, const string& Delimiter = "#//#")
    {
        return SplitStringKeepEmptyParts(Line, Delimiter);
    }

    // يرمي invalid_argument إذا احتوى أي حقل على الفاصل أو سطر جديد، لأن السجل لن يُقرأ بشكل صحيح بعد ذلك
    static string ConvertRecordToLine(const vector<string>& Record, const string& Delimiter = "#//#")
    {
        if (Delimiter.empty())
            throw invalid_argument("Delimiter cannot be empty.");

        for (const string& Field : Record)
        {
            if (Field.find(Delimiter) != string::npos || Field.find_first_of("\r\n") != string::npos)
                throw invalid_argument("A field contains the delimiter or a line break.");
        }
        return JoinString(Record, Delimiter);
    }

    // =====================================================================
    //                    Table: طباعة جداول منسقة (أحرف إنجليزية)
    //   PrintTable({"Name","Age"}, {{"Ahmed","30"},{"Sara","5"}});
    //   Name  | Age
    //   ------------
    //   Ahmed | 30
    // =====================================================================
    // يحاذي النص داخل عرض ثابت، والنص الأطول يُقص مع ...
    static string AlignText(const string& s, size_t Width, enAlignment Alignment = enAlignment::Left)
    {
        string Text = TruncateWithEllipsis(s, Width);

        switch (Alignment)
        {
        case enAlignment::Right:  return PadLeft(Text, Width);
        case enAlignment::Center: return Center(Text, Width);
        default:                  return PadRight(Text, Width);
        }
    }

    // عرض كل عمود = أطول خلية فيه، بحد أقصى MaxColumnWidth
    static vector<size_t> GetColumnWidths(const vector<vector<string>>& Table, size_t MaxColumnWidth = 30)
    {
        if (MaxColumnWidth == 0) MaxColumnWidth = 1;

        vector<size_t> vWidths;
        for (const vector<string>& Row : Table)
        {
            if (Row.size() > vWidths.size()) vWidths.resize(Row.size(), 1);

            for (size_t i = 0; i < Row.size(); i++)
                vWidths[i] = max(vWidths[i], min(Row[i].length(), MaxColumnWidth));
        }
        return vWidths;
    }

    static string FormatTableRow(const vector<string>& Row, const vector<size_t>& Widths,
                                 enAlignment Alignment = enAlignment::Left, const string& Separator = " | ")
    {
        string Line;
        for (size_t i = 0; i < Widths.size(); i++)
        {
            if (i > 0) Line += Separator;
            Line += AlignText(i < Row.size() ? Row[i] : "", Widths[i], Alignment);
        }
        return Line;
    }

    static string FormatTableLine(const vector<size_t>& Widths, char LineChar = '-', size_t SeparatorLength = 3)
    {
        size_t Total = 0;
        for (size_t Width : Widths) Total += Width;
        if (!Widths.empty()) Total += (Widths.size() - 1) * SeparatorLength;

        return string(Total, LineChar);
    }

    static void PrintTable(const vector<string>& Headers, const vector<vector<string>>& Rows,
                           size_t MaxColumnWidth = 30, enAlignment Alignment = enAlignment::Left)
    {
        vector<vector<string>> Table;
        Table.push_back(Headers);
        Table.insert(Table.end(), Rows.begin(), Rows.end());

        vector<size_t> vWidths = GetColumnWidths(Table, MaxColumnWidth);

        cout << FormatTableRow(Headers, vWidths, enAlignment::Center) << endl;
        cout << FormatTableLine(vWidths) << endl;
        for (const vector<string>& Row : Rows)
            cout << FormatTableRow(Row, vWidths, Alignment) << endl;
        cout << FormatTableLine(vWidths) << endl;
    }
};