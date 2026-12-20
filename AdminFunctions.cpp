
#include <iostream>
#include "LinkedList.h"
#include "Product.h"
#include "Order.h"
#include "OrdersManager.h"

using namespace std;

void adminLogin(
    LinkedList<Admin>& admins,
    LinkedList<Product>& products,
    LinkedList<Order>& orders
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

            adminMenu(products, orders);
            return;
        }
        else
        {
            cout << "\nInvalid username or password!\n";
        }
    }
}

void adminMenu(LinkedList<Product>& products,
    LinkedList<Order>& orders) {

    int choice;

    do {

        cout << "\n========== ADMIN MENU ==========\n";

        cout << "1. Display All Products\n";
        cout << "2. Add Product\n";
        cout << "3. Adjust Product\n";
        cout << "4. Delete Product\n";
        cout << "5. Low Stock Report\n";
        cout << "6. Customer Order Count\n";
        cout << "7. Logout\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            products.display();
            break;

        case 2:
            addProduct(products);
            break;

        case 3:
            adjustProduct(products);
            break;

        case 4: {
            string productID;

            cout << "Enter Product ID to delete: ";
            cin >> productID;

            if (products.deleteById(productID)) {
                cout << "Product deleted successfully!\n";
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
            customerOrderCount(orders);
            break;

        case 7:
            cout << "Logging out...\n";
            break;

        default:
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 7);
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

void customerOrderCount(LinkedList<Order>& orders)
{
    string customerID;
    int count = 0;

    cout << "Enter customer ID: ";
    cin >> customerID;

    orders.forEach([&](Order& order)
        {
            if (order.getCustomerID() == customerID)
            {
                count++;
            }
        });

    cout << "\nCustomer ID: " << customerID << endl;
    cout << "Total Orders: " << count << endl;
}