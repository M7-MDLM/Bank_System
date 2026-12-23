#pragma once
#include <cmath>
#include <string>
#include <limits>
#include <algorithm>
#include <stdexcept>
#include <type_traits>

///////////////////////////////////////////////////////////////////////////
///////////////////////////// clsMath ////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
/*
  طرق الاستخدام:

  1) بدون object (دوال static) وبأي نوع رقمي (int, long long, short, float, double ...):
        clsMath::IsPrime(17);
        clsMath::Factorial(5);
        clsMath::MyRound(2.5);
        clsMath::Swap(a, b);                  // أي نوع

  2) مع object، وبدون قيمة في البداية (القيمة 0):
        clsMath M;
        M.SetValue(17);
        M.IsPrime();

  3) مع object، وبقيمة في البداية (أي نوع رقمي):
        clsMath M(17);          // int
        clsMath D(3.7);         // double
        D.MyFloor();            // 3
        M.IsDivisible(5);       // false

  الدوال الصحيحة (IsPrime, Factorial, ...) على object يحمل قيمة عشرية
  غير صحيحة (مثل 3.7) ترمي std::invalid_argument.

  Exceptions:
    std::invalid_argument : قيمة لا تناسب الدالة
    std::overflow_error   : النتيجة أكبر من long long (Factorial, ReverseNumber)
*/

class clsMath
{
private:
    long long _Int = 0;
    double _Dbl = 0;
    bool _IsInt = true; // هل القيمة عدد صحيح؟

    template <typename T>
    static constexpr void _RequireInteger() { static_assert(std::is_integral_v<T>, "Integer type required"); }

    long long _AsInteger() const
    {
        if (!_IsInt)
            throw std::invalid_argument("This function needs a whole number, but the value is " + std::to_string(_Dbl));
        return _Int;
    }

    // magnitude بدون overflow حتى مع LLONG_MIN
    static unsigned long long _Abs(long long N)
    {
        return N < 0 ? 0ULL - static_cast<unsigned long long>(N) : static_cast<unsigned long long>(N);
    }

    // ---------------- التنفيذ الفعلي (long long) ----------------
    static bool _IsPrime(long long N)
    {
        if (N <= 1)
            return false;
        if (N <= 3)
            return true;
        if (N % 2 == 0 || N % 3 == 0)
            return false;
        for (long long i = 5; i <= N / i; i += 6)
            if (N % i == 0 || N % (i + 2) == 0)
                return false;
        return true;
    }

    static long long _Factorial(long long N)
    {
        if (N < 0)
            return -1; // كما في الأصل
        if (N > 20)
            throw std::overflow_error("Factorial result does not fit in long long (max n = 20).");
        long long Result = 1;
        for (long long i = 2; i <= N; i++)
            Result *= i;
        return Result;
    }

    static bool _IsPerfect(long long N)
    {
        if (N <= 1)
            return false;
        long long Sum = 1;
        for (long long i = 2; i <= N / i; i++)
        {
            if (N % i == 0)
            {
                Sum += i;
                if (i != N / i)
                    Sum += N / i;
            }
        }
        return Sum == N;
    }

    static long long _ReverseNumber(long long N)
    {
        const bool Negative = N < 0;
        unsigned long long Rest = _Abs(N);
        unsigned long long Reversed = 0;
        constexpr unsigned long long Limit = static_cast<unsigned long long>(std::numeric_limits<long long>::max());

        while (Rest != 0)
        {
            unsigned long long Digit = Rest % 10;
            if (Reversed > (Limit - Digit) / 10)
                throw std::overflow_error("Reversed number does not fit in long long.");
            Reversed = Reversed * 10 + Digit;
            Rest /= 10;
        }
        return Negative ? -static_cast<long long>(Reversed) : static_cast<long long>(Reversed);
    }

