#ifndef ADMIN_FUNCTIONS_H
#define ADMIN_FUNCTIONS_H
#include "Admin.h"
#include "OrdersManager.hpp"

void adminLogin(LinkedList<Admin>& admins, LinkedList<Product>& products,
                LinkedList<Order>& orders, const string& today);
void adminMenu(LinkedList<Product>& products, LinkedList<Order>& orders, const string& today);
void lowStockReport(const LinkedList<Product>& products);
void customerOrderCount(const LinkedList<Order>& orders);

#endif
