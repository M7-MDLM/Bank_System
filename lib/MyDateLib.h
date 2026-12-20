#pragma once

// ============================================================================
//  clsDate.h  -  Safe date class  (converted from MyDateLib.h)
//
//  Requires C++20  (g++/clang: -std=c++20   MSVC: /std:c++20)
//
//  طرق الاستخدام:
//
//  1) بدون object (دوال static) وبأي صيغة إدخال:
//        clsDate::IsLeapYear(2024);
//        clsDate::DayOfWeekOrder(25, 12, 2024);          // يوم، شهر، سنة
//        clsDate::AddDays("25/12/2024", 10);             // نص
//        clsDate::GetDifferenceInDays(d1, d2);           // objects
//        clsDate::IncreaseDateByOneDay(stDate{2024,12,25}); // struct
//        clsDate::DateToString(d1);                       // ساكنة: مرّر التاريخ
//        d1.DateToString();                               // كائن: يستخدم هذا التاريخ
//
//  2) مع object، وبدون قيم في البداية (= تاريخ اليوم):
//        clsDate D;
//
//  3) مع object، وبقيم في البداية، بأي صيغة:
//        clsDate D1("25/12/2024");           // نص
//        clsDate D2(25, 12, 2024);           // يوم، شهر، سنة
//        clsDate D3(360, 2024);              // ترتيب اليوم في السنة، السنة
//        clsDate D4(stDate{2024, 12, 25});   // struct (Year, Month, Day)
//        clsDate D5(std::chrono::sys_days{...});
//        clsDate D6(tmStruct);
//
//  Error handling (كل الدوال ترمي exception ولا ترجع قيمًا خاطئة بصمت):
//    std::invalid_argument : القيمة نفسها خاطئة (مثل 31/2/2024)
//    std::out_of_range     : القيمة أو النتيجة خارج المدى (السنوات 1..32767)
//    std::runtime_error    : فشل النظام (إدخال الكونسول، الساعة)
//
//  بدائل بدون exceptions: TryMakeDate() و TryStringToDate().
//  المقارنة طبيعية:  d1 < d2 ,  d1 == d2 ,  std::cout << d1
//
//  ملاحظة: الـ setters (SetDay/SetMonth/SetYear) لا تتحقق فورًا حتى تستطيع
//  تغيير القيم واحدة تلو الأخرى؛ أي دالة تستخدم التاريخ بعد ذلك تتحقق منه
//  وترمي exception إذا كان غير صالح. استخدم Set(d, m, y) للتغيير الآمن دفعة واحدة.
// ============================================================================

#include <algorithm>
#include <cctype>
#include <chrono>
#include <compare>
#include <cstdio>
#include <ctime>
#include <iostream>
#include <limits>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// ------------------------------------------------------------------
//  Types
// ------------------------------------------------------------------
struct stDate
{
    short Year{1};
    short Month{1};
    short Day{1};

    // Compares Year, then Month, then Day (declaration order).
    friend constexpr bool operator==(const stDate &, const stDate &) = default;
    friend constexpr auto operator<=>(const stDate &, const stDate &) = default;
};

inline std::ostream &operator<<(std::ostream &os, const stDate &d)
{
    return os << d.Day << '/' << d.Month << '/' << d.Year;
}

struct stPeriod
{
    stDate StartDate;
    stDate EndDate;
};

struct stAge
{
    int Years{0};
    int Months{0};
    int Days{0};
};

enum class eDateCompare
{
    Before = -1,
    Equal = 0,
    After = 1
};

// Which two days are the weekend. Default everywhere = Friday/Saturday.
enum class eWeekend
{
    FridaySaturday,
    SaturdaySunday
};

class clsDate
{
public:
    static constexpr short kMinYear = 1;
    static constexpr short kMaxYear = std::numeric_limits<short>::max(); // 32767

private:
    stDate _Date;

    // ==================================================================
    //  Internal helpers on raw stDate (not part of the public API)
    // ==================================================================
    static constexpr long long _kMaxSpanDays = 12'000'000;

    [[nodiscard]] static constexpr short _DaysInMonthUnchecked(short month, short year) noexcept
    {
        constexpr short days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        return (month == 2 && IsLeapYear(year)) ? short{29} : days[month - 1];
    }

    [[nodiscard]] static bool _IsValid(const stDate &d) noexcept
    {
        if (d.Year < kMinYear || d.Month < 1 || d.Month > 12 || d.Day < 1)
            return false;
        return d.Day <= _DaysInMonthUnchecked(d.Month, d.Year);
    }

    [[nodiscard]] static std::string _ToText(const stDate &d)
    {
        return std::to_string(d.Day) + "/" + std::to_string(d.Month) + "/" + std::to_string(d.Year);
    }

    static void _Validate(const stDate &d)
    {
        if (!_IsValid(d))
            throw std::invalid_argument("Invalid date: " + _ToText(d));
    }

    // Returns the date after checking it (setters may have left it invalid).
    [[nodiscard]] const stDate &_V() const
    {
        _Validate(_Date);
        return _Date;
    }

    [[nodiscard]] static stDate _Make(int day, int month, int year)
    {
        constexpr int limit = std::numeric_limits<short>::max();
        if (day < 1 || day > limit || month < 1 || month > limit || year < 1 || year > limit)
            throw std::out_of_range("Date parts must be between 1 and 32767.");

        const stDate date{static_cast<short>(year), static_cast<short>(month),
                          static_cast<short>(day)};
        _Validate(date);
        return date;
    }

    [[nodiscard]] static std::chrono::sys_days _ToSysDays(const stDate &d)
    {
        return std::chrono::sys_days{
            std::chrono::year{d.Year} /
            std::chrono::month{static_cast<unsigned>(d.Month)} /
            std::chrono::day{static_cast<unsigned>(d.Day)}};
    }

    [[nodiscard]] static long long _MinDayCount()
    {
        return std::chrono::sys_days{std::chrono::year{kMinYear} / std::chrono::January / 1}
            .time_since_epoch().count();
    }

    [[nodiscard]] static long long _MaxDayCount()
    {
        return std::chrono::sys_days{std::chrono::year{kMaxYear} / std::chrono::December / 31}
            .time_since_epoch().count();
    }

    [[nodiscard]] static stDate _FromDayCount(long long count)
    {
        if (count < _MinDayCount() || count > _MaxDayCount())
            throw std::out_of_range("Resulting date is outside the supported range (years 1-32767).");

        const std::chrono::year_month_day ymd{
            std::chrono::sys_days{std::chrono::days{static_cast<int>(count)}}};
        return stDate{static_cast<short>(static_cast<int>(ymd.year())),
                      static_cast<short>(static_cast<unsigned>(ymd.month())),
                      static_cast<short>(static_cast<unsigned>(ymd.day()))};
    }

