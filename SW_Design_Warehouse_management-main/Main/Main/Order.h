#pragma once
#include <string>
#include <map>

using namespace std;

class Order {
private:
    int orderNumber;
    string assignedEmployeeID;
    string status;

    map<string, int> itemsToOrder;

public:
    Order();
    Order(int orderNum);

    void addItem(string productID, int quantity);
    void assignEmployee(string employeeID);
    void markAsCompleted();
    void displayOrder();

    int getOrderNumber() const;
    string getStatus() const;
    string getAssignedEmployeeID() const;
    map<string, int> getItems() const;
};
