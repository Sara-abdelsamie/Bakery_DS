#ifndef ORDERMANAGER_HPP
#define ORDERMANAGER_HPP
#include "Order.h"
#include "Product.h"
#include "LinkedList.cpp"
#include <string>
#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#include <fstream>
using namespace std;
class OrderManager {
private:
    LinkedList<Order> orders;
    int nextOrderNumber;                    // 3711 -> "O3711"
    string generateOrderID();               // "O" + nextOrderNumber++
    static int readPositiveInt(const string& prompt);   // validated cin input, cancels on 0

public:
    OrderManager();
    bool nextStep(const string &customerID, LinkedList<Product> &products, const string &filename);
    void cancelCart(const string &customerID, LinkedList<Product> &products);
    void buyProduct(const string& customerID, LinkedList<Product>& products, const string& today, const string &filename);
    void returnProduct(const string& customerID, LinkedList<Product>& products);
    void showReceipt(const string& customerID) const;     // checks that customer has orders , then call display bill
    void showReturnableOrders(const string& customerID) const;
    bool hasOrders(const string& customerID) const;
    void displayAllOrders() const;                          // for admin view
    LinkedList<Order>& getOrders() { return orders; }        // added: admin order count needs the list
    void checkout(const string& customerID, LinkedList<Product>& products, const string& filename);
    // for file handling
    bool loadFromFile(const string& filename);   // also sets nextOrderNumber = highest + 1
    bool saveToFile(const string& filename) const;
};
    void displayBill(const LinkedList<Order>& orders, const string& customerID,bool paidStatus);
    bool nextStep(const string& customerID, LinkedList<Product>& products, const string& filename);
    void cancelCart(const string& customerID, LinkedList<Product>& products);

#endif