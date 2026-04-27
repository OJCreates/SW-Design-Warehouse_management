#include "WarehouseSystem.h"
#include <fstream>
#include <sstream>

using namespace std;

WarehouseSystem::WarehouseSystem() {
    Manager admin("M-001", "OJ");
    managers.push_back(admin);
}

void WarehouseSystem::loadData() {
    ifstream inFile("employees.csv");
    string line;
    if (inFile.is_open()) {
        while (getline(inFile, line)) {
            stringstream ss(line);
            string id, name;
            getline(ss, id, ',');
            getline(ss, name, ',');
            Employee loadedEmployee(id, name);
            employees.push_back(loadedEmployee);
        }
        inFile.close();
        cout << "Data loaded successfully!" << endl;
    }
    else {
        cout << "No existing data file found. Starting fresh." << endl;
    }

    ifstream inProducts("products.csv");
    string prodLine;

    if (inProducts.is_open()) {

        getline(inProducts, prodLine);

        while (getline(inProducts, prodLine)) {
            if (prodLine.empty() || prodLine.length() < 5) continue;

            stringstream ss(prodLine);
            string id, name, loc, qtyStr, priceStr;

            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, qtyStr, ',');
            getline(ss, loc, ',');
            getline(ss, priceStr);

            try {
                int qty = stoi(qtyStr);
                float price = stof(priceStr);
                Product loadedProduct(id, name, qty, loc, price);
                inventory[id] = loadedProduct;
            }
            catch (const exception& e) {
                cout << "Skipping invalid product entry: " << name << " (Error: " << e.what() << ")\n";
            }
        }
        inProducts.close();
        cout << "Products loaded successfully!" << endl;
    }
    else {
        cout << "No existing product file found. Starting fresh." << endl;
    }

    ifstream inOrders("orders.csv");
    string ordLine;

    if (inOrders.is_open()) {
        getline(inOrders, ordLine);

        while (getline(inOrders, ordLine)) {
            if (ordLine.empty() || ordLine.length() < 3) continue;

            stringstream ss(ordLine);
            string orderNumStr, status, empID, itemsStr;

            getline(ss, orderNumStr, ',');
            getline(ss, status, ',');
            getline(ss, empID, ',');
            getline(ss, itemsStr, ',');

            try {
                int orderNum = stoi(orderNumStr);
                Order loadedOrder(orderNum);
                loadedOrder.assignEmployee(empID);

                if (status == "Completed") {
                    loadedOrder.markAsCompleted();
                }

                if (!itemsStr.empty()) {
                    stringstream itemSS(itemsStr);
                    string singleItem;

                    while (getline(itemSS, singleItem, ';')) {
                        if (singleItem.empty()) continue;

                        size_t colonPos = singleItem.find(':');
                        if (colonPos != string::npos) {
                            string pID = singleItem.substr(0, colonPos);
                            int pQty = stoi(singleItem.substr(colonPos + 1));
                            loadedOrder.addItem(pID, pQty);
                        }
                    }
                }
                orders[orderNum] = loadedOrder;
            }
            catch (...) {
                cout << "Skipping corrupted order line." << endl;
            }
        }
        inOrders.close();
        cout << "Orders loaded successfully!" << endl;
    }
    else {
        cout << "No existing orders file found. Starting fresh." << endl;
    }
}

void WarehouseSystem::saveData() {
    ofstream outFile("employees.csv");
    if (outFile.is_open()) {
        for (Employee& e : employees) {
            outFile << e.getUserID() << "," << e.getName() << "\n";
        }
        outFile.close();
        cout << "Data saved successfully to employees.csv" << endl;
    }
    else {
        cout << "Error: Could not open file for saving." << endl;
    }

    ofstream outProducts("products.csv");
    if (outProducts.is_open()) {

        outProducts << "ID,Name,Quantity,Location,Price\n";

        for (auto& item : inventory) {
            outProducts << item.first << ","
                << item.second.getName() << ","
                << item.second.getQuantity() << ","
                << item.second.getLocation() << ","
                << item.second.getPrice() << "\n";
        }
        outProducts.close();
        cout << "Data saved successfully to products.csv" << endl;
    }
    else {
        cout << "Error: Could not open products.csv for saving." << endl;
    }

    ofstream outOrders("orders.csv");
    if (outOrders.is_open()) {
        outOrders << "OrderNumber,Status,AssignedEmployee,Items\n";

        for (auto& pair : orders) {
            outOrders << pair.first << ","
                << pair.second.getStatus() << ","
                << pair.second.getAssignedEmployeeID() << ",";

            map<string, int> items = pair.second.getItems();
            for (auto& item : items) {
                outOrders << item.first << ":" << item.second << ";";
            }
            outOrders << "\n";
        }
        outOrders.close();
        cout << "Data saved successfully to orders.csv" << endl;
    }
    else {
        cout << "Error: Could not open orders.csv for saving." << endl;
    }
}



