#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include "Product.h"
#include "Order.h"
#include "Manager.h"
#include "Employee.h"

using namespace std;

class WarehouseSystem {
private:
    map<string, Product> inventory;
    map<int, Order> orders;
    vector<Manager> managers;
    vector<Employee> employees;

public:
    WarehouseSystem();

    void loadData();
    void saveData();

    void run();

    void addProduct();
    void viewProducts();
    void editProduct(); 
    void findProduct();

    void createOrder();
    void assignOrder();
    void viewMyOrders(string employeeID);
    void completeOrder(string employeeID);

    void addEmployee();
    void viewEmployees();

    void generateReport();
    void generateEmployeeReport(string employeeID);

};