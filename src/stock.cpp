#include "stock.h"
#include <iostream>
#include <iomanip>

using namespace std;

void initStock(adrStock& head) {
    head = nullptr;
}

adrStock findStockById(adrStock head, int itemId) {
    adrStock curr = head;
    while (curr != nullptr) {
        if (curr->data.itemId == itemId) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

void addOrUpdateStock(adrStock& head, int itemId, const string& name, const string& category, int deltaQty) {
    adrStock existing = findStockById(head, itemId);
    if (existing != nullptr) {
        existing->data.quantity += deltaQty;
        if (existing->data.quantity < 0) {
            existing->data.quantity = 0;
        }
        return;
    }

    adrStock newNode = new StockNode{
        {itemId, name, category, deltaQty < 0 ? 0 : deltaQty},
        nullptr
    };

    if (head == nullptr) {
        head = newNode;
        return;
    }

    adrStock curr = head;
    while (curr->next != nullptr) {
        curr = curr->next;
    }
    curr->next = newNode;
}

void deleteStockById(adrStock& head, int itemId, bool& deleted) {
    deleted = false;
    if (head == nullptr) return;

    if (head->data.itemId == itemId) {
        adrStock temp = head;
        head = head->next;
        delete temp;
        deleted = true;
        return;
    }

    adrStock prev = head;
    adrStock curr = head->next;
    while (curr != nullptr) {
        if (curr->data.itemId == itemId) {
            prev->next = curr->next;
            delete curr;
            deleted = true;
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

void displayAllStock(adrStock head) {
    cout << "\n=== INVENTORY / ITEM STOCK ===\n";
    if (head == nullptr) {
        cout << "Stok item masih kosong.\n";
        return;
    }

    cout << left << setw(8) << "ID"
         << setw(20) << "Nama Item"
         << setw(14) << "Kategori"
         << setw(10) << "Jumlah" << "\n";
    cout << "----------------------------------------------------\n";

    adrStock curr = head;
    while (curr != nullptr) {
        cout << left << setw(8) << curr->data.itemId
             << setw(20) << curr->data.name
             << setw(14) << curr->data.category
             << setw(10) << curr->data.quantity << "\n";
        curr = curr->next;
    }
}

void freeStock(adrStock& head) {
    adrStock curr = head;
    while (curr != nullptr) {
        adrStock temp = curr;
        curr = curr->next;
        delete temp;
    }
    head = nullptr;
}
