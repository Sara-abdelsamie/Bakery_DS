
#ifndef ADMIN_FUNCTIONS_H
#define ADMIN_FUNCTIONS_H

#include "LinkedList.h"
#include "Product.h"
#include "Orders.h"

void adminLogin(
    LinkedList<Admin>& admins,
    LinkedList<Product>& products,
    LinkedList<Order>& orders
);

void adminMenu(LinkedList<Product>& products,
    LinkedList<Order>& orders);

void lowStockReport(LinkedList<Product>& products);

void customerOrderCount(LinkedList<Order>& orders);

#endif

