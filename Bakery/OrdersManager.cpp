#include "OrdersManager.hpp"
#include <sstream>
using namespace std;
OrderManager::OrderManager() : nextOrderNumber(3711) {}
string OrderManager::generateOrderID() {return "O" + to_string(nextOrderNumber++);}
bool OrderManager::hasOrders(const string& customerID) const { //checks and counts the orders of the customer
    int count = 0;
    orders.forEach([&](const Order& o) {
        if (o.getCustomerID() == customerID && o.isPaid()) count++;
    });
    if (count==0) {cout <<"This id has no orders yet"<< endl; return false;}
    cout <<" This customer has " << count  <<" orders"<<endl;
    return true ;
}

// shows order history of customer
void OrderManager::showReceipt(const string& customerID) const {
    if (!hasOrders(customerID)) {
        return;
    }
    displayBill(orders, customerID,true); }

// generating the bill
void displayBill(const LinkedList<Order>& orders, const string& customerID,bool paidStatus) {
    const string line(66, '=');
    const string dash(66, '-');
    cout << "\n" << line << "\n"
         << "                    BAKERY - CUSTOMER BILL\n"
         << line << "\n"
         << "Customer ID: " << customerID << "\n"
         << dash << "\n"
         << left
         << setw(8)  << "Order"
         << setw(12) << "Date"
         << setw(16) << "Product"
         << right
         << setw(5)  << "Qty"
         << setw(6)  << "Ret"
         << setw(9)  << "Price"
         << setw(10) << "Total"
         << "\n" << dash << "\n";

    double FinalTotal = 0, returnedTotal = 0;
    int itemsBought = 0, itemsReturned = 0;

    orders.forEach([&](const Order& o) {
        if (o.getCustomerID() != customerID || o.isPaid() != paidStatus) return;   // skip other customers
        o.display();
        FinalTotal    += o.getUnitPrice() * o.getQuantity();
        returnedTotal += o.getUnitPrice() * o.getReturnedQty();
        itemsBought   += o.getQuantity();
        itemsReturned += o.getReturnedQty();
    });

    cout << dash << "\n" << fixed << setprecision(2)
         << left << setw(40) << "Items bought:"   << right << setw(26) << itemsBought   << "\n"
         << left << setw(40) << "Items returned:" << right << setw(26) << itemsReturned << "\n"
         << left << setw(40) << "Subtotal (EGP):" << right << setw(26) << FinalTotal    << "\n"
         << left << setw(40) << "Refunded (EGP):" << right << setw(26) << (returnedTotal > 0 ? -returnedTotal : 0.0) << "\n"
         << line << "\n"
         << left << setw(40) << "AMOUNT DUE (EGP):" << right << setw(26) << FinalTotal - returnedTotal << "\n"
         << line << "\n";
}

static string toLowerStr(string s) {   //handeling case sensitive cin
    for (int i = 0; i < (int)s.length(); i++)
        s[i] = tolower(s[i]);
    return s;
}
static void printOrderTableHeader() {
    cout << left
         << setw(8)  << "Order"
         << setw(12) << "Date"
         << setw(16) << "Product"
         << right
         << setw(5)  << "Qty"
         << setw(6)  << "Ret"
         << setw(9)  << "Price"
         << setw(10) << "Total" << "\n"
         << string(66, '-') << "\n";
}

bool OrderManager::nextStep(const string& customerID, LinkedList<Product>& products, const string& filename) {
    while (true) {
        cout << "1) Continue ordering   2) Checkout   3) Exit\nChoice: ";
        int c;
        if (cin >> c && c >= 1 && c <= 3) {
            cin.ignore(10000, '\n');
            if (c == 1) return true;
            if (c == 2) checkout(customerID, products, filename);
            else cancelCart(customerID, products);
            return false;
        }
        cin.clear(); cin.ignore(10000, '\n');
        cout << "Please enter 1, 2 or 3.\n";
    }
}

