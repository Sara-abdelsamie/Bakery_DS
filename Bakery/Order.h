#ifndef ORDER_HPP
#define ORDER_HPP
#include "LinkedList.cpp"
#include "Product.h"
#include "Order.h"
#include <iomanip>
#include <sstream>
using namespace std;
class Order {
private:
    string orderID;       // auto-generated: O3711, O3712, ...
    string customerID;
    string productID;
    string productName;
    double unitPrice;
    int    quantity;
    int    returnedQty;
    string orderDate;     // "YYYY-MM-DD"
    bool paid=false;

public:
    Order();
    Order(const string& orderID, const string& customerID,
          const string& productID, const string& productName,
          double unitPrice, int quantity, const string& orderDate,
          int returnedQty = 0);

    // ---- required by LinkedList<T> ----
    string getID() const { return orderID; }
    void   display() const;                 // one formatted row

    // ---- getters ----
    string getCustomerID()  const { return customerID; }
    string getProductID()   const { return productID; }
    string getProductName() const { return productName; }
    double getUnitPrice()   const { return unitPrice; }
    int    getQuantity()    const { return quantity; }
    int    getReturnedQty() const { return returnedQty; }
    string getOrderDate()   const { return orderDate; }
    bool isPaid() const { return paid; }
    void setPaid(bool payment) { paid = payment; }
    int    getReturnableQty() const { return quantity - returnedQty; }
    double getTotal()     const {return unitPrice * (quantity - returnedQty);}
    bool addReturn(int qty);
    string toFileLine() const;
    static bool fromFileLine(const string& line, Order& out);  // false if line is malformed
};
#endif
