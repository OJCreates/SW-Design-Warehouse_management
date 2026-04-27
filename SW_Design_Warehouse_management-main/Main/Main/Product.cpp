#include "Product.h"
#include <iostream>

using namespace std;

Product::Product() {
    productID = "";
    name = "";
    quantity = 0;
    location = "";
    price = 0.0;
}

Product::Product(string id, string n, int qty, string loc, double p) {
    productID = id;
    name = n;
    quantity = qty;
    location = loc;
    price = p;
}

void Product::displayProduct() {
    cout << "ID: " << productID << " | Name: " << name
        << " | Qty: " << quantity << " | Location: " << location << endl;
}

void Product::reduceStock(int amount) {
    if (quantity >= amount) {
        quantity -= amount;
    }
    else {
        cout << "Not enough stock!" << endl;
    }
}

string Product::getProductID() {
    return productID;
}

void Product::setPrice(double p) {
    price = p; 
}
void Product::setQuantity(int q) {
    quantity = q; 
}
double Product::getPrice() const {
    return price; 
}
string Product::getName() const {
    return name; 
}
int Product::getQuantity() const {
    return quantity; 
}
string Product::getLocation() const {
    return location; 
}