//cancels cart and returns stock if it goes unpaid
void OrderManager::cancelCart(const string& customerID, LinkedList<Product>& products) {
    bool removed = false;
    while (true) {
        Order* u = nullptr;
        orders.forEach([&](Order& o) { if (!u && o.getCustomerID() == customerID && !o.isPaid()) u = &o; });
        if (u == nullptr) break;
        Product* p = products.searchById(u->getProductID());
        if (p != nullptr) p->returnStock(u->getQuantity());
        orders.deleteById(u->getID());
        removed = true;
    }
    if (removed){ cout << "Cart cancelled.\n";return ;}

}

void OrderManager::buyProduct(const string& customerID, LinkedList<Product>& products, const string& today,const string& filename) {
    while (true) {
        int how;
        cout << "Search by: 1) Name   2) ID\nChoice: ";
        if (!(cin >> how) || (how != 1 && how != 2)) {
            cin.clear(); cin.ignore(10000, '\n');
            cout << "Please enter 1 or 2.\n";
            continue;
        }
        cin.ignore(10000, '\n');

        string input;
        cout << (how == 1 ? "Enter product name: " : "Enter product ID: ");
        getline(cin >> ws, input);

        Product* p = nullptr;
        if (how == 1) {
            string wanted = toLowerStr(input);
            products.forEach([&](Product& x) {
                if (toLowerStr(x.getName()) == wanted) p = &x;
            });
        } else {
            for (int i = 0; i < (int)input.length(); i++)
                input[i] = toupper(input[i]);           // "p2801" -> "P2801"
            p = products.searchById(input);
        }
        if (p == nullptr) {
            cout << "Product not found.\n";
            if (nextStep(customerID, products, filename)) continue; return;
        }
        int avb = p->getStock();
        if (avb <= 0) {
            cout << "Sorry!" << p->getName() << " is not available today.\n";
            if (nextStep(customerID, products, filename)) continue; return;
        }
        cout << p->getName() << ": " << avb << " available, " << p->getPrice() << " EGP each.\n";

        int qty;
        while (true) {
            qty = readPositiveInt("Enter quantity (0 to cancel): ");
            if (qty == 0 || qty <= avb) break;
            cout << "Sorry, only " << avb << " left in stock. Please enter another value.\n";
        }
        if (qty == 0) { if (nextStep(customerID, products, filename)) continue; return; }
            cin.ignore(10000, '\n');
            if (qty > avb) {
                cout << "Sorry, only " << avb << " left in stock.\n";
                if (nextStep(customerID, products, filename)) continue; return;
            }

        if (!p->sell(qty)) { cout << "Stock update failed.\n"; return; }
        Order o(generateOrderID(), customerID, p->getID(), p->getName(), p->getPrice(), qty, today);
        orders.insertAtEnd(o);
        cout << fixed << setprecision(2)
             << "Purchase successful! Order " << o.getID() << ": " << qty << " x "
             << p->getName() << " = " << o.getTotal() << " EGP\n";
if (nextStep(customerID, products, filename)) continue; return;    }
}


