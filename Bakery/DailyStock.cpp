#include "DailyStock.h"


int readNumber(string message) {
    while (true) {
        string text = readLine(message);
        if (text != "" && text.length() <= 6 &&
            text.find_first_not_of("0123456789") == string::npos) {
            return stoi(text);
        }
        cout << "Please enter a whole number (0 or more).\n";
    }
}

void showDailyStock(const LinkedList<Product>& products, const string& today) {
    cout << "\n--- Daily stock for " << today << " ---\n";
    products.displayAll();
}

void updateDailyStock(LinkedList<Product>& products, const string& today) {
    showDailyStock(products, today);
    string id = readLine("Product ID: ");

    Product* p = products.searchById(id);
    if (p == nullptr) {
        cout << "Product not found.\n";
        return;
    }

    p->setStock(readNumber("Quantity available today: "));
    p->setProductionDate(today);
    saveProducts(products, "products.txt");
    cout << "Daily stock updated.\n";
}