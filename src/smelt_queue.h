#ifndef SMELT_QUEUE_H
#define SMELT_QUEUE_H

#include "types.h"
#include <string>

using namespace std;

typedef struct SmeltQueue {
    adrSmelt front;
    adrSmelt rear;
    int nextJobId;
} SmeltQueue;

void initSmeltQueue(SmeltQueue& q);
bool isQueueEmpty(const SmeltQueue& q);
void enqueueSmeltJob(SmeltQueue& q, adrStock& stockHead, int inputItemId, const string& inputName, int outputItemId, const string& outputName, int totalTicks);
void dequeueSmeltJob(SmeltQueue& q, SmeltJob& removedJob, bool& success);
void displaySmeltQueue(const SmeltQueue& q);

// 2 Subprogram tambahan di luar operasi primitif untuk mekanik Furnace Queue
void advanceSmeltingTicks(SmeltQueue& q, int ticks);
void collectFinishedSmelt(SmeltQueue& q, adrStock& stockHead);

void freeSmeltQueue(SmeltQueue& q);

#endif
