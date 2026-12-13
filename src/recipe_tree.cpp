#include "recipe_tree.h"
#include "stock.h"
#include <iostream>

using namespace std;

adrRecipe createRecipeNode(int recipeId, int outputItemId, const string& outputName, int outputQty, int requiredParentQty, bool unlocked) {
    return new RecipeNode{
        recipeId,
        outputItemId,
        outputName,
        outputQty,
        requiredParentQty,
        unlocked,
        nullptr,
        nullptr,
        nullptr
    };
}

void addChildRecipe(adrRecipe parent, adrRecipe child) {
    if (parent == nullptr || child == nullptr) return;
    child->parent = parent;

    if (parent->firstChild == nullptr) {
        parent->firstChild = child;
        return;
    }

    adrRecipe sibling = parent->firstChild;
    while (sibling->nextSibling != nullptr) {
        sibling = sibling->nextSibling;
    }
    sibling->nextSibling = child;
}

adrRecipe searchRecipeById(adrRecipe root, int recipeId) {
    if (root == nullptr) return nullptr;
    if (root->recipeId == recipeId) return root;

    adrRecipe foundChild = searchRecipeById(root->firstChild, recipeId);
    if (foundChild != nullptr) return foundChild;

    return searchRecipeById(root->nextSibling, recipeId);
}

void displayRecipeTree(adrRecipe node, int depth) {
    if (node == nullptr) return;

    for (int i = 0; i < depth; ++i) {
        cout << "   ";
    }
    cout << (depth > 0 ? "|-- " : "")
         << "[Resep #" << node->recipeId << "] "
         << node->outputName << " (x" << node->outputQty << ")"
         << " | Status: " << (node->unlocked ? "UNLOCKED" : "LOCKED");

    if (node->parent != nullptr) {
        cout << " | Butuh " << node->requiredParentQty << "x " << node->parent->outputName;
    }
    cout << "\n";

    adrRecipe child = node->firstChild;
    while (child != nullptr) {
        displayRecipeTree(child, depth + 1);
        child = child->nextSibling;
    }
}

void canCraftRecipe(adrRecipe target, adrStock stockHead, bool& valid, string& reason) {
    if (target == nullptr) {
        reason = "ID resep tidak ditemukan.";
        valid = false;
        return;
    }
    if (!target->unlocked) {
        reason = "Resep masih LOCKED. Craft resep induk terlebih dahulu.";
        valid = false;
        return;
    }
    if (target->parent == nullptr) {
        reason = "Item dasar (root) tidak dapat di-craft melalui resep turunan.";
        valid = false;
        return;
    }

    adrStock parentStock = findStockById(stockHead, target->parent->outputItemId);
    int available = (parentStock != nullptr) ? parentStock->data.quantity : 0;
    if (available < target->requiredParentQty) {
        reason = "Bahan " + target->parent->outputName + " kurang (punya " +
                 to_string(available) + ", butuh " + to_string(target->requiredParentQty) + ").";
        valid = false;
        return;
    }

    reason = "Siap di-craft.";
    valid = true;
}

void executeCraft(adrRecipe root, int recipeId, adrStock& stockHead) {
    adrRecipe target = searchRecipeById(root, recipeId);
    bool valid = false;
    string reason;
    canCraftRecipe(target, stockHead, valid, reason);
    if (!valid) {
        cout << "[GAGAL CRAFT] " << reason << "\n";
        return;
    }

    string parentCategory = (target->parent->outputItemId == 101) ? "Raw" : "Material";
    addOrUpdateStock(stockHead, target->parent->outputItemId, target->parent->outputName, parentCategory, -target->requiredParentQty);

    string category = (target->outputName.find("Pickaxe") != string::npos || target->outputName.find("Sword") != string::npos)
                          ? "Tool"
                          : "Material";
    addOrUpdateStock(stockHead, target->outputItemId, target->outputName, category, target->outputQty);

    adrRecipe child = target->firstChild;
    while (child != nullptr) {
        child->unlocked = true;
        child = child->nextSibling;
    }

    cout << "[BERHASIL CRAFT] Membuat " << target->outputQty << "x " << target->outputName << "!\n";
}

void freeRecipeTree(adrRecipe& node) {
    if (node == nullptr) return;

    adrRecipe first = node->firstChild;
    adrRecipe sibling = node->nextSibling;

    freeRecipeTree(first);
    freeRecipeTree(sibling);

    delete node;
    node = nullptr;
}
