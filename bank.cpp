#include <iostream>
#include "classes/.h/clsBankClient.h"
#include <fstream>
#include <vector>
#include <iomanip>

using namespace std;

int main()
{
    clsBankClient Client1 = clsBankClient::Find_Client("A101"); // account number = A101
    Client1.Print();
    clsBankClient Client2 = clsBankClient::Find_Client("A101", " 1234"); // account number = A101
    Client2.Print();
    cout << " sadsad";
    return 0;
}