void WarehouseSystem::run() {
    loadData();

    bool isRunning = true;

    while (isRunning) {
        string inputID;
        cout << "\n--- WAREHOUSE LOGIN ---" << endl;
        cout << "Enter your ID (or type 'quit' to shut down):";
        cin >> inputID;

        if (inputID == "quit") {
            cout << "Shutting down system..." << endl;
            isRunning = false;
            continue;
        }

        bool userFound = false;

        for (Manager& m : managers) {
            if (m.getUserID() == inputID) {
                userFound = true;
                bool loggedIn = true;

                while (loggedIn) {
                    m.displayMenu();
                    int choice;
                    cin >> choice;

                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Please enter a valid number." << endl;
                        continue;
                    }

                    if (choice == 1) {
                        int subChoice;
                        cout << "1. Add a Product\n2. View all Products\n3. Edit Product\nChoice: ";
                        cin >> subChoice;

                        if (subChoice == 1) {
                            addProduct();
                        }
                        else if (subChoice == 2) {
                            viewProducts();
                        }
                        else if (subChoice == 3) {
                            editProduct();
                        }
                        else {
                            cout << "Invalid choice." << endl;
                        }
                    }
                    else if (choice == 2) {
                        int subChoice;
                        cout << "1. Add an Employee\n2. View all employees\nChoice: ";
                        cin >> subChoice;

                        if (subChoice == 1) {
                            addEmployee();
                        }
                        else if (subChoice == 2) {
                            viewEmployees();
                        }
                        else {
                            cout << "Invalid choice." << endl;
                        }
                    }
                    else if (choice == 3) {
                        createOrder();
                    }
                    else if (choice == 4) {
                        assignOrder();
                    }
                    else if (choice == 5) {
                        generateReport();
                    }
                    else if (choice == 6) {
                        cout << "Logging out " << m.getName() << "..." << endl;
                        loggedIn = false;
                    }
                    else {
                        cout << "Please select a valid choice." << endl;
                    }
                }
                break;
            }
        }

        if (!userFound) {
            for (Employee& e : employees) {
                if (e.getUserID() == inputID) {
                    userFound = true;
                    bool loggedIn = true;

                    while (loggedIn) {
                        e.displayMenu();
                        int choice;
                        cin >> choice;

                        if (cin.fail()) {
                            cin.clear();
                            cin.ignore(1000, '\n');
                            cout << "Please enter a valid number!" << endl;
                            continue;
                        }

                        if (choice == 1) {
                            viewMyOrders(e.getUserID());
                        }
                        else if (choice == 2) {
                            findProduct();
                        }
                        else if (choice == 3) {
                            completeOrder(e.getUserID());
                        }
                        else if (choice == 4) {
                            generateEmployeeReport(e.getUserID());
                        }
                        else if (choice == 5) {
                            cout << "Logging out " << e.getName() << "..." << endl;
                            loggedIn = false;
                        }
                        else {
                            cout << "Please seclect a valid choice." << endl;
                        }
                    }
                    break;
                }
            }

            if (!userFound && inputID != "quit") {
                cout << "Error: User ID not found. please try again." << endl;
            }
        }

    }
    saveData();
}

