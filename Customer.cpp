#include "Customer.h"
#include <fstream>
#include <cstdlib>

// ---------- Customer class ----------

Customer::Customer() {
    id = "";
    name = "";
    username = "";
    password = "";
}

Customer::Customer(string ID, string NAME, string USER, string PASS) {
    id = ID;
    name = NAME;
    username = USER;
    password = PASS;
}

string Customer::getID() const { return id; }
string Customer::getName() const { return name; }
string Customer::getUsername() const { return username; }
string Customer::getPassword() const { return password; }

void Customer::setName(string n) { name = n; }
void Customer::setPassword(string p) { password = p; }

void Customer::display() const {
    cout << "ID: " << id << " | Name: " << name << " | Username: " << username << endl;
}

// ---------- input helpers ----------

string readLine(string message) {
    string text;
    cout << message;
    if (!getline(cin, text)) {
        exit(0);    // input was closed
    }
    return text;
}

// true if the text is not empty and has no '|' (used to separate the file fields)
bool isValid(string text) {
    if (text == "") {
        return false;
    }
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] == '|') {
            return false;
        }
    }
    return true;
}

string readName() {
    string name = readLine("Enter name: ");
    while (!isValid(name)) {
        name = readLine("Invalid. Enter name: ");
    }
    return name;
}

string readPassword() {
    string password = readLine("Enter password (4+ characters): ");
    while (!isValid(password) || password.length() < 4) {
        password = readLine("Invalid. Enter password: ");
    }
    return password;
}

// ---------- list helpers ----------

// IDs start at C2801, so we try every ID and see which ones exist
bool usernameExists(LinkedList<Customer>& customers, string username) {
    for (int number = 2801; number <= 3800; number++) {
        Customer* c = customers.searchById("C" + to_string(number));
        if (c != nullptr && c->getUsername() == username) {
            return true;
        }
    }
    return false;
}

string generateCustomerID(LinkedList<Customer>& customers) {
    int number = 2801;
    while (customers.searchById("C" + to_string(number)) != nullptr) {
        number++;
    }
    return "C" + to_string(number);
}

// ---------- file handling ----------

// one customer per line: id|name|username|password
void loadCustomers(LinkedList<Customer>& customers, string filename) {
    ifstream file(filename);
    string id, name, username, password;

    customers.clearAll();
    while (getline(file, id, '|')) {
        getline(file, name, '|');
        getline(file, username, '|');
        getline(file, password);
        customers.insertAtEnd(Customer(id, name, username, password));
    }
}

void saveCustomers(LinkedList<Customer>& customers, string filename) {
    ofstream file(filename);
    for (int number = 2801; number <= 3800; number++) {
        Customer* c = customers.searchById("C" + to_string(number));
        if (c != nullptr) {
            file << c->getID() << "|" << c->getName() << "|"
                 << c->getUsername() << "|" << c->getPassword() << endl;
        }
    }
}

// ---------- register and sign in ----------

void registerCustomer(LinkedList<Customer>& customers, string filename) {
    string name = readName();

    string username = readLine("Enter username: ");
    while (!isValid(username) || usernameExists(customers, username)) {
        username = readLine("Invalid or taken. Enter username: ");
    }

    string password = readPassword();
    string id = generateCustomerID(customers);

    customers.insertAtEnd(Customer(id, name, username, password));
    saveCustomers(customers, filename);
    cout << "Registered successfully. Your ID is " << id << endl;
}

Customer* signInCustomer(LinkedList<Customer>& customers) {
    for (int attempt = 1; attempt <= 3; attempt++) {
        string username = readLine("Username: ");
        string password = readLine("Password: ");

        Customer* customer = customers.verifyLogin(username, password);
        if (customer != nullptr) {
            cout << "Welcome, " << customer->getName() << "!\n";
            return customer;
        }
        cout << "Wrong username or password.\n";
    }
    cout << "Too many attempts.\n";
    return nullptr;
}

// ---------- menus ----------

void manageAccount(Customer* customer, LinkedList<Customer>& customers, string filename) {
    customer->display();
    cout << "1) Change name  2) Change password  3) Back\n";
    string choice = readLine("Choice: ");

    if (choice == "1") {
        customer->setName(readName());
    } else if (choice == "2") {
        customer->setPassword(readPassword());
    } else {
        return;
    }
    saveCustomers(customers, filename);
    cout << "Updated.\n";
}

void customerMenu(Customer* customer, LinkedList<Customer>& customers,
                  LinkedList<Product>& products, OrderManager& om, const string& today) {
    while (true) {
        cout << "\n===== CUSTOMER MENU =====\n"
             << "1) Display products\n"
             << "2) Buy a product\n"
             << "3) Return a product\n"
             << "4) Display receipt\n"
             << "5) My account\n"
             << "6) Log out\n";
        string choice = readLine("Choice: ");

        if (choice == "1") {
            cout << "Available today (" << today << "):" << endl;
            displayAvailableProducts(products);
        } else if (choice == "2") {
            cout << "Available today (" << today << "):" << endl;
            displayAvailableProducts(products);
            om.buyProduct(customer->getID(), products, today, "orders.txt");
            saveProducts(products, "products.txt");
        } else if (choice == "3") {
            om.returnProduct(customer->getID(), products);
            om.saveToFile("orders.txt");
            saveProducts(products, "products.txt");
        } else if (choice == "4") {
            om.showReceipt(customer->getID());
        } else if (choice == "5") {
            manageAccount(customer, customers, "customers.txt");
        } else if (choice == "6") {
            cout << "Logged out.\n";
            return;
        } else {
            cout << "Invalid choice.\n";
        }
    }
}
