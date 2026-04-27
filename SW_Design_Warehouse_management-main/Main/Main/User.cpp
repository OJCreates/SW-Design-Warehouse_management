#include "User.h"

using namespace std;


User::User() : userID(""), name("") {
}

User::User(string id, string n) : userID(id), name(n) {
}

string User::getUserID() const {
    return userID;
}

string User::getName() const {
    return name;
}