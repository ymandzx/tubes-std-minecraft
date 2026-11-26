#ifndef SMELT_QUEUE_H
#define SMELT_QUEUE_H

#include "types.h"
#include <string>

struct SmeltQueue {
    SmeltJob* front;
    SmeltJob* rear;
    int nextJobId;
};

void initSmeltQueue(SmeltQueue& q);
bool isQueueEmpty(const SmeltQueue& q);
bool enqueueSmeltJob(SmeltQueue& q, StockNode*& stockHead, int inputItemId, const std::string& inputName, int outputItemId, const std::string& outputName, int totalTicks);
bool dequeueSmeltJob(SmeltQueue& q, SmeltJob& removedJob);
void displaySmeltQueue(const SmeltQueue& q);

// 2 Subprogram tambahan di luar operasi primitif untuk mekanik Furnace Queue
void advanceSmeltingTicks(SmeltQueue& q, int ticks);
int collectFinishedSmelt(SmeltQueue& q, StockNode*& stockHead);

void freeSmeltQueue(SmeltQueue& q);

#endif