void OrderManager::returnProduct(const string& customerID,LinkedList<Product>& products) {
    int totalReturnable = 0;
    orders.forEach([&](const Order& o) {
        if (o.getCustomerID() == customerID && o.isPaid()) totalReturnable += o.getReturnableQty();
    });
    if (totalReturnable == 0) {
        cout << "You have no items that can be returned.\n";
        return;
    }
    showReturnableOrders(customerID);
    string orderID;
    cout << "Enter order ID: ";
    cin >> orderID;
    cin.ignore(10000, '\n');

    Order* o = orders.searchById(orderID);
    if (o == nullptr || o->getCustomerID() != customerID || !o->isPaid()) {   // must be same customer's order
        cout << "Order " << orderID << " not found in your orders.\n";
        return;
    }
    if (o->getReturnableQty() == 0) {
        cout << "All items of this order were already returned.\n";
        return;
    }

    Product* p = products.searchById(o->getProductID());
    if (p == nullptr) {
        cout << "This product was removed from the bakery. Return not possible.\n";
        return;
    }

    int qty;
    while (true) {                                 // keeps looping until valid or 0
        qty = readPositiveInt("Quantity to return (max " +
                              to_string(o->getReturnableQty()) + ", 0 to cancel): ");
        if (qty == 0) {
            cout << "Return cancelled.\n";
            return;
        }
        if (o->addReturn(qty)) break;              // false if qty > returnable
        cout << "You can return at most " << o->getReturnableQty() << ".\n";
    }
    p->returnStock(qty);                               // item is returned to stock
    cout << fixed << setprecision(2) << "Return successful: " << qty << " x " << o->getProductName()
       << ", refund " << qty * o->getUnitPrice() << " EGP.\nNew order total: " << o->getTotal() << " EGP\n";
}

int OrderManager::readPositiveInt(const string& prompt) {  //validates entered value is whole number and is more than zero
    int value;
    while (true) {
        cout << prompt;
if (cin >> value && value >= 0 && cin.peek() == '\n') { cin.ignore(10000, '\n'); return value; }        cout << "Invalid input. Enter a whole number (0 to cancel).\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

void OrderManager::showReturnableOrders(const string& customerID) const {
    cout << "\nOrders you can return from:\n";
    printOrderTableHeader();
    orders.forEach([&](const Order& o) {
        if (o.getCustomerID() == customerID && o.getReturnableQty() > 0 && o.isPaid()) o.display();
    });
}
void OrderManager::checkout(const string& customerID, LinkedList<Product>& products, const string& filename) {
    int unpaid = 0;
    orders.forEach([&](const Order& o) { if (o.getCustomerID() == customerID && !o.isPaid()) unpaid++; });
    if (unpaid == 0) { cout << "Your cart is empty.\n"; return; }

    displayBill(orders, customerID, false);              // shows the cart
    cout << "Pay now? (y/n): ";
    char c; cin >> c; cin.ignore(10000, '\n');

    if (c == 'y' || c == 'Y') {
        orders.forEach([&](Order& o) { if (o.getCustomerID() == customerID) o.setPaid(true); });
        saveToFile(filename);
        cout << "Payment successful. Receipt saved.\n";
        return;
    }
    cancelCart(customerID, products);  //if payment is not done, cart is returned
}

bool OrderManager::saveToFile(const string& filename) const {
    ofstream out(filename);
    if (!out) {
        cout << "Error: could not open " << filename << " for saving.\n";
        return false;
    }
    orders.forEach([&](const Order& o) {
        if (o.isPaid()) out << o.toFileLine() << '\n';
    });
    return true;
}

void OrderManager::displayAllOrders() const {
    if (orders.isEmpty()) {
        cout << "No orders yet.\n";
        return;
    }
    printOrderTableHeader();
    orders.displayAll();
}

bool OrderManager::loadFromFile(const string& filename) {
    ifstream in(filename);
    if (!in) return false;                 // first run: file not created yet

    orders.clearAll();
    nextOrderNumber = 3711;
    string line;
    int lineNo = 0;

    while (getline(in, line)) {
        lineNo++;
        if (line.empty() || line == "\r") continue;

        Order o;
        if (!Order::fromFileLine(line, o)) {
            cout << "Warning: skipped bad line " << lineNo << " in " << filename << "\n";
            continue;
        }
        if (orders.searchById(o.getID()) != nullptr) {
            cout << "Warning: duplicate order " << o.getID() << " skipped.\n";
            continue;
        }
        o.setPaid(true);
        orders.insertAtEnd(o);

        // keep next ID above the highest loaded one: "O3711" -> 3712
        try {
            int num = stoi(o.getID().substr(1));
            if (num >= nextOrderNumber) nextOrderNumber = num + 1;
        } catch (...) {}
    }
    return true;
}
