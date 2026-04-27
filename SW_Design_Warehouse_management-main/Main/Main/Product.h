#pragma once
#include <string>

using namespace std;

class Product {
private:
	string productID;
	string name;
	int quantity; string location;
	double price;

public:

	Product();

	Product(string id, string n, int qty, string loc, double p);

	void displayProduct();
	void reduceStock(int amount);

	string getProductID();

	void setPrice(double p);
	void setQuantity(int q);
	double getPrice() const;
	string getName() const;
	int getQuantity() const;
	string getLocation() const;
};