    static void _RequireNonNegative(long long value, const char *unit)
    {
        if (value < 0)
            throw std::invalid_argument(std::string("Number of ") + unit + " cannot be negative.");
    }

    [[nodiscard]] static std::string _Trim(const std::string &text)
    {
        size_t first = 0;
        size_t last = text.size();
        while (first < last && std::isspace(static_cast<unsigned char>(text[first])))
            ++first;
        while (last > first && std::isspace(static_cast<unsigned char>(text[last - 1])))
            --last;
        return text.substr(first, last - first);
    }

    [[nodiscard]] static constexpr bool _IsWeekendIndex(short dayIndex, eWeekend weekend) noexcept
    {
        return weekend == eWeekend::FridaySaturday
                   ? (dayIndex == 5 || dayIndex == 6)
                   : (dayIndex == 6 || dayIndex == 0);
    }

    [[nodiscard]] static short _DayOfWeek(const stDate &d)
    {
        _Validate(d);
        return static_cast<short>(std::chrono::weekday{_ToSysDays(d)}.c_encoding());
    }

    [[nodiscard]] static stDate _AddDays(const stDate &date, long long days)
    {
        _Validate(date);
        if (days < -_kMaxSpanDays || days > _kMaxSpanDays)
            throw std::out_of_range("Resulting date is outside the supported range (years 1-32767).");
        return _FromDayCount(_ToSysDays(date).time_since_epoch().count() + days);
    }

    [[nodiscard]] static stDate _AddMonths(const stDate &date, long long months)
    {
        _Validate(date);
        constexpr long long maxMonths = 12LL * kMaxYear;
        if (months < -maxMonths || months > maxMonths)
            throw std::out_of_range("Resulting year is outside the supported range (1-32767).");

        const long long total = static_cast<long long>(date.Year) * 12 + (date.Month - 1) + months;
        long long year = total / 12;
        long long month = total % 12;
        if (month < 0) // floor division for negative totals
        {
            month += 12;
            --year;
        }
        if (year < kMinYear || year > kMaxYear)
            throw std::out_of_range("Resulting year is outside the supported range (1-32767).");

        const short y = static_cast<short>(year);
        const short m = static_cast<short>(month + 1);
        const short d = std::min(date.Day, _DaysInMonthUnchecked(m, y));
        return stDate{y, m, d};
    }

    [[nodiscard]] static stDate _Parse(const std::string &StringDate, char Separator)
    {
        const std::string text = _Trim(StringDate);
        const std::string expected = std::string("day") + Separator + "month" + Separator + "year";
        if (text.empty())
            throw std::invalid_argument("Date text is empty. Expected format: " + expected);

        std::vector<std::string> parts;
        size_t start = 0;
        while (true)
        {
            const size_t pos = text.find(Separator, start);
            if (pos == std::string::npos)
            {
                parts.push_back(text.substr(start));
                break;
            }
            parts.push_back(text.substr(start, pos - start));
            start = pos + 1;
        }
        if (parts.size() != 3)
            throw std::invalid_argument("Date must use the format " + expected);

        int values[3] = {0, 0, 0};
        for (size_t i = 0; i < 3; ++i)
        {
            const std::string part = _Trim(parts[i]);
            if (part.empty())
                throw std::invalid_argument("Date parts cannot be empty.");
            for (unsigned char ch : part)
            {
                if (!std::isdigit(ch))
                    throw std::invalid_argument("Date parts must contain only digits.");
            }
            if (part.size() > 5) // max 5 digits keeps the value inside int
                throw std::out_of_range("Date part is outside the supported range.");
            values[i] = std::stoi(part);
        }
        return _Make(values[0], values[1], values[2]);
    }

    [[nodiscard]] static stDate _FromDayOrder(int DayOrderInYear, int Year)
    {
        ValidateYear(Year);
        if (DayOrderInYear < 1 || DayOrderInYear > NumberOfDaysInYear(static_cast<short>(Year)))
            throw std::out_of_range("Day order is outside the selected year.");
        return _AddDays(stDate{static_cast<short>(Year), 1, 1}, DayOrderInYear - 1);
    }

public:
    // ==================================================================
    //  Constructors  -  كلها اختيارية
    // ==================================================================

    // بدون قيم: تاريخ اليوم
    clsDate() : _Date(GetSystemDate()._Date) {}

    // من نص: "25/12/2024"
    clsDate(const std::string &sDate, char Separator = '/') : _Date(_Parse(sDate, Separator)) {}
    clsDate(const char *sDate) : _Date(_Parse(sDate ? sDate : "", '/')) {}

    // يوم، شهر، سنة
    clsDate(int Day, int Month, int Year) : _Date(_Make(Day, Month, Year)) {}

    // ترتيب اليوم في السنة، السنة
    clsDate(int DayOrderInYear, int Year) : _Date(_FromDayOrder(DayOrderInYear, Year)) {}

    // من struct
    clsDate(const stDate &Date) : _Date(Date) { _Validate(_Date); }

    // من chrono
    clsDate(std::chrono::sys_days Days) : _Date(_FromDayCount(Days.time_since_epoch().count())) {}

    // من tm
    clsDate(const std::tm &Time) : _Date(_Make(Time.tm_mday, Time.tm_mon + 1, Time.tm_year + 1900)) {}

    // ==================================================================
    //  Properties
    // ==================================================================
    void SetDay(short Day) { _Date.Day = Day; }
    [[nodiscard]] short GetDay() const { return _Date.Day; }

    void SetMonth(short Month) { _Date.Month = Month; }
    [[nodiscard]] short GetMonth() const { return _Date.Month; }

    void SetYear(short Year) { _Date.Year = Year; }
    [[nodiscard]] short GetYear() const { return _Date.Year; }

#if defined(_MSC_VER) && !defined(__clang__)
    __declspec(property(get = GetDay, put = SetDay)) short Day;
    __declspec(property(get = GetMonth, put = SetMonth)) short Month;
    __declspec(property(get = GetYear, put = SetYear)) short Year;
#endif

    // تغيير القيم الثلاث دفعة واحدة مع التحقق
    clsDate &Set(int Day, int Month, int Year)
    {
        _Date = _Make(Day, Month, Year);
        return *this;
    }

    [[nodiscard]] stDate GetStDate() const { return _V(); }

