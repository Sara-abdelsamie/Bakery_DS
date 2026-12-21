
#ifndef ADMIN_FUNCTIONS_H
#define ADMIN_FUNCTIONS_H

#include "LinkedList.h"
#include "Product.h"
#include "Order.h"
#include "OrdersManager.hpp"
#include "Admin.h"

void adminLogin(
    LinkedList<Admin>& admins,
    LinkedList<Product>& products,
    OrderManager& orderManager
);

void adminMenu(LinkedList<Product>& products,
    OrderManager& orderManager);

void lowStockReport(LinkedList<Product>& products);

void customerOrderCount(const OrderManager& orderManager);

#endif

