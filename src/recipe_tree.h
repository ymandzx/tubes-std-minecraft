#ifndef RECIPE_TREE_H
#define RECIPE_TREE_H

#include "types.h"
#include <string>

RecipeNode* createRecipeNode(int recipeId, int outputItemId, const std::string& outputName, int outputQty, int requiredParentQty, bool unlocked);
void addChildRecipe(RecipeNode* parent, RecipeNode* child);
RecipeNode* searchRecipeById(RecipeNode* root, int recipeId);
void displayRecipeTree(RecipeNode* node, int depth = 0);

// 2 Subprogram tambahan di luar operasi primitif untuk mekanik Crafting Tree
bool canCraftRecipe(RecipeNode* target, StockNode* stockHead, std::string& reason);
bool executeCraft(RecipeNode* root, int recipeId, StockNode*& stockHead);

void freeRecipeTree(RecipeNode*& node);

#endif