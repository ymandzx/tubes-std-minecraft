#include "smelt_queue.h"
#include "stock.h"
#include <iostream>

using namespace std;

void initSmeltQueue(SmeltQueue& q) {
    q.front = nullptr;
    q.rear = nullptr;
    q.nextJobId = 1;
}

bool isQueueEmpty(const SmeltQueue& q) {
    return q.front == nullptr;
}

void enqueueSmeltJob(SmeltQueue& q, adrStock& stockHead, int inputItemId, const string& inputName, int outputItemId, const string& outputName, int totalTicks) {
    adrStock inputStock = findStockById(stockHead, inputItemId);
    if (inputStock == nullptr || inputStock->data.quantity < 1) {
        cout << "[GAGAL SMELT] Stok " << inputName << " tidak tersedia.\n";
        return;
    }

    addOrUpdateStock(stockHead, inputItemId, inputName, "Raw", -1);

    adrSmelt job = new SmeltJob{
        q.nextJobId++,
        inputItemId,
        inputName,
        outputItemId,
        outputName,
        totalTicks,
        totalTicks,
        false,
        nullptr
    };

    if (isQueueEmpty(q)) {
        q.front = q.rear = job;
    } else {
        q.rear->next = job;
        q.rear = job;
    }

    cout << "[FURNACE] Job #" << job->jobId << " (" << inputName << " -> " << outputName
         << ", " << totalTicks << " ticks) masuk antrean.\n";
}

void dequeueSmeltJob(SmeltQueue& q, SmeltJob& removedJob, bool& success) {
    if (isQueueEmpty(q)) {
        success = false;
        return;
    }

    adrSmelt temp = q.front;
    removedJob = *temp;
    q.front = q.front->next;
    if (q.front == nullptr) {
        q.rear = nullptr;
    }
    delete temp;
    success = true;
}

void displaySmeltQueue(const SmeltQueue& q) {
    cout << "\n=== FURNACE SMELTING QUEUE (FIFO) ===\n";
    if (isQueueEmpty(q)) {
        cout << "Antrean furnace kosong.\n";
        return;
    }

    adrSmelt curr = q.front;
    int pos = 1;
    while (curr != nullptr) {
        cout << pos++ << ". [Job #" << curr->jobId << "] "
             << curr->inputName << " -> " << curr->outputName
             << " | Sisa Tick: " << curr->remainingTicks << "/" << curr->totalTicks
             << " | Status: " << (curr->isCompleted ? "SELESAI (Siap Diambil)" : "MEMBAKAR") << "\n";
        curr = curr->next;
    }
}

void advanceSmeltingTicks(SmeltQueue& q, int ticks) {
    if (ticks <= 0) {
        cout << "Jumlah tick harus lebih dari 0.\n";
        return;
    }
    if (isQueueEmpty(q)) {
        cout << "[FURNACE] Tidak ada item yang sedang dibakar.\n";
        return;
    }

    int remainingAdvance = ticks;
    adrSmelt curr = q.front;

    while (curr != nullptr && remainingAdvance > 0) {
        if (!curr->isCompleted) {
            if (remainingAdvance >= curr->remainingTicks) {
                remainingAdvance -= curr->remainingTicks;
                curr->remainingTicks = 0;
                curr->isCompleted = true;
                cout << "[FURNACE] Job #" << curr->jobId << " (" << curr->outputName << ") selesai dibakar!\n";
            } else {
                curr->remainingTicks -= remainingAdvance;
                remainingAdvance = 0;
            }
        }
        curr = curr->next;
    }

    displaySmeltQueue(q);
}

void collectFinishedSmelt(SmeltQueue& q, adrStock& stockHead) {
    int collectedCount = 0;
    while (!isQueueEmpty(q) && q.front->isCompleted) {
        SmeltJob finished;
        bool success = false;
        dequeueSmeltJob(q, finished, success);
        if (success) {
            addOrUpdateStock(stockHead, finished.outputItemId, finished.outputName, "Smelted", 1);
            cout << "[COLLECTED] Mengambil 1x " << finished.outputName << " ke inventory.\n";
            collectedCount++;
        }
    }

    if (collectedCount == 0) {
        cout << "[FURNACE] Belum ada item selesai di bagian terdepan antrean.\n";
    }
}

void freeSmeltQueue(SmeltQueue& q) {
    SmeltJob dummy;
    bool success = true;
    while (success) {
        dequeueSmeltJob(q, dummy, success);
    }
}
