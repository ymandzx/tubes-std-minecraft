#ifndef STOCK_H
#define STOCK_H

#include "types.h"
#include <string>

using namespace std;

void initStock(adrStock& head);
adrStock findStockById(adrStock head, int itemId);
void addOrUpdateStock(adrStock& head, int itemId, const string& name, const string& category, int deltaQty);
void deleteStockById(adrStock& head, int itemId, bool& deleted);
void displayAllStock(adrStock head);
void freeStock(adrStock& head);

#endif
