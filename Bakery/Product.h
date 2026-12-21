#ifndef PRODUCT_H
#define PRODUCT_H

#include "LinkedList.cpp"
#include <iostream>
#include <string>
using namespace std;

class Product {
private:
    string id;
    string name;
    double price;
    int stock;
    string productionDate;
 
public:
    Product();
    Product(string ID, string NAME, double PRICE, int STOCK, string DATE);
 

    string getID() const;
    string getName() const;
    double getPrice() const;
    int getStock() const;
    string getProductionDate() const;
 

    void setName(string n);
    void setPrice(double p);
    void setStock(int s);
    void setProductionDate(string d);
 
    void display() const;
    bool sell(int qty);
    void returnStock(int qty);
};
 

void addDefaultProducts(LinkedList<Product>& list, string date);
bool isValidDate(const string& d);
string generateProductID(const LinkedList<Product>& list);
bool addProduct(LinkedList<Product>& list, string name, double price, int stock, string date);
bool adjustProduct(LinkedList<Product>& list, string id, double price, int stock, string date);
void displayAvailableProducts(const LinkedList<Product>& list);
void clearProducts(LinkedList<Product>& list);
void saveProducts(const LinkedList<Product>& list, const string& filename);
void loadProducts(LinkedList<Product>& list, const string& filename);
#endif