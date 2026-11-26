#include "smelt_queue.h"
#include "stock.h"
#include <iostream>

void initSmeltQueue(SmeltQueue& q) {
    q.front = nullptr;
    q.rear = nullptr;
    q.nextJobId = 1;
}

bool isQueueEmpty(const SmeltQueue& q) {
    return q.front == nullptr;
}

bool enqueueSmeltJob(SmeltQueue& q, StockNode*& stockHead, int inputItemId, const std::string& inputName, int outputItemId, const std::string& outputName, int totalTicks) {
    StockNode* inputStock = findStockById(stockHead, inputItemId);
    if (inputStock == nullptr || inputStock->data.quantity < 1) {
        std::cout << "[GAGAL SMELT] Stok " << inputName << " tidak tersedia.\n";
        return false;
    }

    addOrUpdateStock(stockHead, inputItemId, inputName, "Raw", -1);

    SmeltJob* job = new SmeltJob{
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

    std::cout << "[FURNACE] Job #" << job->jobId << " (" << inputName << " -> " << outputName
              << ", " << totalTicks << " ticks) masuk antrean.\n";
    return true;
}

bool dequeueSmeltJob(SmeltQueue& q, SmeltJob& removedJob) {
    if (isQueueEmpty(q)) return false;

    SmeltJob* temp = q.front;
    removedJob = *temp;
    q.front = q.front->next;
    if (q.front == nullptr) {
        q.rear = nullptr;
    }
    delete temp;
    return true;
}

void displaySmeltQueue(const SmeltQueue& q) {
    std::cout << "\n=== FURNACE SMELTING QUEUE (FIFO) ===\n";
    if (isQueueEmpty(q)) {
        std::cout << "Antrean furnace kosong.\n";
        return;
    }

    SmeltJob* curr = q.front;
    int pos = 1;
    while (curr != nullptr) {
        std::cout << pos++ << ". [Job #" << curr->jobId << "] "
                  << curr->inputName << " -> " << curr->outputName
                  << " | Sisa Tick: " << curr->remainingTicks << "/" << curr->totalTicks
                  << " | Status: " << (curr->isCompleted ? "SELESAI (Siap Diambil)" : "MEMBAKAR") << "\n";
        curr = curr->next;
    }
}

void advanceSmeltingTicks(SmeltQueue& q, int ticks) {
    if (ticks <= 0) {
        std::cout << "Jumlah tick harus lebih dari 0.\n";
        return;
    }
    if (isQueueEmpty(q)) {
        std::cout << "[FURNACE] Tidak ada item yang sedang dibakar.\n";
        return;
    }

    int remainingAdvance = ticks;
    SmeltJob* curr = q.front;

    while (curr != nullptr && remainingAdvance > 0) {
        if (!curr->isCompleted) {
            if (remainingAdvance >= curr->remainingTicks) {
                remainingAdvance -= curr->remainingTicks;
                curr->remainingTicks = 0;
                curr->isCompleted = true;
                std::cout << "[FURNACE] Job #" << curr->jobId << " (" << curr->outputName << ") selesai dibakar!\n";
            } else {
                curr->remainingTicks -= remainingAdvance;
                remainingAdvance = 0;
            }
        }
        curr = curr->next;
    }

    displaySmeltQueue(q);
}

int collectFinishedSmelt(SmeltQueue& q, StockNode*& stockHead) {
    int collectedCount = 0;
    while (!isQueueEmpty(q) && q.front->isCompleted) {
        SmeltJob finished;
        if (dequeueSmeltJob(q, finished)) {
            addOrUpdateStock(stockHead, finished.outputItemId, finished.outputName, "Smelted", 1);
            std::cout << "[COLLECTED] Mengambil 1x " << finished.outputName << " ke inventory.\n";
            collectedCount++;
        }
    }

    if (collectedCount == 0) {
        std::cout << "[FURNACE] Belum ada item selesai di bagian terdepan antrean.\n";
    }
    return collectedCount;
}

void freeSmeltQueue(SmeltQueue& q) {
    SmeltJob dummy;
    while (dequeueSmeltJob(q, dummy)) {
    }
}