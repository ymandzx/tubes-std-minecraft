#ifndef TYPES_H
#define TYPES_H

#include <string>

using namespace std;

typedef struct ItemStock {
    int itemId;
    string name;
    string category;
    int quantity;
} ItemStock;

typedef struct StockNode* adrStock;
typedef struct StockNode {
    ItemStock data;
    adrStock next;
} StockNode;

typedef struct RecipeNode* adrRecipe;
typedef struct RecipeNode {
    int recipeId;
    int outputItemId;
    string outputName;
    int outputQty;
    int requiredParentQty;
    bool unlocked;

    adrRecipe parent;
    adrRecipe firstChild;
    adrRecipe nextSibling;
} RecipeNode;

typedef struct SmeltJob* adrSmelt;
typedef struct SmeltJob {
    int jobId;
    int inputItemId;
    string inputName;
    int outputItemId;
    string outputName;
    int totalTicks;
    int remainingTicks;
    bool isCompleted;
    adrSmelt next;
} SmeltJob;

#endif
