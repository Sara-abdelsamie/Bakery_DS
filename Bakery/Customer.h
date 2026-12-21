#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "LinkedList.cpp"
#include "Product.h"
#include "OrdersManager.hpp"
#include <iostream>
#include <string>
using namespace std;

class Customer {
private:
    string id;
    string name;
    string username;
    string password;

public:
    Customer();
    Customer(string ID, string NAME, string USER, string PASS);


    string getID() const;
    string getName() const;
    string getUsername() const;
    string getPassword() const;

    void setName(string n);
    void setPassword(string p);

    void display() const;
};

void loadCustomers(LinkedList<Customer>& customers, string filename);
void saveCustomers(LinkedList<Customer>& customers, string filename);

void registerCustomer(LinkedList<Customer>& customers, string filename);
Customer* signInCustomer(LinkedList<Customer>& customers);

void customerMenu(Customer* customer, LinkedList<Customer>& customers,
                  LinkedList<Product>& products, OrderManager& om, const string& today);

#endif
