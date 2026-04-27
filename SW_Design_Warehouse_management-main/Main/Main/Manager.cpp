#include "Manager.h"
#include <iostream>

using namespace std;

Manager::Manager() : User() {
}

Manager::Manager(string id, string n) : User(id, n) {
}

void Manager::displayMenu() {
    cout << "\n=== Manager Console ===" << endl;
    cout << "Welcome, " << name << " (ID: " << userID << ")" << endl;
    cout << "1. Add/View/Edit Products" << endl;
    cout << "2. Add/View/Edit Employees" << endl;
    cout << "3. Create/Edit Orders" << endl;
    cout << "4. Assign Orders" << endl;
    cout << "5. Generate Reports" << endl;
    cout << "6. Logout" << endl;
    cout << "=======================" << endl;
    cout << "Please select an option: ";
}