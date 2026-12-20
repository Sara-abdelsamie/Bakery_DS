#include "Product.h"

int main() {
    LinkedList<Product> products;
    loadProducts(products, "products.txt");   // load saved data (empty on first run)

    if (products.isEmpty()) {                  // first run only: add a few products
        addProduct(products, "Bread loaf", 13, 12, "2026-12-20");
        addProduct(products, "Croissant", 16, 19, "2026-12-20");
        addProduct(products, "Rolls pack", 31, 6, "2026-12-20");
    }

    cout << "--- All products ---\n";
    products.displayAll();

    // Feature 1 tests: valid date vs invalid date
    cout << "\nAdd with valid date: " << addProduct(products, "Muffin", 19, 26, "2026-12-20") << endl;
    cout << "Add with invalid date: " << addProduct(products, "Cupcake", 22, 9, "20-12-2026") << endl;

    // Feature 2 tests: valid sale vs more than stock
    Product* p = products.searchById("P2801");
    if (p != nullptr) {
        cout << "Sell 5 bread: " << p->sell(5) << endl;     // 1 = success
        cout << "Sell 100 bread: " << p->sell(100) << endl; // 0 = refused
    }

    cout << "\n--- Available today ---\n";
    displayAvailableProducts(products);

    products.deleteById("P2802");               // delete test
    saveProducts(products, "products.txt");     // save so it survives a restart
    return 0;
}