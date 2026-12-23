#pragma once
#pragma once
#include <iostream>
#include <string>
using namespace std;
class clsPerson
{
private:
    string FirstName;
    string LastName;
    string PhoneNumber;
    string Email;

public:
    void Print();
    void setFirstName(string FirstName);
    void setLastName(string LastNsame);
    void setPhoneNumber(string PhoneNumber);
    void setEmail(string Email);
    string getFirstName();
    string getLastName();
    string getPhoneNumber();
    string getEmail();
    void Add_New_Person();
    clsPerson(string FirstName, string LastName, string PhoneNumber, string Email);
    // clsPerson(clsPerson Person);
    clsPerson();
};