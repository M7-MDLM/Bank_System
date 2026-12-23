#include <iostream>
#include "classes/.h/clsBankClient.h"
#include <fstream>
#include <stdlib.h>
#include <conio.h>
#include <vector>
#include <iomanip>
#include "lib/MyStringLib.h"
#include "lib/InputValidate.h"
#include "classes/.h/clsBankClient.h"
#include "lib/MyVectorLib.h"
using namespace std;
clsBankClient Login()
{
    string account_number = clsString::ReadString("Enter account Number ");
    while (!clsBankClient::IsClientExist(account_number))
    {
        cout << "\nAccount number is not found, choose another one: ";
        account_number = clsString::ReadString("enter valid account number\n");
    }
    clsBankClient Client = clsBankClient::Find_Client(account_number);
    for (short attempts = 3; attempts > 0; --attempts)
    {
        string pincode;
        cout << "enter pin code for account number\n";
        if (!getline(cin, pincode))
            return clsBankClient();

        if (pincode == Client.getPin_Code())
            return Client;

        cout << "Incorrect pin code, attempts remaining: " << attempts - 1 << endl;
    }

    cout << "Invalid login: incorrect PIN code.\n";
    return clsBankClient();
}
void ChoiceUpdateMenu(clsBankClient &Client)
{
    int choice = clsInputValidate::ReadIntNumberBetween(0, 3, "enter number betwwen 0 and 3\n");
    switch (choice)
    {
    case 1:
    { // Update phone
        string PhoneNumber;
        cout << "enter new Phone number\n";
        // check Valid Phone Number
        getline(cin >> ws, PhoneNumber);
        PhoneNumber = clsInputValidate::CleanPhoneNumber(PhoneNumber);
        Client.setPhoneNumber(PhoneNumber);
        Client.setMode(clsBankClient::enMode::UpdateMode);
        cout << "done update phone number\n";
        Client.Print();
        break;
    }
    case 2:
    { // email
        string email;
        cout << "enter new email\n";
        email = clsInputValidate::ReadEmail("enter Email address\n");
        Client.setEmail(email);
        Client.setMode(clsBankClient::enMode::UpdateMode);
        cout << "done update phone number\n";
        Client.Print();
        break;
    }
    case 3:
    { // pincode
        string pincode;
        cout << "enter new pincode\n";
        while (true)
        {
            if (!clsInputValidate::IsDigitsOnly(pincode))
            {
                if (pincode.length() == 4)
                {
                    Client.setPin_Code(pincode);
                    Client.setMode(clsBankClient::enMode::UpdateMode);
                    cout << "done update phone number\n";
                    Client.Print();
                    break;
                }
                else
                    cin >> pincode;
            }

            break;
        }
        // now call save method
        return;
    }
    case 0:
    {
        return;
        break;
    }
    default:
    {
        cout << "invalid number\n";
        break;
    }
    }

    if (Client.save() == clsBankClient::enSuccessSave)
        cout << "Client changes saved successfully.\n";
}
void showUpdateMenu()
{
    cout << "-----------choose what update-----------\n";
    cout << "1)phone number\n";
    cout << "2) Email Address\n";
    cout << "3) Pin Code\n";
    cout << "-----------------------------------\n";
}
void UpdateClient()
{

    clsBankClient Client = Login();
    if (Client.IsEmpty())
        return;
    Client.Print();
    showUpdateMenu();
    ChoiceUpdateMenu(Client);
}
void ReadAddNewClientInfo(clsBankClient &Client)
{
    Client.setFirstName(clsInputValidate::ReadName("enter first name: "));
    Client.setLastName(clsInputValidate::ReadName("enter first name: "));
    Client.setPhoneNumber(clsInputValidate::ReadPhoneNumber("enter phone number: "));
    Client.setEmail(clsInputValidate::ReadEmail("enter email: "));
    Client.setPin_Code(clsInputValidate::ReadStringOfKind("enter Pin Code: ", clsString::enCharKind::LetterOrDigit, "enter valid pin code (letter only)\n"));
    Client.setAccout_Balance(clsInputValidate::ReadDblNumberBetween(0, 10000));
}
void AddNewClient()
{
    cout << "enter account number\n";
    string accountnumber = "";
    getline(cin >> ws, accountnumber);
    short temp = 3;
    while (clsBankClient::IsClientExist(accountnumber) && temp != 0)
    {
        cout << "Client already Exit \n enter another account number\n";
        getline(cin >> ws, accountnumber);
        temp--;
    }
    if (temp == 0)
    {
        cout << "return\n";
        return;
    }
    else // add new Client wiht account number = account number entered
    {
        clsBankClient Client = clsBankClient::GetAddNewClientObject(accountnumber);
        ReadAddNewClientInfo(Client);
        clsBankClient::enSave SaveResult = Client.save();
        switch (SaveResult)
        {
        case clsBankClient::enSave::enSuccessSave:
        {
            cout << "\nAccount Addeded Successfully :-)\n";
            Client.Print();
            break;
        }
        case clsBankClient::enSave::enFailedEmptyObject:
        {
            cout << "\nError account was not saved because it's Empty";
            break;
        }
        case clsBankClient::enSave::enFaildAccountNumberExists:
        {
            cout << "\nError account was not saved because account number is used!\n";
            break;
        }
        default:
        {
            cout << "error \n can't save \n";
            break;
        }
        }
    }
}
void deleteClient()
{

    string accountNumber = clsInputValidate::ReadValidString("enter AcontNumber\n", clsInputValidate::IsAlphaNumeric, "enter Valid Acocount Number");
    if (!clsBankClient::IsClientExist(accountNumber))
    {
        cout << "Client doesn't exist.\n";
        return;
    }
    else
    {
        clsBankClient Client = clsBankClient::Find_Client(accountNumber);
        Client.Print();
        bool choose = false;
        if (!clsInputValidate::TryReadYesNo("Are you sure you want to delete this client? (y/n)\n", choose, 3))
        {
            cout << "Deletion cancelled: no valid confirmation was entered.\n";
            return;
        }

        if (choose)
        {
            if (Client.Delete_Client())
            {
                cout << "Client deleted successfully.\n";
            }
            else
                cout << "Error: client was not deleted.\n";
        }
        else
            cout << "Deletion cancelled.\n";
    }
}
void PrintClientRecordLine(clsBankClient Client)
{

    cout << "| " << setw(15) << left << Client.getAccount_Number();
    cout << "| " << setw(25) << left << Client.getFullName();
    cout << "| " << setw(12) << left << Client.getPhoneNumber();
    cout << "| " << setw(20) << left << Client.getEmail();
    cout << "| " << setw(10) << left << Client.getPin_Code();
    cout << "| " << setw(7) << left << Client.getAccout_Balance() << endl;
}
void ShowClientList()
{
    vector<clsBankClient> vClient = clsBankClient::GetClientsList();
    cout << "\n\t\t\t\t\tClient List (" << vClient.size() << ") Client(s).";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n";
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(25) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(20) << "Email";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(7) << "Balance";
    cout << endl;
    cout << "_______________________________________________________";
    cout << "_________________________________________\n"
         << endl;
    if (vClient.size() == 0)
        cout << "\t\t\t\tNo Clients Available In the System!";
    else
        for (clsBankClient &s : vClient)
            PrintClientRecordLine(s);
    vClient.clear();
}
void ShowTotalBalances()
{
    vector<clsBankClient> vClient = clsBankClient::GetClientsList();
    if (vClient.size() == 0)
        cout << "no client's to show total balances\n";
    cout << "\n\t\t\t\t Total Balances List (" << vClient.size() << ") Client(s).";
    cout << "\n__________________________________________________________\n";
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(25) << "Client Name";
    cout << "| " << left << setw(7) << "Balance";
    cout << "\n__________________________________________________________\n";
    for (clsBankClient &s : vClient)
    {
        cout << "| " << setw(15) << left << s.getAccount_Number();
        cout << "| " << setw(25) << left << s.getFullName();
        cout << "| " << setw(7) << left << s.getAccout_Balance() << endl;
    }
    double Total = clsBankClient::Total_Balances();
    cout << "Total Balances: " << Total << endl;
    cout << clsString::ConvertNumToText(Total);
}
int main()
{
    ShowTotalBalances();
    return 0;
}
