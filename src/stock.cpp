#include "stock.h"
#include <iostream>
#include <iomanip>

void initStock(StockNode*& head) {
    head = nullptr;
}

StockNode* findStockById(StockNode* head, int itemId) {
    StockNode* curr = head;
    while (curr != nullptr) {
        if (curr->data.itemId == itemId) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

void addOrUpdateStock(StockNode*& head, int itemId, const std::string& name, const std::string& category, int deltaQty) {
    StockNode* existing = findStockById(head, itemId);
    if (existing != nullptr) {
        existing->data.quantity += deltaQty;
        if (existing->data.quantity < 0) {
            existing->data.quantity = 0;
        }
        return;
    }

    StockNode* newNode = new StockNode{
        {itemId, name, category, deltaQty < 0 ? 0 : deltaQty},
        nullptr
    };

    if (head == nullptr) {
        head = newNode;
        return;
    }

    StockNode* curr = head;
    while (curr->next != nullptr) {
        curr = curr->next;
    }
    curr->next = newNode;
}

bool deleteStockById(StockNode*& head, int itemId) {
    if (head == nullptr) return false;

    if (head->data.itemId == itemId) {
        StockNode* temp = head;
        head = head->next;
        delete temp;
        return true;
    }

    StockNode* prev = head;
    StockNode* curr = head->next;
    while (curr != nullptr) {
        if (curr->data.itemId == itemId) {
            prev->next = curr->next;
            delete curr;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

void displayAllStock(StockNode* head) {
    std::cout << "\n=== INVENTORY / ITEM STOCK ===\n";
    if (head == nullptr) {
        std::cout << "Stok item masih kosong.\n";
        return;
    }

    std::cout << std::left << std::setw(8) << "ID"
              << std::setw(20) << "Nama Item"
              << std::setw(14) << "Kategori"
              << std::setw(10) << "Jumlah" << "\n";
    std::cout << "----------------------------------------------------\n";

    StockNode* curr = head;
    while (curr != nullptr) {
        std::cout << std::left << std::setw(8) << curr->data.itemId
                  << std::setw(20) << curr->data.name
                  << std::setw(14) << curr->data.category
                  << std::setw(10) << curr->data.quantity << "\n";
        curr = curr->next;
    }
}

void freeStock(StockNode*& head) {
    StockNode* curr = head;
    while (curr != nullptr) {
        StockNode* temp = curr;
        curr = curr->next;
        delete temp;
    }
    head = nullptr;
}