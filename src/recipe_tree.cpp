#include "recipe_tree.h"
#include "stock.h"
#include <iostream>

RecipeNode* createRecipeNode(int recipeId, int outputItemId, const std::string& outputName, int outputQty, int requiredParentQty, bool unlocked) {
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

void addChildRecipe(RecipeNode* parent, RecipeNode* child) {
    if (parent == nullptr || child == nullptr) return;
    child->parent = parent;

    if (parent->firstChild == nullptr) {
        parent->firstChild = child;
        return;
    }

    RecipeNode* sibling = parent->firstChild;
    while (sibling->nextSibling != nullptr) {
        sibling = sibling->nextSibling;
    }
    sibling->nextSibling = child;
}

RecipeNode* searchRecipeById(RecipeNode* root, int recipeId) {
    if (root == nullptr) return nullptr;
    if (root->recipeId == recipeId) return root;

    RecipeNode* foundChild = searchRecipeById(root->firstChild, recipeId);
    if (foundChild != nullptr) return foundChild;

    return searchRecipeById(root->nextSibling, recipeId);
}

void displayRecipeTree(RecipeNode* node, int depth) {
    if (node == nullptr) return;

    for (int i = 0; i < depth; ++i) {
        std::cout << "   ";
    }
    std::cout << (depth > 0 ? "|-- " : "")
              << "[Resep #" << node->recipeId << "] "
              << node->outputName << " (x" << node->outputQty << ")"
              << " | Status: " << (node->unlocked ? "UNLOCKED" : "LOCKED");

    if (node->parent != nullptr) {
        std::cout << " | Butuh " << node->requiredParentQty << "x " << node->parent->outputName;
    }
    std::cout << "\n";

    RecipeNode* child = node->firstChild;
    while (child != nullptr) {
        displayRecipeTree(child, depth + 1);
        child = child->nextSibling;
    }
}

bool canCraftRecipe(RecipeNode* target, StockNode* stockHead, std::string& reason) {
    if (target == nullptr) {
        reason = "ID resep tidak ditemukan.";
        return false;
    }
    if (!target->unlocked) {
        reason = "Resep masih LOCKED. Craft resep induk terlebih dahulu.";
        return false;
    }
    if (target->parent == nullptr) {
        reason = "Item dasar (root) tidak dapat di-craft melalui resep turunan.";
        return false;
    }

    StockNode* parentStock = findStockById(stockHead, target->parent->outputItemId);
    int available = (parentStock != nullptr) ? parentStock->data.quantity : 0;
    if (available < target->requiredParentQty) {
        reason = "Bahan " + target->parent->outputName + " kurang (punya " +
                 std::to_string(available) + ", butuh " + std::to_string(target->requiredParentQty) + ").";
        return false;
    }

    reason = "Siap di-craft.";
    return true;
}

bool executeCraft(RecipeNode* root, int recipeId, StockNode*& stockHead) {
    RecipeNode* target = searchRecipeById(root, recipeId);
    std::string reason;
    if (!canCraftRecipe(target, stockHead, reason)) {
        std::cout << "[GAGAL CRAFT] " << reason << "\n";
        return false;
    }

    std::string parentCategory = (target->parent->outputItemId == 101) ? "Raw" : "Material";
    addOrUpdateStock(stockHead, target->parent->outputItemId, target->parent->outputName, parentCategory, -target->requiredParentQty);

    std::string category = (target->outputName.find("Pickaxe") != std::string::npos || target->outputName.find("Sword") != std::string::npos)
                               ? "Tool"
                               : "Material";
    addOrUpdateStock(stockHead, target->outputItemId, target->outputName, category, target->outputQty);

    RecipeNode* child = target->firstChild;
    while (child != nullptr) {
        child->unlocked = true;
        child = child->nextSibling;
    }

    std::cout << "[BERHASIL CRAFT] Membuat " << target->outputQty << "x " << target->outputName << "!\n";
    return true;
}

void freeRecipeTree(RecipeNode*& node) {
    if (node == nullptr) return;

    RecipeNode* first = node->firstChild;
    RecipeNode* sibling = node->nextSibling;

    freeRecipeTree(first);
    freeRecipeTree(sibling);

    delete node;
    node = nullptr;
}