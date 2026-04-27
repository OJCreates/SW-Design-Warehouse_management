#pragma once
#include "User.h"
#include <iostream>

using namespace std;

class Manager : public User {
public:

    Manager();
    Manager(string id, string n);

    void displayMenu() override;

};
