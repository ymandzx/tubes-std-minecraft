#ifndef TYPES_H
#define TYPES_H

#include <string>

struct ItemStock {
    int itemId;
    std::string name;
    std::string category;
    int quantity;
};

struct StockNode {
    ItemStock data;
    StockNode* next;
};

struct RecipeNode {
    int recipeId;
    int outputItemId;
    std::string outputName;
    int outputQty;
    int requiredParentQty;
    bool unlocked;

    RecipeNode* parent;
    RecipeNode* firstChild;
    RecipeNode* nextSibling;
};

struct SmeltJob {
    int jobId;
    int inputItemId;
    std::string inputName;
    int outputItemId;
    std::string outputName;
    int totalTicks;
    int remainingTicks;
    bool isCompleted;
    SmeltJob* next;
};

#endif