    // ==================================================================
    //  Validation & construction
    // ==================================================================
    static void ValidateYear(int year)
    {
        if (year < kMinYear || year > kMaxYear)
            throw std::out_of_range("Year must be between 1 and 32767.");
    }

    static void ValidateMonth(int month)
    {
        if (month < 1 || month > 12)
            throw std::out_of_range("Month must be between 1 and 12.");
    }

    [[nodiscard]] static bool IsValidDate(const stDate &Date) noexcept { return _IsValid(Date); }

    [[nodiscard]] static bool IsValidDate(int Day, int Month, int Year) noexcept
    {
        constexpr int limit = std::numeric_limits<short>::max();
        if (Day < 1 || Day > limit || Month < 1 || Month > limit || Year < 1 || Year > limit)
            return false;
        return _IsValid(stDate{static_cast<short>(Year), static_cast<short>(Month),
                               static_cast<short>(Day)});
    }

    [[nodiscard]] static bool IsValidDate(const std::string &Text, char Separator = '/') noexcept
    {
        try
        {
            (void)_Parse(Text, Separator);
            return true;
        }
        catch (...)
        {
            return false;
        }
    }

    [[nodiscard]] bool IsValid() const noexcept { return _IsValid(_Date); }

    static void ValidateDate(const stDate &Date) { _Validate(Date); }
    void ValidateDate() const { _Validate(_Date); }

    // Builds a validated date. Throws if the date does not exist.
    [[nodiscard]] static clsDate MakeDate(int Day, int Month, int Year) { return clsDate(Day, Month, Year); }

    // Same as MakeDate but returns std::nullopt instead of throwing.
    [[nodiscard]] static std::optional<clsDate> TryMakeDate(int Day, int Month, int Year) noexcept
    {
        try
        {
            return clsDate(Day, Month, Year);
        }
        catch (...)
        {
            return std::nullopt;
        }
    }

    // ==================================================================
    //  Year / month information
    // ==================================================================
    [[nodiscard]] static constexpr bool IsLeapYear(short Year) noexcept
    {
        return Year >= 1 && ((Year % 4 == 0 && Year % 100 != 0) || Year % 400 == 0);
    }
    [[nodiscard]] bool IsLeapYear() const { return IsLeapYear(_V().Year); }

    [[nodiscard]] static short NumberOfDaysInYear(short Year)
    {
        ValidateYear(Year);
        return IsLeapYear(Year) ? 366 : 365;
    }
    [[nodiscard]] short NumberOfDaysInYear() const { return NumberOfDaysInYear(_V().Year); }

    [[nodiscard]] static int NumberOfHoursInAYear(short Year) { return 24 * NumberOfDaysInYear(Year); }
    [[nodiscard]] int NumberOfHoursInAYear() const { return NumberOfHoursInAYear(_V().Year); }

    [[nodiscard]] static int NumberOfMinutesInAYear(short Year) { return 60 * NumberOfHoursInAYear(Year); }
    [[nodiscard]] int NumberOfMinutesInAYear() const { return NumberOfMinutesInAYear(_V().Year); }

    [[nodiscard]] static int NumberOfSecondsInAYear(short Year) { return 60 * NumberOfMinutesInAYear(Year); }
    [[nodiscard]] int NumberOfSecondsInAYear() const { return NumberOfSecondsInAYear(_V().Year); }

    [[nodiscard]] static short NumberOfDaysInMonth(short Month, short Year)
    {
        ValidateYear(Year);
        ValidateMonth(Month);
        return _DaysInMonthUnchecked(Month, Year);
    }
    [[nodiscard]] short NumberOfDaysInMonth() const { return NumberOfDaysInMonth(_V().Month, _Date.Year); }

    [[nodiscard]] static int NumberOfHoursInMonth(short Month, short Year) { return 24 * NumberOfDaysInMonth(Month, Year); }
    [[nodiscard]] int NumberOfHoursInMonth() const { return NumberOfHoursInMonth(_V().Month, _Date.Year); }

    [[nodiscard]] static int NumberOfMinutesInMonth(short Month, short Year) { return 60 * NumberOfHoursInMonth(Month, Year); }
    [[nodiscard]] int NumberOfMinutesInMonth() const { return NumberOfMinutesInMonth(_V().Month, _Date.Year); }

    [[nodiscard]] static int NumberOfSecondsInMonth(short Month, short Year) { return 60 * NumberOfMinutesInMonth(Month, Year); }
    [[nodiscard]] int NumberOfSecondsInMonth() const { return NumberOfSecondsInMonth(_V().Month, _Date.Year); }

    // ==================================================================
    //  Names & day of week   (0 = Sunday ... 6 = Saturday)
    // ==================================================================
    [[nodiscard]] static short DayOfWeekOrder(short Day, short Month, short Year)
    {
        return _DayOfWeek(stDate{Year, Month, Day});
    }
    [[nodiscard]] static short DayOfWeekOrder(const clsDate &Date) { return _DayOfWeek(Date._Date); }
    [[nodiscard]] short DayOfWeekOrder() const { return _DayOfWeek(_Date); }

