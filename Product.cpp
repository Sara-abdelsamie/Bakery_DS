#include "Product.h"
#include <bits/stdc++.h>


Product::Product() {
    id = "";
    name = "";
    price = 0;
    stock = 0;
    productionDate = "";
}

Product::Product(string ID, string NAME, double PRICE, int STOCK, string DATE) {
    id = ID;
    name = NAME;
    price = PRICE;
    stock = STOCK;
    productionDate = DATE;
}

string Product::getID() const { return id; }
string Product::getName() const { return name; }
double Product::getPrice() const { return price; }
int Product::getStock() const { return stock; }
string Product::getProductionDate() const { return productionDate; }

void Product::setName(string n) { name = n; }
void Product::setPrice(double p) { price = p; }
void Product::setStock(int s) { stock = s; }
void Product::setProductionDate(string d) { productionDate = d; }

// Adds the 12 starting products from the project description.
// Call it only when the list is empty after loading (first run).
// IDs are generated automatically, so they come out as P2801 ... P2812 in this order.
void addDefaultProducts(LinkedList<Product>& list, string date) {
    addProduct(list, "Bread loaf", 13, 12, date);
    addProduct(list, "Croissant", 16, 19, date);
    addProduct(list, "Muffin", 19, 26, date);
    addProduct(list, "Cupcake", 22, 9, date);
    addProduct(list, "Cookies box", 25, 16, date);
    addProduct(list, "Baguette", 28, 23, date);
    addProduct(list, "Rolls pack", 31, 6, date);
    addProduct(list, "Cheese pastry", 34, 13, date);
    addProduct(list, "Cinnamon roll", 37, 20, date);
    addProduct(list, "Brownie", 40, 27, date);
    addProduct(list, "Flatbread", 43, 10, date);
    addProduct(list, "Donut", 46, 17, date);
}

// Prints one product on one line; shows OUT OF STOCK when stock is 0 (Feature 2)
void Product::display() const {
    cout << id << " | " << name << " | " << price << " EGP | Stock: ";
    if (stock == 0) cout << "OUT OF STOCK";
    else cout << stock;
    cout << " | Produced: " << productionDate << endl;
}

// Feature 2: returns false and changes nothing if qty is invalid or more than the stock
bool Product::sell(int qty) {
    if (qty <= 0 || qty > stock) return false;
    stock = stock - qty;
    return true;
}

void Product::returnStock(int qty) {
    if (qty > 0) stock = stock + qty;
}

// ---------------- Helper functions ----------------

// Date must look like YYYY-MM-DD (your invalid test case for Feature 1)
bool isValidDate(const string& d) {
    if (d.length() != 10 || d[4] != '-' || d[7] != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;             // skip the dashes
        if (d[i] < '0' || d[i] > '9') return false; // the rest must be digits
    }
    int month = stoi(d.substr(5, 2));
    int day = stoi(d.substr(8, 2));
    return (month >= 1 && month <= 12 && day >= 1 && day <= 31);
}

// Finds the biggest existing ID number and adds 1 (starts at P2801).
// Works after loading from a file, so no separate counter is needed.
string generateProductID(const LinkedList<Product>& list) {
    int maxNumber = 2800;
    list.forEach([&](const Product& p) {
        int number = stoi(p.getID().substr(1)); // remove the 'P'
        if (number > maxNumber) maxNumber = number;
    });
    return "P" + to_string(maxNumber + 1);
}

// Adds a product with an auto-generated ID; false if the data is invalid
bool addProduct(LinkedList<Product>& list, string name, double price, int stock, string date) {
    if (name == "" || price <= 0 || stock < 0 || !isValidDate(date)) return false;
    Product p(generateProductID(list), name, price, stock, date);
    list.insertAtEnd(p);
    return true;
}

// Admin "adjust": replaces price, stock and production date of an existing product
bool adjustProduct(LinkedList<Product>& list, string id, double price, int stock, string date) {
    Product* p = list.searchById(id);
    if (p == nullptr) return false;
    if (price <= 0 || stock < 0 || !isValidDate(date)) return false;
    p->setPrice(price);
    p->setStock(stock);
    p->setProductionDate(date);
    return true;
}

// Feature 2: shows only products that can be bought today
void displayAvailableProducts(const LinkedList<Product>& list) {
    list.forEach([](const Product& p) {
        if (p.getStock() > 0) p.display();
    });
}

// File format: one product per line, fields split by '|'  e.g. P2801|Bread loaf|13|12|2026-12-20
void saveProducts(const LinkedList<Product>& list, const string& filename) {
    ofstream file(filename);
    list.forEach([&](const Product& p) {
        file << p.getID() << "|" << p.getName() << "|" << p.getPrice() << "|"
             << p.getStock() << "|" << p.getProductionDate() << "\n";
    });
}

void loadProducts(LinkedList<Product>& list, const string& filename) {
    ifstream file(filename);
    if (!file) return;      // first run: no file yet
    list.clearAll();        // avoid duplicates

    string line;
    while (getline(file, line)) {
        if (line == "") continue;
        stringstream ss(line);
        string id, name, price, stock, date;
        getline(ss, id, '|');
        getline(ss, name, '|');
        getline(ss, price, '|');
        getline(ss, stock, '|');
        getline(ss, date, '|');
        list.insertAtEnd(Product(id, name, stod(price), stoi(stock), date));
    }
}