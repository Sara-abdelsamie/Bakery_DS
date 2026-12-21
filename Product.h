#ifndef PRODUCT_H
#define PRODUCT_H

#include "LinkedList.cpp"   // team linked list (change the name if your file differs)
#include <iostream>
#include <string>
using namespace std;
 
// ---------------- Product class: one object = one product batch ----------------
class Product {
private:
    string id;             // unique ID like P2801 (generated automatically)
    string name;           // e.g. "Bread loaf"
    double price;          // unit price in EGP
    int stock;             // quantity available today
    string productionDate; // Feature 1: production date of the batch (YYYY-MM-DD)
 
public:
    Product();             // needed because LinkedList does "new Node"
    Product(string ID, string NAME, double PRICE, int STOCK, string DATE);
 
    // Getters (getID is required by LinkedList)
    string getID() const;
    string getName() const;
    double getPrice() const;
    int getStock() const;
    string getProductionDate() const;
 
    // Setters (used when the admin adjusts a product)
    void setName(string n);
    void setPrice(double p);
    void setStock(int s);
    void setProductionDate(string d);
 
    void display() const;       // required by LinkedList::displayAll
    bool sell(int qty);         // Feature 2: refuses sale if qty > stock
    void returnStock(int qty);  // puts returned items back in stock
};
 
// ---------------- Helper functions that work on LinkedList<Product> ----------------
void addDefaultProducts(LinkedList<Product>& list, string date);
bool isValidDate(const string& d);                              // checks YYYY-MM-DD
string generateProductID(const LinkedList<Product>& list);      // next free ID (P2801, P2802, ...)
bool addProduct(LinkedList<Product>& list, string name, double price, int stock, string date);
bool adjustProduct(LinkedList<Product>& list, string id, double price, int stock, string date);
void displayAvailableProducts(const LinkedList<Product>& list); // only stock > 0
void clearProducts(LinkedList<Product>& list);   // deletes every product from the list
void saveProducts(const LinkedList<Product>& list, const string& filename);
void loadProducts(LinkedList<Product>& list, const string& filename);
// Search / delete / display all are already in LinkedList:
//   list.searchById(id), list.deleteById(id), list.displayAll()
 
#endif