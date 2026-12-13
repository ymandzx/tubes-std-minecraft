#ifndef RECIPE_TREE_H
#define RECIPE_TREE_H

#include "types.h"
#include <string>

using namespace std;

adrRecipe createRecipeNode(int recipeId, int outputItemId, const string& outputName, int outputQty, int requiredParentQty, bool unlocked);
void addChildRecipe(adrRecipe parent, adrRecipe child);
adrRecipe searchRecipeById(adrRecipe root, int recipeId);
void displayRecipeTree(adrRecipe node, int depth = 0);

// 2 Subprogram tambahan di luar operasi primitif untuk mekanik Crafting Tree
void canCraftRecipe(adrRecipe target, adrStock stockHead, bool& valid, string& reason);
void executeCraft(adrRecipe root, int recipeId, adrStock& stockHead);

void freeRecipeTree(adrRecipe& node);

#endif