void WarehouseSystem::addProduct() {
    string id, name, loc;
    int qty;
    double price;

    cout << "\n--- Add New Product ---" << endl;
    cout << "Enter Product ID: ";
    cin >> id;

    if (inventory.find(id) != inventory.end()) {
        cout << "Error: A product with this ID already exists!" << endl;
        return;
    }

    cout << "Enter Product Name: ";
    cin.ignore();
    getline(cin, name);

    cout << "Enter Quantity: ";
    while (!(cin >> qty) || qty < 0) {
        cout << "Error: Quantity cannot be negative or invalid. Enter a valid Quantity: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    cout << "Enter Storage Location: ";
    cin.ignore();
    getline(cin, loc);

    cout << "Enter Price: ";
    while (!(cin >> price) || price < 0.0) {
        cout << "Error: Price cannot be negative or invalid. Enter a valid Price: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    Product newProduct(id, name, qty, loc, price);
    inventory[id] = newProduct;

    cout << "Success: " << name << " added to inventory!" << endl;
}

void WarehouseSystem::viewProducts() {
    cout << "\n--- Current Inventory ---" << endl;

    if (inventory.empty()) {
        cout << "The warehouse is completely empty." << endl;
        return;
    }

    for (auto& item : inventory) {
        item.second.displayProduct();
    }
}
    void WarehouseSystem::editProduct() {
        string id;
        cout << "\n--- Edit Product ---" << endl;
        cout << "Enter the Product ID you want to edit: ";
        cin >> id;

        auto it = inventory.find(id);

        if (it == inventory.end()) {
            cout << "Error: Product ID not found!" << endl;
            return;
        }

        int newQty;
        float newPrice;

        cout << "Product found! Current Price is: " << it->second.getPrice() << endl;

        cout << "Enter the new Price: ";
        while (!(cin >> newPrice) || newPrice < 0.0) {
            cout << "Error: Price cannot be negative or invalid. Enter a valid Price: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }
        it->second.setPrice(newPrice);


        cout << "Enter the new Quantity: ";
        while (!(cin >> newQty) || newQty < 0) {
            cout << "Error: Quantity cannot be negative or invalid. Enter a valid Quantity: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }
        it->second.setQuantity(newQty);

        cout << "Success: Product updated!" << endl;
    }
    void WarehouseSystem::viewMyOrders(string employeeID) {
        cout << "\n--- My Assigned Orders ---" << endl;
        bool found = false;

        for (auto& pair : orders) {
            if (pair.second.getAssignedEmployeeID() == employeeID) {
                pair.second.displayOrder();
                found = true;
            }
        }

        if (!found) {
            cout << "You have no assigned orders right now." << endl;
        }
    }

    void WarehouseSystem::createOrder() {
        cout << "\n--- Create New Order ---" << endl;
        int orderNum;
        cout << "Enter new Order Number: ";
        cin >> orderNum;

        if (orders.find(orderNum) != orders.end()) {
            cout << "Error: Order #" << orderNum << " already exists!" << endl;
            return;
        }

        Order newOrder(orderNum);

        bool addingItems = true;
        while (addingItems) {
            string prodID;
            int qty;

            cout << "Enter Product ID to add (or type 'done' to stop): ";
            cin >> prodID;

            if (prodID == "done") {
                break;
            }

            if (inventory.find(prodID) == inventory.end()) {
                cout << "Error: Product ID not found in inventory!" << endl;
                continue;
            }

            cout << "Enter Quantity: ";
            while (!(cin >> qty) || qty <= 0) {
                cout << "Error: Quantity must be a positive number. Enter a valid Quantity: ";
                cin.clear();
                cin.ignore(1000, '\n');
            }

            int availableStock = inventory[prodID].getQuantity();
            if (qty > availableStock) {
                cout << "Error: Insufficient stock! We only have " << availableStock << " units of [" << prodID << "] available." << endl;
                cout << "Item was not added. Please try again with a valid amount." << endl;
                continue;
            }

            newOrder.addItem(prodID, qty);
            cout << "Added " << qty << "x " << prodID << " to the order." << endl;
        }

        string empID;
        cout << "Enter Employee ID to assign this order to (e.g., E-001): ";
        cin >> empID;
        newOrder.assignEmployee(empID);

        orders[orderNum] = newOrder;

        cout << "Success: Order #" << orderNum << " created and assigned to " << empID << "!" << endl;
    }

    void WarehouseSystem::completeOrder(string employeeID) {
        int orderNum;
        cout << "\n--- Complete an Order ---" << endl;
        cout << "Enter the Order Number you want to complete: ";
        cin >> orderNum;

        auto it = orders.find(orderNum);
        if (it == orders.end()) {
            cout << "Error: Order #" << orderNum << " not found!" << endl;
            return;
        }

        if (it->second.getAssignedEmployeeID() != employeeID) {
            cout << "Error: You can only complete orders assigned to YOU!" << endl;
            return;
        }

        if (it->second.getStatus() == "Completed") {
            cout << "This order is already completed!" << endl;
            return;
        }

        map<string, int> items = it->second.getItems();

        for (auto const& item : items) {
            string productID = item.first;
            int orderQty = item.second;

            auto prodIt = inventory.find(productID);

            if (prodIt != inventory.end()) {
                int currentQty = prodIt->second.getQuantity();

                if (currentQty >= orderQty) {
                    prodIt->second.setQuantity(currentQty - orderQty);
                    cout << "Deducted " << orderQty << "x [" << productID << "]. Remaining stock: " << (currentQty - orderQty) << endl;
                }
                else {
                    cout << "Warning: Not enough stock for [" << productID << "]. Emptying shelf to 0." << endl;
                    prodIt->second.setQuantity(0);
                }
            }
            else {
                cout << "Error: Product [" << productID << "] no longer exists in inventory!" << endl;
            }
        }

        it->second.markAsCompleted();
        cout << "\nSuccess: Order #" << orderNum << " is now completed!" << endl;
    }

    void WarehouseSystem::addEmployee() {
        string id, name;

        cout << "\n--- Add New Employee ---" << endl;
        cout << "Enter Employee ID (e.g., E-002): ";
        cin >> id;

        for (Employee& e : employees) {
            if (e.getUserID() == id) {
                cout << "Error: An employee with the ID " << id << " already exists!" << endl;
                return;
            }
        }

        cout << "Enter Employee Name: ";
        cin.ignore();
        getline(cin, name);

        Employee newEmployee(id, name);
        employees.push_back(newEmployee);

        cout << "Success: Employee " << name << " has been hired!" << endl;
    }

    void WarehouseSystem::viewEmployees() {
        cout << "\n--- Employee Roster ---" << endl;

        if (employees.empty()) {
            cout << "There are no employees in the system." << endl;
            return;
        }

        for (Employee& e : employees) {
            cout << "ID: " << e.getUserID() << " | Name: " << e.getName() << endl;
        }
        cout << "-----------------------" << endl;
    }

    void WarehouseSystem::assignOrder() {
        cout << "\n--- Assign Order ---" << endl;
        int orderNum;
        cout << "Enter the Order Number you want to assign: ";
        cin >> orderNum;

        auto it = orders.find(orderNum);
        if (it == orders.end()) {
            cout << "Error: Order #" << orderNum << " not found!" << endl;
            return;
        }

        string empID;
        cout << "Enter the Employee ID to assign this order to (e.g., E-001): ";
        cin >> empID;

        bool empExists = false;
        for (Employee& e : employees) {
            if (e.getUserID() == empID) {
                empExists = true;
                break;
            }
        }

        if (!empExists) {
            cout << "Error: Employee " << empID << " does not exist in the system!" << endl;
            return;
        }

        it->second.assignEmployee(empID);
        cout << "Success: Order #" << orderNum << " has been successfully assigned to " << empID << "!" << endl;
    }

    void WarehouseSystem::findProduct() {
        string id;
        cout << "\n--- Find a Product ---" << endl;
        cout << "Enter the Product ID to search for : ";
        cin >> id;

        auto it = inventory.find(id);

        if (it != inventory.end()) {
            cout << "\nProduct Found!" << endl;
            it->second.displayProduct();
        }
        else {
            cout << "Error: Product ID '" << id << "' not found in the warehouse." << endl;
        }
    }

    void WarehouseSystem::generateReport() {
        cout << "\n--------------------------------------" << endl;
        cout << "       WAREHOUSE SYSTEM REPORT          " << endl;
        cout << "----------------------------------------" << endl;

        int totalItems = 0;
        double totalValue = 0.0;
        int outOfStockCount = 0;

        for (auto const& pair : inventory) {
            int qty = pair.second.getQuantity();
            totalItems += qty;
            totalValue += (qty * pair.second.getPrice());

            if (qty == 0) {
                outOfStockCount++;
            }
        }

        cout << "\n--- INVENTORY SUMMARY ---" << endl;
        cout << "Total Unique Products: " << inventory.size() << endl;
        cout << "Total Items in Stock:  " << totalItems << endl;
        cout << "Total Warehouse Value: $" << totalValue << endl;

        if (outOfStockCount > 0) {
            cout << ">> ALERT: " << outOfStockCount << " product(s) are currently OUT OF STOCK! <<" << endl;
        }

        int pendingCount = 0;
        int completedCount = 0;

        for (auto const& pair : orders) {
            if (pair.second.getStatus() == "Completed") {
                completedCount++;
            }
            else {
                pendingCount++;
            }
        }

        cout << "\n--- ORDER SUMMARY ---" << endl;
        cout << "Total Lifetime Orders: " << orders.size() << endl;
        cout << "Completed Orders:      " << completedCount << endl;
        cout << "Pending Orders:        " << pendingCount << endl;

        cout << "========================================\n" << endl;

        ofstream outFile("manager_report.csv");
        if (outFile.is_open()) {
            outFile << "Warehouse System Report\n";
            outFile << "Metric,Value\n";
            outFile << "Total Unique Products," << inventory.size() << "\n";
            outFile << "Total Items in Stock," << totalItems << "\n";
            outFile << "Total Warehouse Value," << totalValue << "\n";
            outFile << "Completed Orders," << completedCount << "\n";
            outFile << "Pending Orders," << pendingCount << "\n";
            outFile.close();
            cout << "[SUCCESS] Report successfully exported to 'manager_report.csv'!" << endl;
        }
        else {
            cout << "[ERROR] Could not generate CSV file." << endl;
        }
    }

    void WarehouseSystem::generateEmployeeReport(string employeeID) {
        cout << "\n--------------------------------------" << endl;
        cout << "         MY PERFORMANCE REPORT          " << endl;
        cout << "----------------------------------------" << endl;

        int totalAssigned = 0;
        int completedCount = 0;
        int pendingCount = 0;

        for (auto& pair : orders) {
            if (pair.second.getAssignedEmployeeID() == employeeID) {
                totalAssigned++;

                if (pair.second.getStatus() == "Completed") {
                    completedCount++;
                }
                else {
                    pendingCount++;
                }
            }
        }

        cout << "Employee ID:           " << employeeID << endl;
        cout << "Total Assigned Orders: " << totalAssigned << endl;
        cout << "Completed Orders:      " << completedCount << endl;
        cout << "Pending Orders:        " << pendingCount << endl;

        double completionRate = 0.0;
        if (totalAssigned > 0) {
            completionRate = ((double)completedCount / totalAssigned) * 100.0;
            cout << "Completion Rate:       " << completionRate << "%" << endl;
        }
        else {
            cout << "Completion Rate:       N/A (No orders assigned)" << endl;
        }

        cout << "========================================\n" << endl;

        ofstream outFile("employee_" + employeeID + "_report.csv");
        if (outFile.is_open()) {
            outFile << "Employee Performance Report\n";
            outFile << "Metric,Value\n";
            outFile << "Employee ID," << employeeID << "\n";
            outFile << "Total Assigned Orders," << totalAssigned << "\n";
            outFile << "Completed Orders," << completedCount << "\n";
            outFile << "Pending Orders," << pendingCount << "\n";
            outFile << "Completion Rate," << completionRate << "%\n";
            outFile.close();
            cout << "[SUCCESS] Personal report exported to 'employee_" << employeeID << "_report.csv'!" << endl;
        }
        else {
            cout << "[ERROR] Could not generate CSV file." << endl;
        }
    }