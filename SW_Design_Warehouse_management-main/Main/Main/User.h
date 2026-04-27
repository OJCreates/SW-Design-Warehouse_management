#pragma once
#include <string>

using namespace std;

class User {
protected:
    string userID;
    string name;

public:

    User();

    User(string id, string n);

    string getUserID() const;
    string getName() const;

    virtual void displayMenu() = 0;
};
