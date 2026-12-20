#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <initializer_list>
#include "MyRandomLib.h"
#include "MyMathLib.h"
#include "MyInputOutputLib.h"

using namespace std;

///////////////////////////////////////////////////////////////////////////
//////////////////////////// clsArray ////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
/*
  طرق الاستخدام:

  1) بدون object (دوال static) وبأي صيغة إدخال:
        clsArray::PrintArray(arr, 5);            // مصفوفة عادية + الطول
        clsArray::PrintArray(vec);               // vector<int>
        int Max = clsArray::MaxNumberInArray(arr, 5);

  2) مع object، وبدون قيم في البداية:
        clsArray A;                              // فارغ
        A.AddArrayElement(10);
        A.FillArrayWithRandomNumbers(8);         // يملأه بـ 8 أرقام عشوائية

  3) مع object، وبقيم في البداية (بأي صيغة):
        clsArray B(5);                           // 5 عناصر قيمتها 0
        clsArray C(arr, 5);                      // من مصفوفة عادية
        clsArray D(vec);                         // من vector
        clsArray E({ 1, 2, 3, 4 });              // من قائمة قيم
*/

class clsArray
{
private:

    vector<int> _Items;

    // ---------- دوال مساعدة داخلية ----------
    static vector<int> _ToVector(const int arr[], int Length)
    {
        if (arr == nullptr || Length <= 0)
            return vector<int>();
        return vector<int>(arr, arr + Length);
    }

    static void _ToArray(const vector<int>& v, int arr[], int& Length)
    {
        Length = (int)v.size();
        for (int i = 0; i < Length; i++)
            arr[i] = v[i];
    }

    // يستدعي InitializeRandom مرة واحدة فقط
    // (استدعاؤه كل مرة يعيد نفس الأرقام إذا كان في نفس الثانية)
    static void _InitRandom()
    {
        static bool Done = false;
        if (!Done)
        {
            clsRandom::InitializeRandom();
            Done = true;
        }
    }

    static void _SetLength(vector<int>& v, int Length)
    {
        if (Length >= 0)
            v.resize(Length);
    }

public:

    // =====================================================================
    //                           Constructors
    //   كلها اختيارية: يمكن إنشاء object فارغ أو بأي صيغة قيم
    // =====================================================================
    clsArray() {}

    explicit clsArray(int Length, int Value = 0)
        : _Items(Length > 0 ? Length : 0, Value) {}

    clsArray(const int arr[], int Length)
        : _Items(_ToVector(arr, Length)) {}

    clsArray(const vector<int>& v)
        : _Items(v) {}

    clsArray(initializer_list<int> List)
        : _Items(List) {}

    // =====================================================================
    //                        Properties / Access
    // =====================================================================
    int GetLength() const { return (int)_Items.size(); }
#if defined(_MSC_VER) && !defined(__clang__)
    __declspec(property(get = GetLength)) int Length;
#endif

    const vector<int>& GetItems() const { return _Items; }
    void SetItems(const vector<int>& v) { _Items = v; }
    void SetItems(const int arr[], int ArrLength) { _Items = _ToVector(arr, ArrLength); }
#if defined(_MSC_VER) && !defined(__clang__)
    __declspec(property(get = GetItems, put = SetItems)) vector<int> Items;
#endif

    int& operator[](int Index) { return _Items[Index]; }
    const int& operator[](int Index) const { return _Items[Index]; }

    bool IsEmpty() const { return _Items.empty(); }
    void Clear() { _Items.clear(); }

    // =====================================================================
    //                            ReadArray
    // =====================================================================
    static void ReadArray(vector<int>& v)
    {
        int n;
        cout << "\nEnter number of elements:\n";
        cin >> n;
        if (n < 0) n = 0;
        v.assign(n, 0);

        cout << "\nEnter array elements: \n";
        for (int i = 0; i < n; i++)
        {
            cout << "Element [" << i + 1 << "] : ";
            cin >> v[i];
        }
        cout << endl;
    }

    static void ReadArray(int arr[], int& arrLength)
    {
        vector<int> v;
        ReadArray(v);
        _ToArray(v, arr, arrLength);
    }

