# Minecraft Console Simulator (Crafting Tree & Furnace Queue)

Tugas Besar Mata Kuliah **Struktur Data** — Semester Ganjil 2026/2027  
Program Studi S1 Sains Data — Telkom University

## Identitas Mahasiswa
- **Nama:** Ayman Zakii
- **NIM:** 103052500027
- **Kelas:** DS-49-01 (Mandiri)

## Deskripsi Proyek
Aplikasi simulasi berbasis *console* (C++17) yang mereplikasi siklus produksi item pada gim **Minecraft** menggunakan implementasi Abstract Data Type (ADT) dan manipulasi pointer manual (`new`/`delete`) tanpa kontainer STL (`std::vector`, `std::list`, `std::queue`), serta menerapkan `using namespace std;` di seluruh modul.

## Struktur Data yang Digunakan
1. **Singly Linked List (`StockNode*`)** — Mengelola *Inventory / Item Stock* secara dinamis (tambah, cari, perbarui kuantitas, hapus, tampilkan).
2. **N-ary Tree (`RecipeNode*`, First-Child / Next-Sibling)** — Merepresentasikan hierarki *Crafting Recipe Tree*, validasi status `unlocked`, kecukupan bahan di inventori, dan pembukaan resep turunan.
3. **FIFO Queue (`SmeltQueue` / `SmeltJob*`)** — Mengelola antrean *Furnace Smelting* berbasis *tick* secara berurutan dari `front` ke `rear`.

## Fitur Utama
- Melihat seluruh stok item pada *Inventory* (`displayAllStock`)
- Menambah *raw material* ke stok (`addOrUpdateStock`)
- Melihat hierarki *Crafting Recipe Tree* (`displayRecipeTree`)
- Melakukan *crafting* item dengan validasi `unlocked` & kecukupan bahan (`canCraftRecipe`, `executeCraft`)
- Memasukkan bahan mentah ke *Furnace Queue* (`enqueueSmeltJob`)
- Memajukan waktu pembakaran berbasis *tick* (`advanceSmeltingTicks`)
- Mengambil hasil pembakaran yang selesai ke *Inventory* (`collectFinishedSmelt`)

## Cara Menjalankan Program
Pastikan compiler C++17 (`g++`) sudah terpasang, lalu jalankan perintah berikut dari root repository:

```bash
g++ -std=c++17 -Wall -Wextra src/*.cpp -o minecraft_sim
./minecraft_sim
```
