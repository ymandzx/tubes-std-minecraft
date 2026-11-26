#include "stock.h"
#include "recipe_tree.h"
#include "smelt_queue.h"
#include <iostream>
#include <limits>

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

RecipeNode* buildInitialRecipeTree() {
    RecipeNode* oakLog = createRecipeNode(1, 101, "Oak Log", 1, 0, true);
    RecipeNode* planks = createRecipeNode(2, 102, "Oak Planks", 4, 1, true);
    RecipeNode* stick = createRecipeNode(3, 103, "Stick", 4, 1, false);
    RecipeNode* craftingTable = createRecipeNode(4, 104, "Crafting Table", 1, 2, false);
    RecipeNode* woodenPickaxe = createRecipeNode(5, 105, "Wooden Pickaxe", 1, 2, false);

    addChildRecipe(stick, woodenPickaxe);
    addChildRecipe(planks, stick);
    addChildRecipe(planks, craftingTable);
    addChildRecipe(oakLog, planks);

    return oakLog;
}

int main() {
    StockNode* stockHead;
    initStock(stockHead);

    SmeltQueue furnaceQueue;
    initSmeltQueue(furnaceQueue);

    RecipeNode* recipeRoot = buildInitialRecipeTree();

    addOrUpdateStock(stockHead, 101, "Oak Log", "Raw", 5);
    addOrUpdateStock(stockHead, 201, "Raw Iron", "Raw", 3);
    addOrUpdateStock(stockHead, 202, "Raw Porkchop", "Raw", 2);

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n========================================\n";
        std::cout << "   MINECRAFT CONSOLE SIMULATOR (C++ DS)   \n";
        std::cout << "========================================\n";
        std::cout << "1. Lihat Inventory / Stok Item\n";
        std::cout << "2. Tambah Raw Material ke Stok\n";
        std::cout << "3. Lihat Crafting Recipe Tree\n";
        std::cout << "4. Craft Item (berdasarkan Recipe ID)\n";
        std::cout << "5. Masukkan Item ke Furnace Queue\n";
        std::cout << "6. Majukan Waktu Furnace (Advance Ticks)\n";
        std::cout << "7. Ambil Hasil Smelt yang Selesai\n";
        std::cout << "0. Keluar\n";
        std::cout << "Pilihan: ";

        if (!(std::cin >> choice)) {
            std::cout << "Input harus berupa angka.\n";
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1:
                displayAllStock(stockHead);
                break;
            case 2: {
                int itemChoice, qty;
                std::cout << "Pilih item raw:\n";
                std::cout << "1. Oak Log (ID 101)\n";
                std::cout << "2. Raw Iron (ID 201)\n";
                std::cout << "3. Raw Porkchop (ID 202)\n";
                std::cout << "Pilihan item & jumlah (pisahkan spasi/enter): ";
                if (!(std::cin >> itemChoice) || !(std::cin >> qty) || qty <= 0) {
                    std::cout << "Input tidak valid.\n";
                    clearInputBuffer();
                    break;
                }
                if (itemChoice == 1) addOrUpdateStock(stockHead, 101, "Oak Log", "Raw", qty);
                else if (itemChoice == 2) addOrUpdateStock(stockHead, 201, "Raw Iron", "Raw", qty);
                else if (itemChoice == 3) addOrUpdateStock(stockHead, 202, "Raw Porkchop", "Raw", qty);
                else std::cout << "Pilihan item tidak dikenal.\n";
                break;
            }
            case 3:
                std::cout << "\n=== CRAFTING RECIPE TREE (N-ARY) ===\n";
                displayRecipeTree(recipeRoot);
                break;
            case 4: {
                int recipeId;
                std::cout << "Masukkan Recipe ID yang ingin di-craft: ";
                if (!(std::cin >> recipeId)) {
                    std::cout << "ID harus berupa angka.\n";
                    clearInputBuffer();
                    break;
                }
                executeCraft(recipeRoot, recipeId, stockHead);
                break;
            }
            case 5: {
                int smeltChoice;
                std::cout << "Pilih item untuk dibakar:\n";
                std::cout << "1. Raw Iron -> Iron Ingot (4 ticks)\n";
                std::cout << "2. Raw Porkchop -> Cooked Porkchop (3 ticks)\n";
                std::cout << "Pilihan: ";
                if (!(std::cin >> smeltChoice)) {
                    std::cout << "Input tidak valid.\n";
                    clearInputBuffer();
                    break;
                }
                if (smeltChoice == 1) {
                    enqueueSmeltJob(furnaceQueue, stockHead, 201, "Raw Iron", 301, "Iron Ingot", 4);
                } else if (smeltChoice == 2) {
                    enqueueSmeltJob(furnaceQueue, stockHead, 202, "Raw Porkchop", 302, "Cooked Porkchop", 3);
                } else {
                    std::cout << "Pilihan tidak dikenal.\n";
                }
                break;
            }
            case 6: {
                int ticks;
                std::cout << "Masukkan jumlah tick yang ingin dilewati: ";
                if (!(std::cin >> ticks)) {
                    std::cout << "Tick harus berupa angka.\n";
                    clearInputBuffer();
                    break;
                }
                advanceSmeltingTicks(furnaceQueue, ticks);
                break;
            }
            case 7:
                collectFinishedSmelt(furnaceQueue, stockHead);
                break;
            case 0:
                std::cout << "Keluar dari simulasi. Membersihkan memori...\n";
                break;
            default:
                std::cout << "Menu tidak tersedia.\n";
                break;
        }
    }

    freeSmeltQueue(furnaceQueue);
    freeRecipeTree(recipeRoot);
    freeStock(stockHead);

    return 0;
}