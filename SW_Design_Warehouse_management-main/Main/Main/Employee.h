#pragma once
#include "User.h"
#include <string>
#include <iostream>

using namespace std;

class Employee : public User {
    public:
    Employee();
    Employee(string id, string n);

    void displayMenu();
};