    void ReadArray() { ReadArray(_Items); }

    // =====================================================================
    //                            PrintArray
    // =====================================================================
    static void PrintArray(const vector<int>& v)
    {
        for (size_t i = 0; i < v.size(); i++)
            cout << v[i] << " ";
        cout << "\n";
    }

    static void PrintArray(const int arr[], int arrLength)
    {
        PrintArray(_ToVector(arr, arrLength));
    }

    void PrintArray() const { PrintArray(_Items); }

    // =====================================================================
    //                    FillArrayWithRandomNumbers
    //   (Length = -1 يعني: استخدم الطول الحالي)
    // =====================================================================
    static void FillArrayWithRandomNumbers(vector<int>& v, int Length = -1, int From = 1, int To = 100)
    {
        _InitRandom();
        _SetLength(v, Length);
        for (size_t i = 0; i < v.size(); i++)
            v[i] = clsRandom::RandomIntNumber(From, To);
    }

    static void FillArrayWithRandomNumbers(int arr[], int arrLength, int From = 1, int To = 100)
    {
        _InitRandom();
        for (int i = 0; i < arrLength; i++)
            arr[i] = clsRandom::RandomIntNumber(From, To);
    }

    void FillArrayWithRandomNumbers(int Length = -1, int From = 1, int To = 100)
    {
        FillArrayWithRandomNumbers(_Items, Length, From, To);
    }

    // =====================================================================
    //                FillArrayWithRandomNumbersFromUser
    //   يسأل المستخدم عن العدد ثم يملأ بأرقام عشوائية
    // =====================================================================
    static void FillArrayWithRandomNumbersFromUser(vector<int>& v, int From = 1, int To = 100)
    {
        int n;
        cout << "\nEnter number of elements:\n";
        cin >> n;
        FillArrayWithRandomNumbers(v, n < 0 ? 0 : n, From, To);
    }

    static void FillArrayWithRandomNumbersFromUser(int arr[], int& arrLength, int From = 1, int To = 100)
    {
        cout << "\nEnter number of elements:\n";
        cin >> arrLength;
        if (arrLength < 0) arrLength = 0;
        FillArrayWithRandomNumbers(arr, arrLength, From, To);
    }

    void FillArrayWithRandomNumbersFromUser(int From = 1, int To = 100)
    {
        FillArrayWithRandomNumbersFromUser(_Items, From, To);
    }

    // =====================================================================
    //                    MaxNumberInArray / MinNumberInArray
    //   (أُصلح: القيمة الابتدائية للأكبر كانت 0 فتفشل مع الأرقام السالبة)
    // =====================================================================
    static int MaxNumberInArray(const vector<int>& v)
    {
        if (v.empty()) return 0;
        int Max = v[0];
        for (size_t i = 1; i < v.size(); i++)
            if (v[i] > Max) Max = v[i];
        return Max;
    }

    static int MaxNumberInArray(const int arr[], int arrLength)
    {
        return MaxNumberInArray(_ToVector(arr, arrLength));
    }

    int MaxNumberInArray() const { return MaxNumberInArray(_Items); }

    static int MinNumberInArray(const vector<int>& v)
    {
        if (v.empty()) return 0;
        int Min = v[0];
        for (size_t i = 1; i < v.size(); i++)
            if (v[i] < Min) Min = v[i];
        return Min;
    }

    static int MinNumberInArray(const int arr[], int arrLength)
    {
        return MinNumberInArray(_ToVector(arr, arrLength));
    }

    int MinNumberInArray() const { return MinNumberInArray(_Items); }

    // =====================================================================
    //                        SumArray / ArrayAverage
    // =====================================================================
    static int SumArray(const vector<int>& v)
    {
        int Sum = 0;
        for (size_t i = 0; i < v.size(); i++)
            Sum += v[i];
        return Sum;
    }

    static int SumArray(const int arr[], int arrLength)
    {
        return SumArray(_ToVector(arr, arrLength));
    }

    int SumArray() const { return SumArray(_Items); }

    static float ArrayAverage(const vector<int>& v)
    {
        if (v.empty()) return 0;   // تجنب القسمة على صفر
        return (float)SumArray(v) / v.size();
    }