    // مجموع الأرقام (القيمة المطلقة، فـ -123 تعطي 6)
    static long long _SumDigits(long long N)
    {
        unsigned long long Rest = _Abs(N);
        long long Sum = 0;
        while (Rest != 0)
        {
            Sum += static_cast<long long>(Rest % 10);
            Rest /= 10;
        }
        return Sum;
    }

    static bool _IsPalindrome(long long N)
    {
        std::string S = std::to_string(_Abs(N));
        std::string R(S.rbegin(), S.rend());
        return S == R;
    }

    static bool _IsDivisible(long long N, long long Divisor)
    {
        if (Divisor == 0)
            return false;
        if (Divisor == -1)
            return true; // يتجنب overflow مع LLONG_MIN
        return N % Divisor == 0;
    }

public:
    // =====================================================================
    //                           Constructors
    //   كلها اختيارية: بدون قيمة، أو أي نوع رقمي
    // =====================================================================
    clsMath() {}

    template <typename T, typename = std::enable_if_t<std::is_arithmetic_v<T>>>
    clsMath(T Value)
    {
        SetValue(Value);
    }

    // =====================================================================
    //                              Properties
    // =====================================================================
    template <typename T, typename = std::enable_if_t<std::is_arithmetic_v<T>>>
    void SetValue(T Value)
    {
        if constexpr (std::is_integral_v<T>)
        {
            if constexpr (std::is_unsigned_v<T>)
            {
                if (static_cast<unsigned long long>(Value) > static_cast<unsigned long long>(std::numeric_limits<long long>::max()))
                    throw std::out_of_range("Value is larger than long long.");
            }
            _Int = static_cast<long long>(Value);
            _Dbl = static_cast<double>(Value);
            _IsInt = true;
        }
        else
        {
            _Dbl = static_cast<double>(Value);
            _IsInt = std::isfinite(_Dbl) && _Dbl == std::trunc(_Dbl) &&
                     std::fabs(_Dbl) < 9.2e18;
            _Int = _IsInt ? static_cast<long long>(_Dbl) : 0;
        }
    }

    double GetValue() const { return _Dbl; }

#if defined(_MSC_VER) && !defined(__clang__)
    __declspec(property(get = GetValue)) double Value;
#endif

    // =====================================================================
    //                    IsEven / IsOdd / IsPrime / IsPerfect
    //   (IsPrime و IsPerfect أصبحتا أسرع: حتى الجذر التربيعي بدل N/2)
    // =====================================================================
    template <typename T>
    static bool IsEven(T Number)
    {
        _RequireInteger<T>();
        return Number % 2 == 0;
    }
    bool IsEven() const { return IsEven(_AsInteger()); }

    template <typename T>
    static bool IsOdd(T Number)
    {
        _RequireInteger<T>();
        return Number % 2 != 0;
    }
    bool IsOdd() const { return IsOdd(_AsInteger()); }

    template <typename T>
    static bool IsPrime(T Number)
    {
        _RequireInteger<T>();
        return _IsPrime(static_cast<long long>(Number));
    }
    bool IsPrime() const { return IsPrime(_AsInteger()); }

    template <typename T>
    static bool IsPerfect(T Number)
    {
        _RequireInteger<T>();
        return _IsPerfect(static_cast<long long>(Number));
    }
    bool IsPerfect() const { return IsPerfect(_AsInteger()); }

    // =====================================================================
    //                              Factorial
    //   يرجع -1 للرقم السالب (كما في الأصل)، ويرمي overflow_error إذا N > 20
    //   (الأصل كان يرجع قيمة خاطئة بصمت من N = 13)
    // =====================================================================
    template <typename T>
    static long long Factorial(T Number)
    {
        _RequireInteger<T>();
        return _Factorial(static_cast<long long>(Number));
    }
    long long Factorial() const { return Factorial(_AsInteger()); }

