#include "Ordering_Test_main.h"
#include "OrdersManager.hpp"
#include "Product.h"
#include "Order.h"
#include "LinkedList.cpp"
#include <string>
#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#include <fstream>

int main() {
    LinkedList<Product> products;
    OrderManager om;

    // test products (same as the assignment dataset, first 4)
    products.insertAtEnd(Product("P2801", "Bread loaf", 13, 12, "2026-12-21"));
    products.insertAtEnd(Product("P2802", "Croissant",  16, 19, "2026-12-21"));
    products.insertAtEnd(Product("P2803", "Muffin",     19, 26, "2026-12-21"));
    products.insertAtEnd(Product("P2804", "Cupcake",    22, 0,  "2026-12-20"));  // out of stock

    om.loadFromFile("test_orders.txt");          // empty on first run

    string customerID = "C2801";
    const string today = "2026-12-21";

    while (true) {
        cout << "\n===== TEST MENU (customer " << customerID << ") =====\n"
             << "1) Show products\n"
             << "2) Buy\n"
             << "3) Return\n"
             << "4) Show History\n"
             << "5) All orders\n"
             << "6) Switch customer\n"
             << "7) Save and exit\n"
             << "Choice: ";
        int choice;
        if (!(cin >> choice)) { cin.clear(); cin.ignore(10000, '\n'); continue; }
        cin.ignore(10000, '\n');

        switch (choice) {
            case 1: products.displayAll(); break;
            case 2: om.buyProduct(customerID, products, today, "test_orders.txt"); break;
            case 3: om.returnProduct(customerID, products); break;
            case 4: om.showReceipt(customerID); break;
            case 5: om.displayAllOrders(); break;
            case 6: cout << "New customer ID: "; cin >> customerID; cin.ignore(10000, '\n'); break;
            case 7:
                om.saveToFile("test_orders.txt");
                cout << "Saved. Run again to test loading.\n";
                return 0;
            default: cout << "Invalid choice.\n";
        }
    }
    return 0;
}