    static float ArrayAverage(const int arr[], int arrLength)
    {
        return ArrayAverage(_ToVector(arr, arrLength));
    }

    float ArrayAverage() const { return ArrayAverage(_Items); }

    // =====================================================================
    //                             CopyArray
    // =====================================================================
    static void CopyArray(const vector<int>& Source, vector<int>& Destination)
    {
        Destination = Source;
    }

    static void CopyArray(const int Source[], int Destination[], int arrLength)
    {
        for (int i = 0; i < arrLength; i++)
            Destination[i] = Source[i];
    }

    // ينسخ الـ object ويرجع نسخة جديدة
    clsArray CopyArray() const { return clsArray(_Items); }

    // =====================================================================
    //                CopyPrimeNumbers / CopyOnlyPrimaryNumbers
    //   CopyPrimeNumbers: يضيف إلى نهاية الوجهة
    //   CopyOnlyPrimaryNumbers: يفرغ الوجهة أولًا (كما في الأصل)
    // =====================================================================
    static void CopyPrimeNumbers(const vector<int>& Source, vector<int>& Destination)
    {
        for (size_t i = 0; i < Source.size(); i++)
            if (clsMath::IsPrime(Source[i]))
                Destination.push_back(Source[i]);
    }

    static void CopyPrimeNumbers(const int Source[], int Destination[], int arrLength, int& DestinationLength)
    {
        for (int i = 0; i < arrLength; i++)
            if (clsMath::IsPrime(Source[i]))
                Destination[DestinationLength++] = Source[i];
    }

    clsArray CopyPrimeNumbers() const
    {
        clsArray Result;
        CopyPrimeNumbers(_Items, Result._Items);
        return Result;
    }

    static void CopyOnlyPrimaryNumbers(const vector<int>& Source, vector<int>& Destination)
    {
        Destination.clear();
        CopyPrimeNumbers(Source, Destination);
    }

    static void CopyOnlyPrimaryNumbers(const int Source[], int Destination[], int arrLength, int& DestinationLength)
    {
        DestinationLength = 0;
        CopyPrimeNumbers(Source, Destination, arrLength, DestinationLength);
    }

    clsArray CopyOnlyPrimaryNumbers() const { return CopyPrimeNumbers(); }

    // =====================================================================
    //                             SumOf2Arrays
    // =====================================================================
    static vector<int> SumOf2Arrays(const vector<int>& v1, const vector<int>& v2)
    {
        size_t n = v1.size() < v2.size() ? v1.size() : v2.size();
        vector<int> Sum(n);
        for (size_t i = 0; i < n; i++)
            Sum[i] = v1[i] + v2[i];
        return Sum;
    }

    static void SumOf2Arrays(const int arr1[], const int arr2[], int arrSum[], int arrLength)
    {
        for (int i = 0; i < arrLength; i++)
            arrSum[i] = arr1[i] + arr2[i];
    }

    clsArray SumOf2Arrays(const clsArray& Other) const
    {
        return clsArray(SumOf2Arrays(_Items, Other._Items));
    }

    // =====================================================================
    //                           FillArrayWith1toN
    // =====================================================================
    static void FillArrayWith1toN(vector<int>& v, int Length = -1)
    {
        _SetLength(v, Length);
        for (size_t i = 0; i < v.size(); i++)
            v[i] = (int)i + 1;
    }

    static void FillArrayWith1toN(int arr[], int arrLength)
    {
        for (int i = 0; i < arrLength; i++)
            arr[i] = i + 1;
    }

    void FillArrayWith1toN(int Length = -1) { FillArrayWith1toN(_Items, Length); }

    // =====================================================================
    //                             ShuffleArray
    // =====================================================================
    static void ShuffleArray(vector<int>& v)
    {
        if (v.size() < 2) return;
        _InitRandom();
        int Last = (int)v.size() - 1;
        for (size_t i = 0; i < v.size(); i++)
        {
            int index1 = clsRandom::RandomIntNumber(0, Last);
            int index2 = clsRandom::RandomIntNumber(0, Last);
            swap(v[index1], v[index2]);
        }
    }

