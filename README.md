# Minecraft Console Simulator (C++ Data Structures)

Simulasi berbasis konsol (CLI) yang mengadaptasi mekanik *crafting* dan *furnace smelting* dari gim **Minecraft**. Proyek ini dikembangkan menggunakan **C++17** dengan implementasi struktur data dan *Abstract Data Type* (ADT) secara manual (menggunakan *pointer* dan alokasi memori dinamis) tanpa memanfaatkan kontainer bawaan STL (`std::vector`, `std::list`, `std::queue`, dll.).

---

## Deskripsi & Implementasi Struktur Data

Aplikasi ini mengintegrasikan tiga struktur data utama yang saling terhubung:

### 1. Inventory / Item Stock — *Singly Linked List* (`src/stock.h`, `src/stock.cpp`)
Menyimpan dan mengelola daftar seluruh item yang dimiliki pemain secara dinamis.
* **Operasi Primitif:** `initStock`, `findStockById`, `addOrUpdateStock`, `deleteStockById`, `displayAllStock`, dan `freeStock`.
* **Atribut Data:** ID Item, Nama Item, Kategori (`Raw`, `Material`, `Tool`, `Smelted`), dan Jumlah Stok.

### 2. Crafting Recipe Tree — *N-ary Tree (First-Child / Next-Sibling)* (`src/recipe_tree.h`, `src/recipe_tree.cpp`)
Merepresentasikan pohon hierarki resep *crafting* mulai dari bahan dasar (*root*) hingga perkakas turunan.
* **Operasi Primitif:** `createRecipeNode`, `addChildRecipe`, `searchRecipeById`, `displayRecipeTree`, dan `freeRecipeTree`.
* **Mekanik Tambahan:**
  * `canCraftRecipe`: Memvalidasi status *unlock* resep serta kecukupan stok bahan induk di inventori.
  * `executeCraft`: Mengurangi stok bahan induk, menambahkan item hasil *craft* ke inventori, dan membuka status (*unlock*) seluruh resep anak secara otomatis.

### 3. Furnace Smelting Queue — *FIFO Queue* (`src/smelt_queue.h`, `src/smelt_queue.cpp`)
Mengelola antrean proses pembakaran bahan mentah (*smelting*) dengan prinsip *First-In, First-Out* (FIFO) berbasis sistem waktu *tick*.
* **Operasi Primitif:** `initSmeltQueue`, `isQueueEmpty`, `enqueueSmeltJob`, `dequeueSmeltJob`, `displaySmeltQueue`, dan `freeSmeltQueue`.
* **Mekanik Tambahan:**
  * `advanceSmeltingTicks`: Memajukan waktu pembakaran secara berurutan mulai dari antrean terdepan hingga sisa *tick* habis.
  * `collectFinishedSmelt`: Mengeluarkan (*dequeue*) pekerjaan pembakaran yang sudah selesai dari bagian terdepan antrean dan memasukkan hasilnya ke inventori.

---

## Struktur Direktori Proyek

```text
tubes-std-minecraft/
├── .gitignore
├── README.md
└── src/
    ├── types.h          # Definisi struct ItemStock, StockNode, RecipeNode, dan SmeltJob
    ├── stock.h          # Deklarasi ADT Singly Linked List Inventory
    ├── stock.cpp        # Implementasi ADT Singly Linked List Inventory
    ├── recipe_tree.h    # Deklarasi ADT N-ary Recipe Tree & mekanik crafting
    ├── recipe_tree.cpp  # Implementasi ADT N-ary Recipe Tree & mekanik crafting
    ├── smelt_queue.h    # Deklarasi ADT FIFO Furnace Queue & mekanik smelting
    ├── smelt_queue.cpp  # Implementasi ADT FIFO Furnace Queue & mekanik smelting
    └── main.cpp         # Antarmuka menu konsol & integrasi seluruh modul

```
## Anggota
1. Ayman Zakii (103052500027)
