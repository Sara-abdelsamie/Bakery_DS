
#include "AdminFunctions.h"
#include <iostream>
#include <string>

using namespace std;

void adminLogin(
    LinkedList<Admin>& admins,
    LinkedList<Product>& products,
    OrderManager& orderManager
)
{
    string username, password;

    while (true)
    {
        cout << "\nEnter username: ";
        cin >> username;

        cout << "Enter password: ";
        cin >> password;

        Admin* loggedInAdmin =
            admins.verifyLogin(username, password);

        if (loggedInAdmin != nullptr)
        {
            cout << "\nLogin successful! Welcome, "
                << loggedInAdmin->getUsername() << "!\n";

            adminMenu(products, orderManager);
            return;
        }
        else
        {
            cout << "\nInvalid username or password!\n";
        }
    }
}

void adminMenu(LinkedList<Product>& products,
    OrderManager& orderManager) {

    int choice;

    do {

        cout << "\n========== ADMIN MENU ==========\n";

        cout << "1. Display All Products\n";
        cout << "2. Add Product\n";
        cout << "3. Adjust Product\n";
        cout << "4. Delete Product\n";
        cout << "5. Low Stock Report\n";
        cout << "6. Customer Order Count\n";
        cout << "7. Display All Orders\n";
        cout << "8. Logout\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input! Enter a number.\n";
            continue;
        }

        switch (choice) {

        case 1:
            products.displayAll();
            break;

        case 2: {
            string name, date;
            double price;
            int stock;

            cout << "Enter product name: ";
            getline(cin >> ws, name);

            cout << "Enter price: ";
            cin >> price;

            cout << "Enter stock: ";
            cin >> stock;

            cout << "Enter production date (YYYY-MM-DD): ";
            cin >> date;

            if (addProduct(products, name, price, stock, date)) {
                cout << "Product added successfully!\n";
                saveProducts(products, "products.txt");
            }
            else {
                cout << "Invalid product information or product already exists!\n";
            }

            break;
        }

        case 3: {
            string id, date;
            double price;
            int stock;

            cout << "Enter Product ID to adjust: ";
            cin >> id;

            cout << "Enter new price: ";
            cin >> price;

            cout << "Enter new stock: ";
            cin >> stock;

            cout << "Enter new production date (YYYY-MM-DD): ";
            cin >> date;

            if (adjustProduct(products, id, price, stock, date)) {
                cout << "Product adjusted successfully!\n";
                saveProducts(products, "products.txt");
            }
            else {
                cout << "Product not found or invalid information!\n";
            }

            break;
        }

        case 4: {
            string productID;

            cout << "Enter Product ID to delete: ";
            cin >> productID;

            if (products.deleteById(productID)) {
                cout << "Product deleted successfully!\n";
                saveProducts(products, "products.txt");
            }
            else {
                cout << "Product not found!\n";
            }

            break;
        }
        case 5:
            lowStockReport(products);
            break;

        case 6:
            customerOrderCount(orderManager);
            break;

        case 7:
            orderManager.displayAllOrders();
            break;

        case 8:
            cout << "Logging out...\n";
            break;

        default:
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 8);
}

void lowStockReport(LinkedList<Product>& products)
{
    int threshold;
    bool found = false;

    cout << "Enter stock threshold: ";
    cin >> threshold;

    if (threshold < 0)
    {
        cout << "Invalid threshold!\n";
        return;
    }

    cout << "\n===== LOW STOCK REPORT =====\n";

    products.forEach([&](Product& p)
        {
            if (p.getStock() < threshold)
            {
                cout << "Product ID: " << p.getID() << endl;
                cout << "Product Name: " << p.getName() << endl;
                cout << "Available Stock: " << p.getStock() << endl;
                cout << "-------------------------\n";

                found = true;
            }
        });

    if (!found)
    {
        cout << "No products below the threshold!\n";
    }
}

void customerOrderCount(const OrderManager& orderManager) {

    string customerID;

    cout << "Enter Customer ID: ";
    cin >> customerID;

    orderManager.hasOrders(customerID);
}