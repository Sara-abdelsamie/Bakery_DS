#include "AdminFunctions.h"
#include "DailyStock.h"


void adminLogin(LinkedList<Admin>& admins, LinkedList<Product>& products,
                LinkedList<Order>& orders, const string& today) {
    for (int attempt = 1; attempt <= 3; attempt++) {
        string username = readLine("Username: ");
        string password = readLine("Password: ");
        if (admins.verifyLogin(username, password) != nullptr) {
            adminMenu(products, orders, today);
            return;
        }
        cout << "Invalid username or password!\n";
    }
}


static bool goodBatchDate(const string& date, const string& today) {
    return isValidDate(date) && date <= today;
}

void adminMenu(LinkedList<Product>& products, LinkedList<Order>& orders, const string& today) {
    while (true) {
        cout << "\n===== ADMIN MENU =====\n"
             << "1) Display daily stock\n2) Add product\n3) Adjust product\n"
             << "4) Delete product\n5) Low stock report\n6) Customer order count\n"
             << "7) Update daily stock\n8) clear all products\n9) Logout\n";
        string choice = readLine("Choice: ");

        if (choice == "1") {
            showDailyStock(products, today);
        } else if (choice == "2") {
            string name = readLine("Name: ");
            int price = readNumber("Price (EGP): ");
            int stock = readNumber("Quantity: ");
            string date = readLine("Production date (YYYY-MM-DD): ");
            // '|' is rejected because it separates the fields in the file
            if (name.find('|') == string::npos && goodBatchDate(date, today) &&
                addProduct(products, name, price, stock, date)) {
                cout << "Product added.\n";
                saveProducts(products, "products.txt");
            } else {
                cout << "Not added: check the name, price and date.\n";
            }
        } else if (choice == "3") {
            string id = readLine("Product ID: ");
            int price = readNumber("New price (EGP): ");
            int stock = readNumber("New quantity: ");
            string date = readLine("Production date (YYYY-MM-DD): ");
            if (goodBatchDate(date, today) && adjustProduct(products, id, price, stock, date)) {
                cout << "Product updated.\n";
                saveProducts(products, "products.txt");
            } else {
                cout << "Not updated: check the ID, price and date.\n";
            }
        } else if (choice == "4") {
            if (products.deleteById(readLine("Product ID: "))) {
                cout << "Product deleted.\n";
                saveProducts(products, "products.txt");
            } else {
                cout << "Product not found.\n";
            }
        } else if (choice == "5") {
            lowStockReport(products);
        } else if (choice == "6") {
            customerOrderCount(orders);
        } else if (choice == "7") {
            updateDailyStock(products, today);
        } else if (choice == "8") {
           products.clearAll();
        }else if (choice == "9") {
            cout << "Logged out.\n";
            return;
        }
        else {
            cout << "Invalid choice.\n";
        }
    }
}


void lowStockReport(const LinkedList<Product>& products) {
    int limit = readNumber("Show products with stock below: ");
    bool found = false;
    products.forEach([&](const Product& p) {
        if (p.getStock() < limit) {
            p.display();
            found = true;
        }
    });
    if (!found) cout << "No low stock products.\n";
}


void customerOrderCount(const LinkedList<Order>& orders) {
    string id = readLine("Customer ID: ");
    int count = 0;
    orders.forEach([&](const Order& o) {
        if (o.getCustomerID() == id) count++;
    });
    cout << "Total orders for " << id << ": " << count << "\n";
}