    [[nodiscard]] static std::string DayShortName(short Order)
    {
        static constexpr const char *names[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
        if (Order < 0 || Order > 6)
            throw std::out_of_range("Day-of-week order must be between 0 and 6.");
        return names[Order];
    }
    [[nodiscard]] static std::string DayShortName(short Day, short Month, short Year)
    {
        return DayShortName(DayOfWeekOrder(Day, Month, Year));
    }
    [[nodiscard]] static std::string DayShortName(const clsDate &Date) { return DayShortName(DayOfWeekOrder(Date)); }
    [[nodiscard]] std::string DayShortName() const { return DayShortName(DayOfWeekOrder()); }

    [[nodiscard]] static std::string DayFullName(short Order)
    {
        static constexpr const char *names[] = {"Sunday", "Monday", "Tuesday", "Wednesday",
                                                "Thursday", "Friday", "Saturday"};
        if (Order < 0 || Order > 6)
            throw std::out_of_range("Day-of-week order must be between 0 and 6.");
        return names[Order];
    }
    [[nodiscard]] static std::string DayFullName(short Day, short Month, short Year)
    {
        return DayFullName(DayOfWeekOrder(Day, Month, Year));
    }
    [[nodiscard]] static std::string DayFullName(const clsDate &Date) { return DayFullName(DayOfWeekOrder(Date)); }
    [[nodiscard]] std::string DayFullName() const { return DayFullName(DayOfWeekOrder()); }

    [[nodiscard]] static std::string MonthShortName(short MonthNumber)
    {
        static constexpr const char *names[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                                  "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
        ValidateMonth(MonthNumber);
        return names[MonthNumber - 1];
    }
    [[nodiscard]] std::string MonthShortName() const { return MonthShortName(_V().Month); }

    [[nodiscard]] static std::string MonthFullName(short MonthNumber)
    {
        static constexpr const char *names[12] = {"January", "February", "March", "April",
                                                  "May", "June", "July", "August",
                                                  "September", "October", "November", "December"};
        ValidateMonth(MonthNumber);
        return names[MonthNumber - 1];
    }
    [[nodiscard]] std::string MonthFullName() const { return MonthFullName(_V().Month); }

    // ==================================================================
    //  Core date arithmetic (negative amounts go backwards)
    //  كل دوال Increase/Decrease أدناه مبنية على هذه الدوال (O(1))
    // ==================================================================
    [[nodiscard]] static clsDate AddDays(const clsDate &Date, long long Days)
    {
        return clsDate(_AddDays(Date._V(), Days));
    }
    clsDate &AddDays(long long Days) { return *this = AddDays(*this, Days); }

    [[nodiscard]] static clsDate AddWeeks(const clsDate &Date, long long Weeks)
    {
        if (Weeks < -2'000'000 || Weeks > 2'000'000)
            throw std::out_of_range("Resulting date is outside the supported range (years 1-32767).");
        return AddDays(Date, Weeks * 7);
    }
    clsDate &AddWeeks(long long Weeks) { return *this = AddWeeks(*this, Weeks); }

    // If the day does not exist in the target month it is clamped to the
    // last day (31 Jan + 1 month = 28/29 Feb).
    [[nodiscard]] static clsDate AddMonths(const clsDate &Date, long long Months)
    {
        return clsDate(_AddMonths(Date._V(), Months));
    }
    clsDate &AddMonths(long long Months) { return *this = AddMonths(*this, Months); }

    // 29 Feb + 1 year = 28 Feb (clamped).
    [[nodiscard]] static clsDate AddYears(const clsDate &Date, long long Years)
    {
        if (Years < -kMaxYear || Years > kMaxYear)
            throw std::out_of_range("Resulting year is outside the supported range (1-32767).");
        return AddMonths(Date, Years * 12);
    }
    clsDate &AddYears(long long Years) { return *this = AddYears(*this, Years); }

    // ==================================================================
    //  Comparison
    // ==================================================================
    friend bool operator==(const clsDate &A, const clsDate &B) { return A._V() == B._V(); }
    friend std::strong_ordering operator<=>(const clsDate &A, const clsDate &B) { return A._V() <=> B._V(); }

    [[nodiscard]] static bool IsDate1BeforeDate2(const clsDate &Date1, const clsDate &Date2) { return Date1 < Date2; }
    [[nodiscard]] static bool IsDate1EqualDate2(const clsDate &Date1, const clsDate &Date2) { return Date1 == Date2; }
    [[nodiscard]] static bool IsDate1AfterDate2(const clsDate &Date1, const clsDate &Date2) { return Date1 > Date2; }

    [[nodiscard]] bool IsDateBeforeDate2(const clsDate &Date2) const { return IsDate1BeforeDate2(*this, Date2); }
    [[nodiscard]] bool IsDateEqualDate2(const clsDate &Date2) const { return IsDate1EqualDate2(*this, Date2); }
    [[nodiscard]] bool IsDateAfterDate2(const clsDate &Date2) const { return IsDate1AfterDate2(*this, Date2); }

    [[nodiscard]] static eDateCompare CompareDates(const clsDate &Date1, const clsDate &Date2)
    {
        if (Date1 < Date2)
            return eDateCompare::Before;
        if (Date1 == Date2)
            return eDateCompare::Equal;
        return eDateCompare::After;
    }
    [[nodiscard]] eDateCompare CompareDates(const clsDate &Date2) const { return CompareDates(*this, Date2); }

    static void SwapDates(clsDate &Date1, clsDate &Date2)
    {
        (void)Date1._V();
        (void)Date2._V();
        std::swap(Date1._Date, Date2._Date);
    }

    // ==================================================================
    //  Differences, system date, day-of-year
    // ==================================================================
    // Date2 - Date1 (negative if Date2 is earlier).
    [[nodiscard]] static int GetDifferenceInDays(const clsDate &Date1, const clsDate &Date2, bool IncludeEndDay = false)
    {
        const int days = static_cast<int>((_ToSysDays(Date2._V()) - _ToSysDays(Date1._V())).count());
        return days + (IncludeEndDay ? 1 : 0);
    }
    [[nodiscard]] int GetDifferenceInDays(const clsDate &Date2, bool IncludeEndDay) const
    {
        return GetDifferenceInDays(*this, Date2, IncludeEndDay);
    }

    // Today's local date.
    [[nodiscard]] static clsDate GetSystemDate()
    {
        const std::time_t currentTime = std::time(nullptr);
        std::tm localTime{};
#ifdef _WIN32
        if (localtime_s(&localTime, &currentTime) != 0)
            throw std::runtime_error("Unable to read the local system time.");
#else
        if (localtime_r(&currentTime, &localTime) == nullptr)
            throw std::runtime_error("Unable to read the local system time.");
#endif
        return clsDate(localTime);
    }

    // 1 for 1 January ... 365/366 for 31 December.
    [[nodiscard]] static short NumberOfDaysFromTheBeginningOfTheYear(short Day, short Month, short Year)
    {
        const stDate date{Year, Month, Day};
        _Validate(date);
        const auto jan1 = _ToSysDays(stDate{Year, 1, 1});
        return static_cast<short>((_ToSysDays(date) - jan1).count() + 1);
    }
    [[nodiscard]] static short NumberOfDaysFromTheBeginningOfTheYear(const clsDate &Date)
    {
        return NumberOfDaysFromTheBeginningOfTheYear(Date._Date.Day, Date._Date.Month, Date._Date.Year);
    }
    [[nodiscard]] short NumberOfDaysFromTheBeginningOfTheYear() const
    {
        return NumberOfDaysFromTheBeginningOfTheYear(*this);
    }

    [[nodiscard]] static clsDate GetDateFromDayOrderInYear(short DayOrderInYear, short Year)
    {
        return clsDate(_FromDayOrder(DayOrderInYear, Year));
    }

    [[nodiscard]] static bool IsLastDayInAMonth(const clsDate &Date)
    {
        const stDate &d = Date._V();
        return d.Day == _DaysInMonthUnchecked(d.Month, d.Year);
    }
    [[nodiscard]] bool IsLastDayInAMonth() const { return IsLastDayInAMonth(*this); }

    [[nodiscard]] static bool IsLastMonthInAYear(const clsDate &Date) { return Date._V().Month == 12; }
    [[nodiscard]] bool IsLastMonthInAYear() const { return IsLastMonthInAYear(*this); }

    // ==================================================================
    //  Increase / Decrease family
    //  static  : يرجع تاريخًا جديدًا ولا يعدّل الأصل
    //  instance: يعدّل الـ object نفسه ويرجع مرجعًا له (للتسلسل)
    //  نسخ "X" ترفض القيم السالبة؛ استخدم AddDays/AddMonths/AddYears للقيم السالبة.
    // ==================================================================
    [[nodiscard]] static clsDate DateAddDays(short Days, const clsDate &Date) { return AddDays(Date, Days); }

    // ---- Days ----
    [[nodiscard]] static clsDate IncreaseDateByOneDay(const clsDate &Date) { return AddDays(Date, 1); }
    clsDate &IncreaseDateByOneDay() { return *this = IncreaseDateByOneDay(*this); }

    [[nodiscard]] static clsDate IncreaseDateByXDays(const clsDate &Date, short Days)
    {
        _RequireNonNegative(Days, "days");
        return AddDays(Date, Days);
    }
    clsDate &IncreaseDateByXDays(short Days) { return *this = IncreaseDateByXDays(*this, Days); }

    [[nodiscard]] static clsDate DecreaseDateByOneDay(const clsDate &Date) { return AddDays(Date, -1); }
    clsDate &DecreaseDateByOneDay() { return *this = DecreaseDateByOneDay(*this); }

    [[nodiscard]] static clsDate DecreaseDateByXDays(const clsDate &Date, short Days)
    {
        _RequireNonNegative(Days, "days");
        return AddDays(Date, -static_cast<long long>(Days));
    }
    clsDate &DecreaseDateByXDays(short Days) { return *this = DecreaseDateByXDays(*this, Days); }

    // ---- Weeks ----
    [[nodiscard]] static clsDate IncreaseDateByOneWeek(const clsDate &Date) { return AddWeeks(Date, 1); }
    clsDate &IncreaseDateByOneWeek() { return *this = IncreaseDateByOneWeek(*this); }

    [[nodiscard]] static clsDate IncreaseDateByXWeeks(const clsDate &Date, short Weeks)
    {
        _RequireNonNegative(Weeks, "weeks");
        return AddWeeks(Date, Weeks);
    }
    clsDate &IncreaseDateByXWeeks(short Weeks) { return *this = IncreaseDateByXWeeks(*this, Weeks); }

    [[nodiscard]] static clsDate DecreaseDateByOneWeek(const clsDate &Date) { return AddWeeks(Date, -1); }
    clsDate &DecreaseDateByOneWeek() { return *this = DecreaseDateByOneWeek(*this); }

    [[nodiscard]] static clsDate DecreaseDateByXWeeks(const clsDate &Date, short Weeks)
    {
        _RequireNonNegative(Weeks, "weeks");
        return AddWeeks(Date, -static_cast<long long>(Weeks));
    }
    clsDate &DecreaseDateByXWeeks(short Weeks) { return *this = DecreaseDateByXWeeks(*this, Weeks); }

    // ---- Months ----
    [[nodiscard]] static clsDate IncreaseDateByOneMonth(const clsDate &Date) { return AddMonths(Date, 1); }
    clsDate &IncreaseDateByOneMonth() { return *this = IncreaseDateByOneMonth(*this); }

    [[nodiscard]] static clsDate IncreaseDateByXMonths(const clsDate &Date, short Months)
    {
        _RequireNonNegative(Months, "months");
        return AddMonths(Date, Months);
    }
    clsDate &IncreaseDateByXMonths(short Months) { return *this = IncreaseDateByXMonths(*this, Months); }

    [[nodiscard]] static clsDate DecreaseDateByOneMonth(const clsDate &Date) { return AddMonths(Date, -1); }
    clsDate &DecreaseDateByOneMonth() { return *this = DecreaseDateByOneMonth(*this); }

    [[nodiscard]] static clsDate DecreaseDateByXMonths(const clsDate &Date, short Months)
    {
        _RequireNonNegative(Months, "months");
        return AddMonths(Date, -static_cast<long long>(Months));
    }
    clsDate &DecreaseDateByXMonths(short Months) { return *this = DecreaseDateByXMonths(*this, Months); }

    // ---- Years ----
    [[nodiscard]] static clsDate IncreaseDateByOneYear(const clsDate &Date) { return AddYears(Date, 1); }
    clsDate &IncreaseDateByOneYear() { return *this = IncreaseDateByOneYear(*this); }

    [[nodiscard]] static clsDate IncreaseDateByXYears(const clsDate &Date, short Years)
    {
        _RequireNonNegative(Years, "years");
        return AddYears(Date, Years);
    }
    clsDate &IncreaseDateByXYears(short Years) { return *this = IncreaseDateByXYears(*this, Years); }

    [[nodiscard]] static clsDate DecreaseDateByOneYear(const clsDate &Date) { return AddYears(Date, -1); }
    clsDate &DecreaseDateByOneYear() { return *this = DecreaseDateByOneYear(*this); }

    [[nodiscard]] static clsDate DecreaseDateByXYears(const clsDate &Date, short Years)
    {
        _RequireNonNegative(Years, "years");
        return AddYears(Date, -static_cast<long long>(Years));
    }
    clsDate &DecreaseDateByXYears(short Years) { return *this = DecreaseDateByXYears(*this, Years); }

    // ---- Decades ----
    [[nodiscard]] static clsDate IncreaseDateByOneDecade(const clsDate &Date) { return AddYears(Date, 10); }
    clsDate &IncreaseDateByOneDecade() { return *this = IncreaseDateByOneDecade(*this); }

    [[nodiscard]] static clsDate IncreaseDateByXDecades(const clsDate &Date, short Decades)
    {
        _RequireNonNegative(Decades, "decades");
        return AddYears(Date, Decades * 10);
    }
    clsDate &IncreaseDateByXDecades(short Decades) { return *this = IncreaseDateByXDecades(*this, Decades); }

    [[nodiscard]] static clsDate DecreaseDateByOneDecade(const clsDate &Date) { return AddYears(Date, -10); }
    clsDate &DecreaseDateByOneDecade() { return *this = DecreaseDateByOneDecade(*this); }

    [[nodiscard]] static clsDate DecreaseDateByXDecades(const clsDate &Date, short Decades)
    {
        _RequireNonNegative(Decades, "decades");
        return AddYears(Date, -static_cast<long long>(Decades) * 10);
    }
    clsDate &DecreaseDateByXDecades(short Decades) { return *this = DecreaseDateByXDecades(*this, Decades); }

    // ---- Century / Millennium ----
    [[nodiscard]] static clsDate IncreaseDateByOneCentury(const clsDate &Date) { return AddYears(Date, 100); }
    clsDate &IncreaseDateByOneCentury() { return *this = IncreaseDateByOneCentury(*this); }

    [[nodiscard]] static clsDate DecreaseDateByOneCentury(const clsDate &Date) { return AddYears(Date, -100); }
    clsDate &DecreaseDateByOneCentury() { return *this = DecreaseDateByOneCentury(*this); }

    [[nodiscard]] static clsDate IncreaseDateByOneMillennium(const clsDate &Date) { return AddYears(Date, 1000); }
    clsDate &IncreaseDateByOneMillennium() { return *this = IncreaseDateByOneMillennium(*this); }

    [[nodiscard]] static clsDate DecreaseDateByOneMillennium(const clsDate &Date) { return AddYears(Date, -1000); }
    clsDate &DecreaseDateByOneMillennium() { return *this = DecreaseDateByOneMillennium(*this); }

    // ==================================================================
    //  Weekend / business days / vacations
    // ==================================================================
    [[nodiscard]] static bool IsEndOfWeek(const clsDate &Date) { return DayOfWeekOrder(Date) == 6; } // Saturday
    [[nodiscard]] bool IsEndOfWeek() const { return IsEndOfWeek(*this); }

    [[nodiscard]] static bool IsWeekEnd(const clsDate &Date, eWeekend Weekend = eWeekend::FridaySaturday)
    {
        return _IsWeekendIndex(DayOfWeekOrder(Date), Weekend);
    }
    [[nodiscard]] bool IsWeekEnd(eWeekend Weekend = eWeekend::FridaySaturday) const
    {
        return IsWeekEnd(*this, Weekend);
    }

    [[nodiscard]] static bool IsBusinessDay(const clsDate &Date, eWeekend Weekend = eWeekend::FridaySaturday)
    {
        return !IsWeekEnd(Date, Weekend);
    }
    [[nodiscard]] bool IsBusinessDay(eWeekend Weekend = eWeekend::FridaySaturday) const
    {
        return IsBusinessDay(*this, Weekend);
    }

    // Counts business days from StartDate up to EndDate.
    // EndDate itself is excluded unless IncludeEndDate is true.
    [[nodiscard]] static int CountBusinessDays(const clsDate &StartDate, const clsDate &EndDate,
                                               bool IncludeEndDate = false,
                                               eWeekend Weekend = eWeekend::FridaySaturday)
    {
        if (EndDate < StartDate)
            throw std::invalid_argument("End date cannot be before start date.");

        const int totalDays = GetDifferenceInDays(StartDate, EndDate, IncludeEndDate);
        int businessDays = (totalDays / 7) * 5;
        const int remainingDays = totalDays % 7;
        const int startDayOfWeek = DayOfWeekOrder(StartDate);
        for (int offset = 0; offset < remainingDays; ++offset)
        {
            if (!_IsWeekendIndex(static_cast<short>((startDayOfWeek + offset) % 7), Weekend))
                ++businessDays;
        }
        return businessDays;
    }
    [[nodiscard]] int CountBusinessDays(const clsDate &EndDate, bool IncludeEndDate = false,
                                        eWeekend Weekend = eWeekend::FridaySaturday) const
    {
        return CountBusinessDays(*this, EndDate, IncludeEndDate, Weekend);
    }

    [[nodiscard]] static short DaysUntilTheEndOfWeek(const clsDate &Date)
    {
        return static_cast<short>(6 - DayOfWeekOrder(Date));
    }
    [[nodiscard]] short DaysUntilTheEndOfWeek() const { return DaysUntilTheEndOfWeek(*this); }

    [[nodiscard]] static int DaysUntilTheEndOfMonth(const clsDate &Date)
    {
        const stDate &d = Date._V();
        const stDate endOfMonth{d.Year, d.Month, _DaysInMonthUnchecked(d.Month, d.Year)};
        return GetDifferenceInDays(Date, clsDate(endOfMonth), true);
    }
    [[nodiscard]] int DaysUntilTheEndOfMonth() const { return DaysUntilTheEndOfMonth(*this); }

    [[nodiscard]] static int DaysUntilTheEndOfYear(const clsDate &Date)
    {
        return GetDifferenceInDays(Date, clsDate(stDate{Date._V().Year, 12, 31}), true);
    }
    [[nodiscard]] int DaysUntilTheEndOfYear() const { return DaysUntilTheEndOfYear(*this); }

    [[nodiscard]] static int CalculateVacationDays(const clsDate &DateFrom, const clsDate &DateTo,
                                                   eWeekend Weekend = eWeekend::FridaySaturday)
    {
        return CountBusinessDays(DateFrom, DateTo, false, Weekend);
    }

    [[nodiscard]] static int getActualvacationDay(const clsDate &DateStart, const clsDate &DateEnd,
                                                  eWeekend Weekend = eWeekend::FridaySaturday)
    {
        return CountBusinessDays(DateStart, DateEnd, false, Weekend);
    }

    // First working day after a vacation of VacationDays business days
    // (the first vacation day is DateFrom, or the next business day if
    // DateFrom is a weekend).
    [[nodiscard]] static clsDate CalculateVacationReturnDate(const clsDate &DateFrom, short VacationDays,
                                                             eWeekend Weekend = eWeekend::FridaySaturday)
    {
        _RequireNonNegative(VacationDays, "vacation days");
        clsDate current = DateFrom;
        (void)current._V();

        while (IsWeekEnd(current, Weekend))
            current = AddDays(current, 1);

        int remaining = VacationDays;
        while (remaining > 0)
        {
            if (!IsWeekEnd(current, Weekend))
                --remaining;
            current = AddDays(current, 1);
        }
        while (IsWeekEnd(current, Weekend))
            current = AddDays(current, 1);
        return current;
    }
    [[nodiscard]] clsDate CalculateVacationReturnDate(short VacationDays,
                                                      eWeekend Weekend = eWeekend::FridaySaturday) const
    {
        return CalculateVacationReturnDate(*this, VacationDays, Weekend);
    }

    // ==================================================================
    //  Periods
    // ==================================================================
    [[nodiscard]] static stPeriod MakePeriod(const clsDate &Start, const clsDate &End)
    {
        stPeriod period{Start._V(), End._V()};
        ValidatePeriod(period);
        return period;
    }

    static void ValidatePeriod(const stPeriod &Period)
    {
        _Validate(Period.StartDate);
        _Validate(Period.EndDate);
        if (Period.EndDate < Period.StartDate)
            throw std::invalid_argument("Period end date cannot be before start date.");
    }

    [[nodiscard]] static bool IsOverlapPeriods(const stPeriod &Period1, const stPeriod &Period2)
    {
        ValidatePeriod(Period1);
        ValidatePeriod(Period2);
        return !(Period1.EndDate < Period2.StartDate) && !(Period2.EndDate < Period1.StartDate);
    }

    [[nodiscard]] static int PeriodLengthInDays(const stPeriod &Period, bool IncludeEndDate = false)
    {
        ValidatePeriod(Period);
        return GetDifferenceInDays(clsDate(Period.StartDate), clsDate(Period.EndDate), IncludeEndDate);
    }

    [[nodiscard]] static bool IsDateInPeriod(const clsDate &Date, const stPeriod &Period)
    {
        ValidatePeriod(Period);
        const stDate &d = Date._V();
        return !(d < Period.StartDate) && !(Period.EndDate < d);
    }
    [[nodiscard]] bool IsDateInPeriod(const stPeriod &Period) const { return IsDateInPeriod(*this, Period); }

    [[nodiscard]] static int CountOverlapDays(const stPeriod &Period1, const stPeriod &Period2)
    {
        if (!IsOverlapPeriods(Period1, Period2))
            return 0;
        const stDate overlapStart = std::max(Period1.StartDate, Period2.StartDate);
        const stDate overlapEnd = std::min(Period1.EndDate, Period2.EndDate);
        return GetDifferenceInDays(clsDate(overlapStart), clsDate(overlapEnd), true);
    }

    // ==================================================================
    //  Age
    //  static  : CalculateAge(birth [, asOf])
    //  instance: GetAge([asOf])  ->  الـ object هو تاريخ الميلاد
    // ==================================================================
    [[nodiscard]] static stAge CalculateAge(const clsDate &BirthDate, const clsDate &AsOfDate = GetSystemDate())
    {
        const stDate &b = BirthDate._V();
        const stDate &a = AsOfDate._V();
        if (a < b)
            throw std::invalid_argument("Birth date cannot be after the reference date.");

        int years = a.Year - b.Year;
        int months = a.Month - b.Month;
        int days = a.Day - b.Day;

        if (days < 0)
        {
            const short prevMonth = a.Month == 1 ? short{12} : static_cast<short>(a.Month - 1);
            const short prevYear = a.Month == 1 ? static_cast<short>(a.Year - 1) : a.Year;
            days += _DaysInMonthUnchecked(prevMonth, prevYear);
            --months;
        }
        if (months < 0)
        {
            months += 12;
            --years;
        }
        return stAge{years, months, days};
    }
    [[nodiscard]] stAge GetAge(const clsDate &AsOfDate = GetSystemDate()) const
    {
        return CalculateAge(*this, AsOfDate);
    }

    // ==================================================================
    //  String helpers, parsing & formatting
    // ==================================================================
    // Splits on Delim and drops empty tokens.
    [[nodiscard]] static std::vector<std::string> SplitString(const std::string &S1, const std::string &Delim)
    {
        if (Delim.empty())
            throw std::invalid_argument("Delimiter cannot be empty.");

        std::vector<std::string> tokens;
        size_t tokenStart = 0;
        size_t pos;
        while ((pos = S1.find(Delim, tokenStart)) != std::string::npos)
        {
            std::string word = S1.substr(tokenStart, pos - tokenStart);
            if (!word.empty())
                tokens.push_back(std::move(word));
            tokenStart = pos + Delim.length();
        }
        std::string lastWord = S1.substr(tokenStart);
        if (!lastWord.empty())
            tokens.push_back(std::move(lastWord));
        return tokens;
    }

    [[nodiscard]] static std::string ReplaceWordInString(std::string S1, const std::string &StringToReplace,
                                                         const std::string &ReplaceTo)
    {
        if (StringToReplace.empty())
            throw std::invalid_argument("Search text cannot be empty.");

        size_t pos = 0;
        while ((pos = S1.find(StringToReplace, pos)) != std::string::npos)
        {
            S1.replace(pos, StringToReplace.length(), ReplaceTo);
            pos += ReplaceTo.length();
        }
        return S1;
    }

    // Parses "day/month/year" (separator configurable, spaces around are ignored).
    [[nodiscard]] static clsDate StringToDate(const std::string &StringDate, char Separator = '/')
    {
        return clsDate(_Parse(StringDate, Separator));
    }

    // Same as StringToDate but returns std::nullopt instead of throwing.
    [[nodiscard]] static std::optional<clsDate> TryStringToDate(const std::string &StringDate,
                                                                char Separator = '/') noexcept
    {
        try
        {
            return StringToDate(StringDate, Separator);
        }
        catch (...)
        {
            return std::nullopt;
        }
    }

    // Format tokens (case-sensitive):
    //   yyyy year        yy   2-digit year
    //   MMMM month name  MMM  short month name
    //   mm   month 01-12 m    month 1-12
    //   dd   day 01-31   d    day 1-31
    //   dddd weekday name  ddd short weekday name
    // Any other character is copied as-is. Example: "dddd, d MMMM yyyy".
    [[nodiscard]] static std::string FormatDate(const clsDate &Date, const std::string &DateFormat)
    {
        const stDate &d = Date._V();
        const auto pad2 = [](int value)
        {
            std::string s = std::to_string(value);
            return s.size() < 2 ? "0" + s : s;
        };

        std::string result;
        size_t i = 0;
        while (i < DateFormat.size())
        {
            const char c = DateFormat[i];
            size_t n = 1;
            while (i + n < DateFormat.size() && DateFormat[i + n] == c)
                ++n;

            std::string piece;
            bool matched = false;
            if (c == 'y')
            {
                if (n == 4) { piece = std::to_string(d.Year); matched = true; }
                else if (n == 2) { piece = pad2(d.Year % 100); matched = true; }
            }
            else if (c == 'M')
            {
                if (n == 3) { piece = MonthShortName(d.Month); matched = true; }
                else if (n == 4) { piece = MonthFullName(d.Month); matched = true; }
            }
            else if (c == 'm')
            {
                if (n == 1) { piece = std::to_string(d.Month); matched = true; }
                else if (n == 2) { piece = pad2(d.Month); matched = true; }
            }
            else if (c == 'd')
            {
                if (n == 1) { piece = std::to_string(d.Day); matched = true; }
                else if (n == 2) { piece = pad2(d.Day); matched = true; }
                else if (n == 3) { piece = DayShortName(DayOfWeekOrder(Date)); matched = true; }
                else if (n == 4) { piece = DayFullName(DayOfWeekOrder(Date)); matched = true; }
            }

            if (matched)
                result += piece;
            else
                result.append(n, c);
            i += n;
        }
        return result;
    }
    [[nodiscard]] std::string FormatDate(const std::string &DateFormat = "dd/mm/yyyy") const
    {
        return FormatDate(*this, DateFormat);
    }

    // Always "day/month/year" without zero padding, e.g. 5/3/2024.
    [[nodiscard]] static std::string DateToString(const clsDate &Date) { return FormatDate(Date, "d/m/yyyy"); }
    [[nodiscard]] std::string DateToString() const { return clsDate::DateToString(*this); }
    [[nodiscard]] std::string ToString() const { return DateToString(*this); }

    void Print() const { std::cout << DateToString() << std::endl; }

    friend std::ostream &operator<<(std::ostream &os, const clsDate &Date) { return os << Date.DateToString(); }

    // ==================================================================
    //  Calendar printing
    // ==================================================================
    static void PrintMonthCalendar(short Month, short Year)
    {
        const short firstDay = DayOfWeekOrder(1, Month, Year); // validates month & year
        const short numberOfDays = NumberOfDaysInMonth(Month, Year);

        std::printf("\n  _______________%s_______________\n\n", MonthShortName(Month).c_str());
        std::printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");

        short column = 0;
        for (; column < firstDay; ++column)
            std::printf("     ");

        for (short day = 1; day <= numberOfDays; ++day)
        {
            std::printf("%5d", day);
            if (++column == 7)
            {
                column = 0;
                std::printf("\n");
            }
        }
        std::printf("\n __________________________________\n");
    }
    void PrintMonthCalendar() const { PrintMonthCalendar(_V().Month, _Date.Year); }

    static void PrintYearCalendar(short Year)
    {
        ValidateYear(Year);
        std::printf("\n __________________________________\n\n");
        std::printf("            Calendar - %d\n", Year);
        std::printf(" __________________________________\n");
        for (short month = 1; month <= 12; ++month)
            PrintMonthCalendar(month, Year);
    }
    void PrintYearCalendar() const { PrintYearCalendar(_V().Year); }

    // ==================================================================
    //  Console input (loops until the user types a valid value;
    //  throws std::runtime_error if the input stream is closed)
    // ==================================================================
    static int ReadIntegerInRange(const std::string &Prompt, int Minimum, int Maximum)
    {
        if (Minimum > Maximum)
            throw std::invalid_argument("Minimum input value cannot exceed maximum.");

        std::string input;
        while (true)
        {
            std::cout << Prompt;
            if (!std::getline(std::cin >> std::ws, input))
                throw std::runtime_error("Unable to read input.");

            std::istringstream stream(input);
            int value = 0;
            char extra{};
            if ((stream >> value) && !(stream >> extra) && value >= Minimum && value <= Maximum)
                return value;

            std::cout << " Invalid input. Enter a whole number between "
                      << Minimum << " and " << Maximum << ".\n";
        }
    }

    [[nodiscard]] static short ReadYear()
    {
        return static_cast<short>(ReadIntegerInRange(" Please enter a year (1-32767): ", kMinYear, kMaxYear));
    }

    [[nodiscard]] static short ReadMonth()
    {
        return static_cast<short>(ReadIntegerInRange(" Please enter a Month (1-12): ", 1, 12));
    }

    [[nodiscard]] static short ReadDay()
    {
        return static_cast<short>(ReadIntegerInRange(" Please enter a Day (1-31): ", 1, 31));
    }

    // Asks only for days that really exist in that month/year.
    [[nodiscard]] static short ReadDay(short Month, short Year)
    {
        const short maxDay = NumberOfDaysInMonth(Month, Year);
        return static_cast<short>(ReadIntegerInRange(
            " Please enter a Day (1-" + std::to_string(maxDay) + "): ", 1, maxDay));
    }

    // Year -> Month -> Day, so an impossible date can never be entered.
    [[nodiscard]] static clsDate ReadFullDate()
    {
        const short year = ReadYear();
        const short month = ReadMonth();
        const short day = ReadDay(month, year);
        return clsDate(stDate{year, month, day});
    }

    [[nodiscard]] static std::string ReadStringDate(const std::string &Message)
    {
        std::string text;
        std::cout << Message;
        if (!std::getline(std::cin >> std::ws, text))
            throw std::runtime_error("Unable to read the date.");
        return text;
    }

    // One-line entry such as 25/12/2024, repeated until it is valid.
    [[nodiscard]] static clsDate ReadDate(const std::string &Prompt = "Enter date (day/month/year): ")
    {
        while (true)
        {
            try
            {
                return StringToDate(ReadStringDate(Prompt));
            }
            catch (const std::invalid_argument &ex)
            {
                std::cout << " " << ex.what() << "\n";
            }
            catch (const std::out_of_range &ex)
            {
                std::cout << " " << ex.what() << "\n";
            }
        }
    }

    [[nodiscard]] static short ReadDaysToAdd()
    {
        return static_cast<short>(ReadIntegerInRange(
            "\nHow many days to add? ", 0, std::numeric_limits<short>::max()));
    }

    [[nodiscard]] static short ReadVacationDays()
    {
        return static_cast<short>(ReadIntegerInRange(
            "\nPlease enter vacation days? ", 0, std::numeric_limits<short>::max()));
    }

    [[nodiscard]] static stPeriod ReadPeriod()
    {
        stPeriod period;
        std::cout << "\nEnter Start Date:\n";
        period.StartDate = ReadFullDate()._Date;
        while (true)
        {
            std::cout << "\nEnter End Date:\n";
            period.EndDate = ReadFullDate()._Date;
            if (!(period.EndDate < period.StartDate))
                return period;
            std::cout << " End date cannot be before start date. Please enter the end date again.\n";
        }
    }

    // يقرأ التاريخ من المستخدم (سنة ثم شهر ثم يوم) ويخزنه في الـ object
    clsDate &Read()
    {
        return *this = ReadFullDate();
    }
};