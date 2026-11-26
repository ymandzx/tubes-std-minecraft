#ifndef STOCK_H
#define STOCK_H

#include "types.h"
#include <string>

void initStock(StockNode*& head);
StockNode* findStockById(StockNode* head, int itemId);
void addOrUpdateStock(StockNode*& head, int itemId, const std::string& name, const std::string& category, int deltaQty);
bool deleteStockById(StockNode*& head, int itemId);
void displayAllStock(StockNode* head);
void freeStock(StockNode*& head);

#endif