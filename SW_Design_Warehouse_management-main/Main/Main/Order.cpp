#include "Order.h"
#include <iostream>

using namespace std;

Order::Order() {
    orderNumber = 0;
    status = "Pending";
    assignedEmployeeID = "Unassigned";
}

Order::Order(int orderNum) {
    orderNumber = orderNum;
    status = "Pending";
    assignedEmployeeID = "Unassigned";
}

void Order::addItem(string productID, int quantity) {
    itemsToOrder[productID] += quantity;
}

void Order::assignEmployee(string employeeID) {
    assignedEmployeeID = employeeID;
}

void Order::markAsCompleted() {
    status = "Completed";
}

void Order::displayOrder() {
    cout << "====================================\n";
    cout << "Order #" << orderNumber << " | Status: " << status << "\n";
    cout << "Assigned to: " << assignedEmployeeID << "\n";
    cout << "Items:\n";

    for (auto const& item : itemsToOrder) {
        cout << " - Product ID: " << item.first << " | Quantity: " << item.second << "\n";
    }
    cout << "====================================\n";
}

int Order::getOrderNumber() const {
    return orderNumber;
}

string Order::getStatus() const {
    return status;
}

string Order::getAssignedEmployeeID() const {
    return assignedEmployeeID;
}

map<string, int> Order::getItems() const {
    return itemsToOrder;
}