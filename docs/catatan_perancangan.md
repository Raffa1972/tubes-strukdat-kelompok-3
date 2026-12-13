# Catatan Perancangan dan Pemetaan Ketentuan

## Pemetaan terhadap instruksi tugas besar
- Aplikasi console: dipenuhi melalui `main.py` dan menu input pengguna.
- Minimal satu struktur data linier: Singly Linked List pada `structures/linked_list.py`.
- Minimal satu struktur data nonlinier: N-ary Tree pada `structures/evolution_tree.py`.
- Minimal satu mekanik game: Party Management dan Evolution Tree.
- Operasi data: insert, delete, search, update/swap, traversal.
- Subprogram fitur: dipisah dalam modul `features/`.
- Penyimpanan: data berada di memori selama program berjalan.

## Subprogram utama
Party Management:
1. `tambah_pokemon`
2. `hapus_pokemon`
3. `tukar_urutan`
4. `cari_pokemon`
5. `menu_party`

Evolution Tree:
1. `tampilkan_pohon`
2. `cari_pokemon_pada_pohon`
3. `tampilkan_pilihan_evolusi`
4. `proses_evolusi`
5. `menu_evolusi`

## Batasan simulasi
Evolusi Eevee disederhanakan menjadi pilihan menggunakan Water Stone, Thunder Stone, atau Fire Stone. Program meminta konfirmasi pengguna, tetapi tidak mengelola jumlah batu dalam inventaris.
