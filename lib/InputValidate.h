// ProgrammingAdivces.com
// Mohammed Abu-Hadhoud

#pragma once
#include <iostream>
#include <string>
#include <limits>
#include "MyStringLib.h"
#include "MyDateLib.h"

class clsInputValidate
{

public:
	static bool IsNumberBetween(short Number, short From, short To)
	{
		if (Number >= From && Number <= To)
			return true;
		else
			return false;
	}

	static bool IsNumberBetween(int Number, int From, int To)
	{
		if (Number >= From && Number <= To)
			return true;
		else
			return false;
	}

	static bool IsNumberBetween(float Number, float From, float To)
	{
		if (Number >= From && Number <= To)
			return true;
		else
			return false;
	}

	static bool IsNumberBetween(double Number, double From, double To)
	{
		if (Number >= From && Number <= To)
			return true;
		else
			return false;
	}

	static bool IsDateBetween(clsDate Date, clsDate From, clsDate To)
	{
		// Date>=From && Date<=To
		if ((clsDate::IsDate1AfterDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From)) &&
			(clsDate::IsDate1BeforeDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To)))
		{
			return true;
		}

		// Date>=To && Date<=From
		if ((clsDate::IsDate1AfterDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To)) &&
			(clsDate::IsDate1BeforeDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From)))
		{
			return true;
		}

		return false;
	}

	// reads a whole line, so "12abc" is rejected (cin >> Number would accept it as 12)
	static int ReadIntNumber(string ErrorMessage = "Invalid Number, Enter again\n")
	{
		string S1;
		int Number;
		while (true)
		{
			if (!getline(cin, S1))
				throw runtime_error("Input ended while reading a number.");

			if (clsString::TryConvertToInt(S1, Number))
				return Number;

			cout << ErrorMessage;
		}
	}

	static int ReadIntNumberBetween(int From, int To, string ErrorMessage = "Number is not within range, Enter again:\n")
	{
		int Number = ReadIntNumber();

		while (!IsNumberBetween(Number, From, To))
		{
			cout << ErrorMessage;
			Number = ReadIntNumber();
		}
		return Number;
	}

	static double ReadDblNumber(string ErrorMessage = "Invalid Number, Enter again\n")
	{
		string S1;
		double Number;
		while (true)
		{
			if (!getline(cin, S1))
				throw runtime_error("Input ended while reading a number.");

			if (clsString::TryConvertToDouble(S1, Number))
				return Number;

			cout << ErrorMessage;
		}
	}

	static double ReadDblNumberBetween(double From, double To, string ErrorMessage = "Number is not within range, Enter again:\n")
	{
		double Number = ReadDblNumber();

		while (!IsNumberBetween(Number, From, To))
		{
			cout << ErrorMessage;
			Number = ReadDblNumber();
		}
		return Number;
	}

	// static bool IsValideDate(clsDate &Date){return clsDate::IsValid(Date);}

	//==================================================================
	//                        String Validation
	//==================================================================

	static bool IsBlank(const string &S1)
	{
		return clsString::Trim(S1).empty();
	}

	static bool IsDigitsOnly(const string &S1)
	{
		return clsString::IsAllAllowed(S1, clsString::enValidChar::DigitsOnly);
	}

	static bool IsLettersOnly(const string &S1)
	{
		return clsString::IsAllAllowed(S1, clsString::enValidChar::LettersOnly);
	}

	static bool IsAlphaNumeric(const string &S1)
	{
		return clsString::IsAllAllowed(S1, clsString::enValidChar::LettersAndDigits);
	}

	static bool IsLengthBetween(const string &S1, size_t From, size_t To)
	{
		return (S1.length() >= From && S1.length() <= To);
	}

	static bool HasUpper(const string &S1)
	{
		return clsString::HasKind(S1, clsString::enCharKind::Capital);
	}

	static bool HasLower(const string &S1)
	{
		return clsString::HasKind(S1, clsString::enCharKind::Small);
	}

	static bool HasDigit(const string &S1)
	{
		return clsString::HasKind(S1, clsString::enCharKind::Digit);
	}

	static bool HasSymbol(const string &S1)
	{
		return clsString::HasKind(S1, clsString::enCharKind::Symbol);
	}

	// ---------------------------- Name ----------------------------
	// letters only + one space between words (the ends are trimmed first)

	static string CleanName(const string &Name)
	{
		return clsString::RemoveExtraSpaces(clsString::Trim(Name));
	}

	static bool IsValidName(const string &Name)
	{
		string CleanedName = CleanName(Name);

		if (CleanedName.empty())
			return false;

		// "Ahmed  Ali" is not valid: the original must equal the cleaned one
		if (CleanedName != clsString::Trim(Name))
			return false;

		return clsString::IsAllAllowed(clsString::RemoveAllSpaces(CleanedName), clsString::enValidChar::LettersOnly);
	}

	static bool IsValidFullName(const string &Name)
	{
		return IsValidName(Name) && clsString::CountWords(CleanName(Name)) >= 2;
	}

	// ---------------------------- Phone ----------------------------
	// "+970 (59) 912-3456"  ->  "+970599123456"

	static string CleanPhoneNumber(const string &phonenumber)
	{
		return clsString::RemoveCharacters(clsString::Trim(phonenumber), " -.()");
	}

	// optional + at the start, then 7 to 15 digits
	static bool IsValidPhoneNumber(const string &phonenumber)
	{
		if (phonenumber.length() == 0)
			return false;

		string Digits = (phonenumber[0] == '+') ? phonenumber.substr(1) : phonenumber;

		return IsLengthBetween(Digits, 7, 15) && IsDigitsOnly(Digits);
	}

	// ---------------------------- Email ----------------------------

	static bool IsValidEmail(const string &Email)
	{
		if (Email.empty() || Email.length() > 254)
			return false;

		for (char c : Email)
		{
			if (isspace(static_cast<unsigned char>(c)) || iscntrl(static_cast<unsigned char>(c)))
				return false;
		}

		size_t At = Email.find('@');
		if (At == string::npos || At != Email.rfind('@'))
			return false;

		string Local = Email.substr(0, At);
		string Domain = Email.substr(At + 1);

		// local part
		if (Local.empty() || Local.length() > 64)
			return false;
		if (Local.front() == '.' || Local.back() == '.' || Local.find("..") != string::npos)
			return false;
		for (char c : Local)
		{
			if (!isalnum(static_cast<unsigned char>(c)) && string("!#$%&'*+/=?^_`{|}~-.").find(c) == string::npos)
				return false;
		}

		// domain part: labels separated by dots (SplitString skips empty parts, so compare after joining)
		vector<string> vLabels = clsString::SplitString(Domain, ".");
		if (vLabels.size() < 2 || clsString::JoinString(vLabels, ".") != Domain)
			return false;

		for (const string &Label : vLabels)
		{
			if (Label.length() > 63 || Label.front() == '-' || Label.back() == '-')
				return false;
			for (char c : Label)
			{
				if (!isalnum(static_cast<unsigned char>(c)) && c != '-')
					return false;
			}
		}

		// the last part (.com) can't be digits only, so user@192.168.1.1 is rejected
		return !IsDigitsOnly(vLabels.back());
	}

	// ------------------------- Username / Password -------------------------

	// 3-20 chars, starts with a letter, then letters / digits / _
	static bool IsValidUsername(const string &Username)
	{
		if (!IsLengthBetween(Username, 3, 20))
			return false;

		if (!isalpha(static_cast<unsigned char>(Username[0])))
			return false;

		return IsAlphaNumeric(clsString::RemoveCharacters(Username, "_"));
	}

	static bool IsStrongPassword(const string &Password, size_t MinLength = 8)
	{
		return Password.length() >= MinLength && HasUpper(Password) && HasLower(Password) &&
			   HasDigit(Password) && HasSymbol(Password);
	}

	// ---------------------------- URL / IP / Card ----------------------------

	static bool IsValidURL(const string &URL)
	{
		string Rest;

		if (clsString::StartsWith(URL, "https://", false))
			Rest = URL.substr(8);
		else if (clsString::StartsWith(URL, "http://", false))
			Rest = URL.substr(7);
		else
			return false;

		if (Rest.empty() || Rest.find_first_of(" \t\r\n") != string::npos)
			return false;

		string Host = Rest.substr(0, Rest.find_first_of("/?#"));

		if (Host.find('.') == string::npos || Host.front() == '.' || Host.back() == '.')
			return false;

		return clsString::RemoveCharacters(Host, ".-:").empty() || IsAlphaNumeric(clsString::RemoveCharacters(Host, ".-:"));
	}

	static bool IsValidIPv4(const string &IP)
	{
		vector<string> vParts = clsString::SplitString(IP, ".");

		if (vParts.size() != 4 || clsString::JoinString(vParts, ".") != IP)
			return false;

		for (const string &Part : vParts)
		{
			if (!IsDigitsOnly(Part) || Part.length() > 3)
				return false;
			if (Part.length() > 1 && Part[0] == '0')
				return false;
			if (stoi(Part) > 255)
				return false;
		}
		return true;
	}

	// Luhn algorithm, spaces and dashes are ignored
	static bool IsValidCardNumber(const string &CardNumber)
	{
		string Number = clsString::RemoveCharacters(clsString::Trim(CardNumber), " -");

		if (!IsDigitsOnly(Number) || !IsLengthBetween(Number, 12, 19))
			return false;

		int Sum = 0;
		bool Double = false;

		for (size_t i = Number.length(); i-- > 0;)
		{
			int Digit = Number[i] - '0';
			if (Double)
			{
				Digit *= 2;
				if (Digit > 9)
					Digit -= 9;
			}
			Sum += Digit;
			Double = !Double;
		}
		return (Sum % 10 == 0);
	}

	// ---------------------- Records (before saving to a file) ----------------------
	// a record is saved as one line:  Field1#//#Field2#//#Field3

	// a field can't contain the delimiter or a line break (the line would be read back wrong)
	static bool IsValidRecordField(const string &Field, const string &Delimiter = "#//#")
	{
		if (Delimiter.empty())
			return false;

		return Field.find(Delimiter) == string::npos && Field.find_first_of("\r\n") == string::npos;
	}

	static bool IsValidRecord(const vector<string> &Record, const string &Delimiter = "#//#")
	{
		if (Record.empty())
			return false;

		for (const string &Field : Record)
		{
			if (!IsValidRecordField(Field, Delimiter))
				return false;
		}
		return true;
	}

	// checks a line read from a file: one line only, and the expected number of fields
	static bool IsValidRecordLine(const string &Line, size_t ExpectedFieldCount, const string &Delimiter = "#//#")
	{
		if (Line.empty() || Delimiter.empty() || Line.find_first_of("\r\n") != string::npos)
			return false;

		return clsString::SplitStringKeepEmptyParts(Line, Delimiter).size() == ExpectedFieldCount;
	}

	// makes a field safe to save: trim, line breaks become spaces, the delimiter is removed
	static string CleanRecordField(const string &Field, const string &Delimiter = "#//#")
	{
		string Cleaned = clsString::Trim(Field);

		for (char &c : Cleaned)
		{
			if (c == '\r' || c == '\n')
				c = ' ';
		}

		if (!Delimiter.empty())
			Cleaned = clsString::ReplaceWordInString(Cleaned, Delimiter, "");

		return Cleaned;
	}

	// ---------------------------- Read strings ----------------------------
	// MaxAttempts = number of tries allowed. Try... functions return false when the tries run out
	// (or the input ends) and leave Result unchanged. The Read... functions ask until valid.

	static bool TryReadValidString(string Message, const function<bool(const string &)> &IsValid,
								   string &Result, short MaxAttempts = 3, string ErrorMessage = "Invalid input, Enter again:\n")
	{
		cout << Message;
		return _ReadUntilValid(IsValid, Result, MaxAttempts, ErrorMessage, true);
	}

	static string ReadValidString(string Message, const function<bool(const string &)> &IsValid, string ErrorMessage = "Invalid input, Enter again:\n")
	{
		string S1;

		if (!TryReadValidString(Message, IsValid, S1, 0, ErrorMessage))
			throw runtime_error("Input ended while reading: " + Message);

		return S1;
	}

	// ---- read a text made only of one kind of characters (letters, digits, symbols...) ----
	// ReadStringOfKind("Enter code: ", clsString::enCharKind::Digit)
	// ReadStringOfKinds("Enter name: ", {clsString::enCharKind::Letter, clsString::enCharKind::Space})
	// ErrorMessage = "" builds a message from the kind names. The result is trimmed.

	static bool TryReadStringOfKinds(string Message, const vector<clsString::enCharKind> &Kinds, string &Result, short MaxAttempts = 3, string ErrorMessage = "")
	{
		if (ErrorMessage.empty())
			ErrorMessage = _KindsErrorMessage(Kinds);

		// the spaces at both ends are trimmed before checking and before returning
		string S1;
		if (!TryReadValidString(Message, [&Kinds](const string &Line)
								{ return clsString::IsAllOfKinds(clsString::Trim(Line), Kinds); }, S1, MaxAttempts, ErrorMessage))
			return false;

		Result = clsString::Trim(S1);
		return true;
	}

	static string ReadStringOfKinds(string Message, const vector<clsString::enCharKind> &Kinds, string ErrorMessage = "")
	{
		string S1;

		if (!TryReadStringOfKinds(Message, Kinds, S1, 0, ErrorMessage))
			throw runtime_error("Input ended while reading: " + Message);

		return S1;
	}

	static bool TryReadStringOfKind(string Message, clsString::enCharKind Kind, string &Result, short MaxAttempts = 3, string ErrorMessage = "")
	{
		return TryReadStringOfKinds(Message, vector<clsString::enCharKind>{Kind}, Result, MaxAttempts, ErrorMessage);
	}

	static string ReadStringOfKind(string Message, clsString::enCharKind Kind, string ErrorMessage = "")
	{
		return ReadStringOfKinds(Message, vector<clsString::enCharKind>{Kind}, ErrorMessage);
	}

	// ---- read numbers with a limited number of attempts ----

	static bool TryReadIntNumber(int &Number, short MaxAttempts = 3, string ErrorMessage = "Invalid Number, Enter again\n")
	{
		string S1;
		return _ReadUntilValid([&Number](const string &Line)
							   { return clsString::TryConvertToInt(Line, Number); },
							   S1, MaxAttempts, ErrorMessage, false);
	}

	static bool TryReadIntNumberBetween(int &Number, int From, int To, short MaxAttempts = 3, string ErrorMessage = "Number is not within range, Enter again:\n")
	{
		string S1;
		return _ReadUntilValid([&](const string &Line)
							   {
								   int Value;
								   if (!clsString::TryConvertToInt(Line, Value) || !IsNumberBetween(Value, From, To))
									   return false;
								   Number = Value;
								   return true; },
							   S1, MaxAttempts, ErrorMessage, false);
	}

	static bool TryReadDblNumber(double &Number, short MaxAttempts = 3, string ErrorMessage = "Invalid Number, Enter again\n")
	{
		string S1;
		return _ReadUntilValid([&Number](const string &Line)
							   { return clsString::TryConvertToDouble(Line, Number); },
							   S1, MaxAttempts, ErrorMessage, false);
	}

	static bool TryReadDblNumberBetween(double &Number, double From, double To, short MaxAttempts = 3, string ErrorMessage = "Number is not within range, Enter again:\n")
	{
		string S1;
		return _ReadUntilValid([&](const string &Line)
							   {
								   double Value;
								   if (!clsString::TryConvertToDouble(Line, Value) || !IsNumberBetween(Value, From, To))
									   return false;
								   Number = Value;
								   return true; },
							   S1, MaxAttempts, ErrorMessage, false);
	}

	static string ReadName(string Message = "Enter name: ")
	{
		return CleanName(ReadValidString(Message, IsValidNameWrapper, "Name must be letters only, one space between words. Enter again:\n"));
	}

	static string ReadPhoneNumber(string Message = "Enter phone number: ")
	{
		return CleanPhoneNumber(ReadValidString(Message, IsValidCleanPhone, "Invalid phone number (7-15 digits). Enter again:\n"));
	}

	static string ReadEmail(string Message = "Enter email: ")
	{
		return clsString::Trim(ReadValidString(Message, IsValidEmailWrapper, "Invalid email, Enter again:\n"));
	}
	static bool IsYesOrNo(const string &S1)
	{
		string Answer = clsString::LowerAllLetters(clsString::Trim(S1));

		return (Answer == "y" || Answer == "yes" || Answer == "n" || Answer == "no");
	}
	static bool ReadYesNo(string Message = "Do you want to continue? (y/n): ", string ErrorMessage = "Please enter y or n: ")
	{
		string S1 = ReadValidString(Message, IsYesOrNo, ErrorMessage);

		return clsString::LowerAllLetters(clsString::Trim(S1))[0] == 'y';
	}
	static bool TryReadYesNo(string Message, bool &Answer, short MaxAttempts = 3, string ErrorMessage = "Please enter y or n: ")
	{
		string S1;

		if (!TryReadValidString(Message, IsYesOrNo, S1, MaxAttempts, ErrorMessage))
			return false;

		Answer = (clsString::LowerAllLetters(clsString::Trim(S1))[0] == 'y');
		return true;
	}
	private:
	// reads lines until IsValidLine accepts one. MaxAttempts <= 0 means unlimited.
	// returns false when the attempts run out or the input ends
	static bool _ReadUntilValid(const function<bool(const string &)> &IsValidLine, string &Line, short MaxAttempts, const string &ErrorMessage, bool SkipLeadingWhitespace)
	{
		string Input;
		int Attempt = 0;

		while (true)
		{
			bool ReadOk = SkipLeadingWhitespace ? static_cast<bool>(getline(cin >> ws, Input))
												: static_cast<bool>(getline(cin, Input));
			if (!ReadOk)
				return false;

			if (IsValidLine(Input))
			{
				Line = Input;
				return true;
			}

			if (MaxAttempts > 0 && ++Attempt >= MaxAttempts)
				return false;

			cout << ErrorMessage;
		}
	}

	static string _KindsErrorMessage(const vector<clsString::enCharKind> &Kinds)
	{
		string Names;
		for (size_t i = 0; i < Kinds.size(); i++)
			Names += (i == 0 ? "" : ", ") + clsString::GetKindName(Kinds[i]);

		return "Input must contain only (" + Names + "). Enter again:\n";
	}

	// ReadValidString needs functions with the exact signature bool(const string&)
	static bool IsValidNameWrapper(const string &S1) { return IsValidName(CleanName(S1)); }
	static bool IsValidCleanPhone(const string &S1) { return IsValidPhoneNumber(CleanPhoneNumber(S1)); }
	static bool IsValidEmailWrapper(const string &S1) { return IsValidEmail(clsString::Trim(S1)); }
	// asks until the user enters yes or no. Returns true for yes, false for no


	// same, but gives up after MaxAttempts wrong answers (Answer is unchanged in that case)
};