    // =====================================================================
    //                  ReverseNumber / SumDigits / IsPalindrome
    //   SumDigits: أُصلح للأرقام السالبة (كانت ترجع مجموعًا سالبًا)
    //   IsPalindrome: تقارن الأرقام نفسها فلا يحدث overflow مع الأرقام الكبيرة
    // =====================================================================
    template <typename T>
    static long long ReverseNumber(T Number)
    {
        _RequireInteger<T>();
        return _ReverseNumber(static_cast<long long>(Number));
    }
    long long ReverseNumber() const { return ReverseNumber(_AsInteger()); }

    template <typename T>
    static long long SumDigits(T Number)
    {
        _RequireInteger<T>();
        return _SumDigits(static_cast<long long>(Number));
    }
    long long SumDigits() const { return SumDigits(_AsInteger()); }

    template <typename T>
    static bool IsPalindrome(T Number)
    {
        _RequireInteger<T>();
        return _IsPalindrome(static_cast<long long>(Number));
    }
    bool IsPalindrome() const { return IsPalindrome(_AsInteger()); }

    // =====================================================================
    //                              IsDivisible
    // =====================================================================
    template <typename T, typename U>
    static bool IsDivisible(T Number, U Divisor)
    {
        _RequireInteger<T>();
        _RequireInteger<U>();
        return _IsDivisible(static_cast<long long>(Number), static_cast<long long>(Divisor));
    }
    template <typename U>
    bool IsDivisible(U Divisor) const { return IsDivisible(_AsInteger(), Divisor); }

    // =====================================================================
    //                                Swap
    //   تعمل مع أي نوع (int, double, string, ...)
    // =====================================================================
    template <typename T>
    static void Swap(T &A, T &B)
    {
        T Temp = std::move(A);
        A = std::move(B);
        B = std::move(Temp);
    }

    // =====================================================================
    //          MyABS / GetFractionPart / MyRound / MyFloor / MyCeil / MySqrt
    //   تقبل أي نوع رقمي (تُحوَّل إلى double)
    //   (أُصلح: MyFloor كانت تعطي نتيجة خاطئة للصفر وللأعداد السالبة الصحيحة
    //    مثل -3 كانت ترجع -4)
    // =====================================================================
    static double MyABS(double Number) { return Number < 0 ? -Number : Number; }
    double MyABS() const { return MyABS(_Dbl); }

    static double GetFractionPart(double Number) { return Number - std::trunc(Number); }
    double GetFractionPart() const { return GetFractionPart(_Dbl); }

    // تقريب: .5 فما فوق يبتعد عن الصفر (2.5 -> 3 , -2.5 -> -3)
    static long long MyRound(double Number) { return static_cast<long long>(std::round(Number)); }
    long long MyRound() const { return MyRound(_Dbl); }

    static long long MyFloor(double Number) { return static_cast<long long>(std::floor(Number)); }
    long long MyFloor() const { return MyFloor(_Dbl); }

    static long long MyCeil(double Number) { return static_cast<long long>(std::ceil(Number)); }
    long long MyCeil() const { return MyCeil(_Dbl); }

    // الرقم السالب يرجع NaN (مثل std::sqrt)
    static double MySqrt(double Number) { return std::sqrt(Number); }
    double MySqrt() const { return MySqrt(_Dbl); }

    // =====================================================================
    //                    BitWiseAnd / BitWiseOR
    // =====================================================================
    template <typename T, typename U>
    static auto BitWiseAndOperator(T Number1, U Number2)
    {
        _RequireInteger<T>();
        _RequireInteger<U>();
        return Number1 & Number2;
    }
    template <typename U>
    auto BitWiseAndOperator(U Number2) const { return BitWiseAndOperator(_AsInteger(), Number2); }

    template <typename T, typename U>
    static auto BitWiseOROperator(T Number1, U Number2)
    {
        _RequireInteger<T>();
        _RequireInteger<U>();
        return Number1 | Number2;
    }
    template <typename U>
    auto BitWiseOROperator(U Number2) const { return BitWiseOROperator(_AsInteger(), Number2); }
};