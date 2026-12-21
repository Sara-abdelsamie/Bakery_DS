#include <fstream>
#include "Customer.h"
#include "AdminFunctions.h"
#include "DailyStock.h"
#include "Admin.h"


void loadAdmins(LinkedList<Admin>& admins) {
    ifstream file("admins.txt");
    string id, user, pass;
    while (getline(file, id, '|') && getline(file, user, '|') && getline(file, pass)) {
        admins.insertAtEnd(Admin(id, user, pass));
    }
}


void saveAdmins(const LinkedList<Admin>& admins) {
    ofstream file("admins.txt");
    admins.forEach([&](const Admin& a) {
        file << a.getID() << "|" << a.getUsername() << "|" << a.getPassword() << "\n";
    });
}

int main() {
    LinkedList<Product> products;
    LinkedList<Customer> customers;
    LinkedList<Admin> admins;
    OrderManager om;

    admins.insertAtEnd(Admin("A2801", "admin", "admin"));
    string today = readLine("Enter today's date (YYYY-MM-DD): ");

    while (!isValidDate(today)) {
        today = readLine("Invalid date. Use YYYY-MM-DD: ");
    }


    loadProducts(products, "products.txt");
    loadCustomers(customers, "customers.txt");
    om.loadFromFile("orders.txt");
    loadAdmins(admins);


    if (products.isEmpty()) {
        addDefaultProducts(products, today);
        saveProducts(products, "products.txt");
    }
    if (admins.isEmpty()) {
        admins.insertAtEnd(Admin("A2801", "admin", "admin"));
        saveAdmins(admins);
    }


    while (true) {
        cout << "\n===== BAKERY (" << today << ") =====\n"
             << "1) Register customer\n"
             << "2) Customer sign in\n"
             << "3) Admin sign in\n"
             << "4) Exit\n";
        string choice = readLine("Choice: ");

        if (choice == "1") {
            registerCustomer(customers, "customers.txt");
        } else if (choice == "2") {
            Customer* c = signInCustomer(customers);
            if (c != nullptr) {
                customerMenu(c, customers, products, om, today);
            }
        } else if (choice == "3") {
            adminLogin(admins, products, om.getOrders(), today);
        } else if (choice == "4") {
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }


    saveProducts(products, "products.txt");
    saveCustomers(customers, "customers.txt");
    om.saveToFile("orders.txt");
    saveAdmins(admins);
    cout << "Data saved. Goodbye!\n";
    return 0;
}
