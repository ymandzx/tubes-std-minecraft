#include "stock.h"
#include "recipe_tree.h"
#include "smelt_queue.h"
#include <iostream>
#include <limits>

using namespace std;

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readValidInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            return value;
        }
        cout << "Input harus berupa angka. Silakan coba lagi.\n";
        clearInputBuffer();
    }
}

adrRecipe buildInitialRecipeTree() {
    adrRecipe oakLog = createRecipeNode(1, 101, "Oak Log", 1, 0, true);
    adrRecipe planks = createRecipeNode(2, 102, "Oak Planks", 4, 1, true);
    adrRecipe stick = createRecipeNode(3, 103, "Stick", 4, 1, false);
    adrRecipe craftingTable = createRecipeNode(4, 104, "Crafting Table", 1, 2, false);
    adrRecipe woodenPickaxe = createRecipeNode(5, 105, "Wooden Pickaxe", 1, 2, false);

    addChildRecipe(stick, woodenPickaxe);
    addChildRecipe(planks, stick);
    addChildRecipe(planks, craftingTable);
    addChildRecipe(oakLog, planks);

    return oakLog;
}

int main() {
    adrStock stockHead;
    initStock(stockHead);

    SmeltQueue furnaceQueue;
    initSmeltQueue(furnaceQueue);

    adrRecipe recipeRoot = buildInitialRecipeTree();

    addOrUpdateStock(stockHead, 101, "Oak Log", "Raw", 5);
    addOrUpdateStock(stockHead, 201, "Raw Iron", "Raw", 3);
    addOrUpdateStock(stockHead, 202, "Raw Porkchop", "Raw", 2);

    int choice = -1;
    while (choice != 0) {
        cout << "\n========================================\n";
        cout << "                MINECRAFT   \n";
        cout << "========================================\n";
        cout << "1. Lihat Inventory / Stok Item\n";
        cout << "2. Tambah Raw Material ke Stok\n";
        cout << "3. Lihat Crafting Recipe Tree\n";
        cout << "4. Craft Item (berdasarkan Recipe ID)\n";
        cout << "5. Masukkan Item ke Furnace Queue\n";
        cout << "6. Majukan Waktu Furnace (Advance Ticks)\n";
        cout << "7. Ambil Hasil Smelt yang Selesai\n";
        cout << "0. Keluar\n";

        choice = readValidInt("Pilihan: ");

        switch (choice) {
            case 1:
                displayAllStock(stockHead);
                break;
            case 2: {
                cout << "Pilih item raw:\n";
                cout << "1. Oak Log (ID 101)\n";
                cout << "2. Raw Iron (ID 201)\n";
                cout << "3. Raw Porkchop (ID 202)\n";
                int itemChoice = readValidInt("Pilihan item: ");
                int qty = readValidInt("Jumlah: ");
                if (qty <= 0) {
                    cout << "Jumlah harus lebih dari 0.\n";
                    break;
                }
                if (itemChoice == 1) addOrUpdateStock(stockHead, 101, "Oak Log", "Raw", qty);
                else if (itemChoice == 2) addOrUpdateStock(stockHead, 201, "Raw Iron", "Raw", qty);
                else if (itemChoice == 3) addOrUpdateStock(stockHead, 202, "Raw Porkchop", "Raw", qty);
                else cout << "Pilihan item tidak dikenal.\n";
                break;
            }
            case 3:
                cout << "\n=== CRAFTING RECIPE TREE (N-ARY) ===\n";
                displayRecipeTree(recipeRoot);
                break;
            case 4: {
                int recipeId = readValidInt("Masukkan Recipe ID yang ingin di-craft: ");
                executeCraft(recipeRoot, recipeId, stockHead);
                break;
            }
            case 5: {
                cout << "Pilih item untuk dibakar:\n";
                cout << "1. Raw Iron -> Iron Ingot (4 ticks)\n";
                cout << "2. Raw Porkchop -> Cooked Porkchop (3 ticks)\n";
                int smeltChoice = readValidInt("Pilihan: ");
                if (smeltChoice == 1) {
                    enqueueSmeltJob(furnaceQueue, stockHead, 201, "Raw Iron", 301, "Iron Ingot", 4);
                } else if (smeltChoice == 2) {
                    enqueueSmeltJob(furnaceQueue, stockHead, 202, "Raw Porkchop", 302, "Cooked Porkchop", 3);
                } else {
                    cout << "Pilihan tidak dikenal.\n";
                }
                break;
            }
            case 6: {
                int ticks = readValidInt("Masukkan jumlah tick yang ingin dilewati: ");
                advanceSmeltingTicks(furnaceQueue, ticks);
                break;
            }
            case 7:
                collectFinishedSmelt(furnaceQueue, stockHead);
                break;
            case 0:
                cout << "Keluar dari simulasi. Membersihkan memori...\n";
                break;
            default:
                cout << "Menu tidak tersedia.\n";
                break;
        }
    }

    freeSmeltQueue(furnaceQueue);
    freeRecipeTree(recipeRoot);
    freeStock(stockHead);

    return 0;
}
