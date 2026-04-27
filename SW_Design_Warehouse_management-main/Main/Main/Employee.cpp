#include "Employee.h"
#include <iostream>

using namespace std;

Employee::Employee() : User() {
}

Employee::Employee(string id, string n) : User(id, n) {
}

void Employee::displayMenu() {
    cout << "\n=== Employee Console ===" << endl;
    cout << "Welcome, " << name << " (ID: " << userID << ")" << endl;
    cout << "1. View Assigned Orders" << endl;
    cout << "2. Find a Product" << endl;
    cout << "3. Complete an Order" << endl;
    cout << "4. Generate Reports" << endl;
    cout << "5. Logout" << endl;
    cout << "========================" << endl;
    cout << "Please select an option: ";
}