#ifndef DAILYSTOCK_H
#define DAILYSTOCK_H
#include "Product.h"

string readLine(string message);
int readNumber(string message);

void showDailyStock(const LinkedList<Product>& products, const string& today);
void updateDailyStock(LinkedList<Product>& products, const string& today);

#endif