    static void ShuffleArray(int arr[], int arrLength)
    {
        vector<int> v = _ToVector(arr, arrLength);
        ShuffleArray(v);
        int Dummy;
        _ToArray(v, arr, Dummy);
    }

    void ShuffleArray() { ShuffleArray(_Items); }

    // =====================================================================
    //                        CopyArrayInReverseOrder
    // =====================================================================
    static void CopyArrayInReverseOrder(const vector<int>& Source, vector<int>& Destination)
    {
        Destination.assign(Source.rbegin(), Source.rend());
    }

    static void CopyArrayInReverseOrder(const int Source[], int Destination[], int arrLength)
    {
        for (int i = 0; i < arrLength; i++)
            Destination[i] = Source[arrLength - 1 - i];
    }

    clsArray CopyArrayInReverseOrder() const
    {
        clsArray Result;
        CopyArrayInReverseOrder(_Items, Result._Items);
        return Result;
    }

    // =====================================================================
    //          PrintStringArray / FillArrayWithKeys  (مصفوفات نصية)
    //   static فقط لأن الـ object يحمل أرقامًا
    // =====================================================================
    static void PrintStringArray(const vector<string>& v)
    {
        cout << "\nArray elements:\n\n";
        for (size_t i = 0; i < v.size(); i++)
        {
            cout << "Array[" << i << "] : ";
            cout << v[i] << "\n";
        }
        cout << "\n";
    }

    static void PrintStringArray(const string arr[], int arrLength)
    {
        PrintStringArray(vector<string>(arr, arr + (arrLength > 0 ? arrLength : 0)));
    }

    static void FillArrayWithKeys(vector<string>& v, int Length = -1)
    {
        if (Length >= 0) v.resize(Length);
        for (size_t i = 0; i < v.size(); i++)
            v[i] = clsRandom::GenerateKey();
    }

    static void FillArrayWithKeys(string arr[], int arrLength)
    {
        for (int i = 0; i < arrLength; i++)
            arr[i] = clsRandom::GenerateKey();
    }

    // =====================================================================
    //              FindNumberPositionInArray / IsNumberInArray
    // =====================================================================
    static short FindNumberPositionInArray(int Number, const vector<int>& v)
    {
        for (size_t i = 0; i < v.size(); i++)
            if (v[i] == Number)
                return (short)i;
        return -1;
    }

    static short FindNumberPositionInArray(int Number, const int arr[], int arrLength)
    {
        return FindNumberPositionInArray(Number, _ToVector(arr, arrLength));
    }

    short FindNumberPositionInArray(int Number) const
    {
        return FindNumberPositionInArray(Number, _Items);
    }

    static bool IsNumberInArray(int Number, const vector<int>& v)
    {
        return FindNumberPositionInArray(Number, v) != -1;
    }

    static bool IsNumberInArray(int Number, const int arr[], int arrLength)
    {
        return FindNumberPositionInArray(Number, arr, arrLength) != -1;
    }

    bool IsNumberInArray(int Number) const
    {
        return IsNumberInArray(Number, _Items);
    }

    // =====================================================================
    //                           AddArrayElement
    // =====================================================================
    static void AddArrayElement(int Number, vector<int>& v)
    {
        v.push_back(Number);
    }

    static void AddArrayElement(int Number, int arr[], int& arrLength)
    {
        arr[arrLength++] = Number;
    }

    void AddArrayElement(int Number) { _Items.push_back(Number); }

    // =====================================================================
    //                       InputUserNumbersInArray
    //   (أُضيفت رسالة سؤال، كان الأصل ينتظر إدخالًا بدون أي توضيح)
    // =====================================================================
    static void InputUserNumbersInArray(vector<int>& v)
    {
        bool AddMore = true;
        do
        {
            AddArrayElement(clsInputOutput::ReadNumber(), v);

            cout << "\nDo you want to add more numbers? [0]:No, [1]:Yes : ";
            cin >> AddMore;

        } while (AddMore);
    }

