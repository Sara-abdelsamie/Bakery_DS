#include "Order.h"
 Order::Order():
     orderID (""),
     customerID (""),
     productID  (""),
     productName  (""),
     quantity  (0),
     unitPrice (0.0),
     returnedQty (0),
     orderDate ("") {}

Order::Order (const string& orderID, const string& customerID,
    const string& productID,const string& productName ,
     double unitPrice ,int quantity,const string& orderDate, int returnedQty):
     orderID (orderID),
     customerID (customerID),
     productID (productID),
     productName(productName),
     quantity (quantity),
     unitPrice (unitPrice),
     returnedQty(returnedQty),
     orderDate (orderDate){}

void Order :: display() const {
     cout << left
         << setw(8)  << orderID
         << setw(12) << orderDate
         << setw(16) << productName
         << right
         << setw(5)  << quantity
         << setw(6)  << returnedQty
         << setw(9)  << fixed << setprecision(2) << unitPrice
         << setw(10) << getTotal()
         << endl;
 }

bool Order::addReturn(int qty) {
     if (qty <= 0 || qty > getReturnableQty()) {      // invalid quantity, less than or zero , or more than purchased
         cout << "Invalid quantity to return\n";
         return false;
     }
     returnedQty += qty;
     return true;
 }

string Order::toFileLine() const {
     ostringstream out;
     out << orderID << '|' << customerID << '|' << productID << '|'
         << productName << '|' << unitPrice << '|' << quantity << '|'
         << returnedQty << '|' << orderDate;
     return out.str();
 }

     bool Order::fromFileLine(const string& line, Order& out) {
         stringstream ss(line);
         string f[8];
         for (int i = 0; i < 8; i++)
             if (!getline(ss, f[i], '|')) return false;
         if (!f[7].empty() && f[7].back() == '\r') f[7].pop_back();
         try {
             double price = stod(f[4]);
             int qty = stoi(f[5]);
             int ret = stoi(f[6]);
             if (f[0].empty() || f[1].empty() || f[2].empty()) return false;
             if (price < 0 || qty <= 0 || ret < 0 || ret > qty) return false;
             out = Order(f[0], f[1], f[2], f[3], price, qty, f[7], ret);
         } catch (...) { return false; }                         
         return true;
     }



