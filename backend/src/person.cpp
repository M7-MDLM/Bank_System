#include "../include/person.hpp"
#include <stdexcept>
#include <string>
#include <iostream>
#include <algorithm>

using namespace std;

clsPerson::clsPerson(string FirstName, string LastName, string PhoneNumber, string Email)
{
    this->FirstName = FirstName;
    this->LastName = LastName;
    this->PhoneNumber = PhoneNumber;
    this->Email = Email;
}

clsPerson::clsPerson() {}
void clsPerson::setFirstName(string FirstName) { this->FirstName = FirstName; }
void clsPerson::setLastName(string LastName) { this->LastName = LastName; }
void clsPerson::setPhoneNumber(string PhoneNumber) { this->PhoneNumber = PhoneNumber; }
void clsPerson::setEmail(string Email) { this->Email = Email; }
string clsPerson::getFirstName() { return this->FirstName; }
string clsPerson::getLastName() { return this->LastName; }
string clsPerson::getPhoneNumber() { return this->PhoneNumber; }
string clsPerson::getEmail() { return this->Email; }

void clsPerson::Print()
{
    cout << "------------- Person Info ------------" << endl;
    cout << "Name: " << getFirstName() + " " + getLastName() << endl;
    cout << "Phone Number: " << getPhoneNumber() << endl;
    cout << "Email: " << getEmail() << endl;
    cout << "-----------------------------------------" << endl;
}
void clsPerson::Add_New_Person()
{
    string FirstName = "", LastName = "", PhoneNumber = "", Email = "";
    cout << "enter first name " << endl;
    cin >> FirstName;
    cout << "enter Last name " << endl;
    cin >> LastName;
    cout << "enter PhoneNumber" << endl;
    cin >> PhoneNumber;
    cout << " Email " << endl;
    cin >> Email;
}