    static void InputUserNumbersInArray(int arr[], int& arrLength)
    {
        vector<int> v = _ToVector(arr, arrLength);
        InputUserNumbersInArray(v);
        _ToArray(v, arr, arrLength);
    }

    void InputUserNumbersInArray() { InputUserNumbersInArray(_Items); }

    // =====================================================================
    //                            CopyOddNumbers
    // =====================================================================
    static void CopyOddNumbers(const vector<int>& Source, vector<int>& Destination)
    {
        for (size_t i = 0; i < Source.size(); i++)
            if (Source[i] % 2 != 0)
                Destination.push_back(Source[i]);
    }

    static void CopyOddNumbers(const int Source[], int Destination[], int arrLength, int& DestinationLength)
    {
        for (int i = 0; i < arrLength; i++)
            if (Source[i] % 2 != 0)
                AddArrayElement(Source[i], Destination, DestinationLength);
    }

    clsArray CopyOddNumbers() const
    {
        clsArray Result;
        CopyOddNumbers(_Items, Result._Items);
        return Result;
    }

    // =====================================================================
    //                       CopyDistinctNumbersToArray
    // =====================================================================
    static void CopyDistinctNumbersToArray(const vector<int>& Source, vector<int>& Destination)
    {
        for (size_t i = 0; i < Source.size(); i++)
            if (!IsNumberInArray(Source[i], Destination))
                Destination.push_back(Source[i]);
    }

    static void CopyDistinctNumbersToArray(const int Source[], int Destination[], int SourceLength, int& DestinationLength)
    {
        for (int i = 0; i < SourceLength; i++)
            if (!IsNumberInArray(Source[i], Destination, DestinationLength))
                AddArrayElement(Source[i], Destination, DestinationLength);
    }

    clsArray CopyDistinctNumbersToArray() const
    {
        clsArray Result;
        CopyDistinctNumbersToArray(_Items, Result._Items);
        return Result;
    }

    // =====================================================================
    //                          IsPalindromeArray
    // =====================================================================
    static bool IsPalindromeArray(const vector<int>& v)
    {
        size_t n = v.size();
        for (size_t i = 0; i < n / 2; i++)
            if (v[i] != v[n - i - 1])
                return false;
        return true;
    }

    static bool IsPalindromeArray(const int arr[], int arrLength)
    {
        return IsPalindromeArray(_ToVector(arr, arrLength));
    }

    bool IsPalindromeArray() const { return IsPalindromeArray(_Items); }

    // =====================================================================
    //          OddCount / EvenCount / PositiveCount / NegativeCount
    //   (أُصلح: PositiveCount كان يعد الصفر كرقم موجب)
    // =====================================================================
    static int OddCount(const vector<int>& v)
    {
        int Counter = 0;
        for (size_t i = 0; i < v.size(); i++)
            if (v[i] % 2 != 0) Counter++;
        return Counter;
    }
    static int OddCount(const int arr[], int arrLength) { return OddCount(_ToVector(arr, arrLength)); }
    int OddCount() const { return OddCount(_Items); }

    static int EvenCount(const vector<int>& v)
    {
        int Counter = 0;
        for (size_t i = 0; i < v.size(); i++)
            if (v[i] % 2 == 0) Counter++;
        return Counter;
    }
    static int EvenCount(const int arr[], int arrLength) { return EvenCount(_ToVector(arr, arrLength)); }
    int EvenCount() const { return EvenCount(_Items); }

    static int PositiveCount(const vector<int>& v)
    {
        int Counter = 0;
        for (size_t i = 0; i < v.size(); i++)
            if (v[i] > 0) Counter++;
        return Counter;
    }
    static int PositiveCount(const int arr[], int arrLength) { return PositiveCount(_ToVector(arr, arrLength)); }
    int PositiveCount() const { return PositiveCount(_Items); }

    static int NegativeCount(const vector<int>& v)
    {
        int Counter = 0;
        for (size_t i = 0; i < v.size(); i++)
            if (v[i] < 0) Counter++;
        return Counter;
    }
    static int NegativeCount(const int arr[], int arrLength) { return NegativeCount(_ToVector(arr, arrLength)); }
    int NegativeCount() const { return NegativeCount(_Items); }
};