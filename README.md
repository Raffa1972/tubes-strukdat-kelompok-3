# Pokémon FireRed – Party Management & Evolution Tree

## Deskripsi Proyek
Proyek ini merupakan simulasi berbasis console yang mengadaptasi dua mekanik dari Pokémon FireRed:
1. **Pokémon Party Management** untuk mengelola daftar Pokémon yang dibawa pemain.
2. **Pokémon Evolution Tree** untuk memperlihatkan dan mensimulasikan pilihan evolusi Eevee.

Proyek ini dibuat untuk Tugas Besar Struktur Data Semester Ganjil 2026/2027. Simulasi disederhanakan untuk menonjolkan penerapan struktur data, bukan menyalin keseluruhan game.

## Struktur Data yang Digunakan

### 1. Singly Linked List (Linier)
Digunakan untuk menyimpan anggota party. Setiap node menyimpan nama, tipe, level, dan pointer `next`.
- Insert: menambahkan Pokémon pada akhir party.
- Delete: menghapus Pokémon berdasarkan nomor urut.
- Search: mencari Pokémon berdasarkan nama.
- Update/Swap: menukar data dua node dan memperbarui data ketika evolusi berhasil.
- Traversal: menampilkan seluruh anggota dari `head` sampai `None`.
- Kapasitas party dibatasi maksimal 6 Pokémon.

Operasi node dan pointer diimplementasikan manual pada `structures/linked_list.py`.

### 2. N-ary Tree (Nonlinier)
Digunakan untuk menggambarkan evolusi Eevee di Pokémon FireRed. Node Eevee menjadi root dengan tiga anak:
- Vaporeon (Water Stone)
- Jolteon (Thunder Stone)
- Flareon (Fire Stone)

Tree menggunakan representasi `first_child` dan `next_sibling`, bukan list Python sebagai pengganti struktur Tree. Pencarian memakai Depth-First Search (DFS).

## Fitur
- Menambahkan Pokémon ke party.
- Menampilkan seluruh party.
- Mencari Pokémon dalam party.
- Menghapus Pokémon berdasarkan posisi.
- Menukar urutan dua Pokémon.
- Menampilkan pohon evolusi Eevee.
- Mencari Pokémon pada pohon evolusi.
- Menampilkan pilihan evolusi.
- Mengevolusikan Eevee yang ada di party dan memperbarui data party.

## Cara Menjalankan
Persyaratan: Python 3.10 atau lebih baru. Tidak membutuhkan library eksternal.

1. Unduh atau clone repository.
2. Buka folder proyek di VS Code.
3. Buka terminal pada folder proyek.
4. Jalankan:

```bash
python main.py
```

Pada Windows, jika perintah `python` tidak dikenali, coba:

```powershell
py main.py
```

## Struktur Folder

```text
Pokemon-Party-Management/
├── main.py
├── structures/
│   ├── __init__.py
│   ├── linked_list.py
│   └── evolution_tree.py
├── features/
│   ├── __init__.py
│   ├── party_management.py
│   └── evolution_management.py
├── docs/
│   ├── pseudocode.txt
│   └── catatan_perancangan.md
├── README.md
├── requirements.txt
└── .gitignore
```

## Anggota Kelompok
Isi nama dan identitas anggota kelompok sesuai kelompok resmi:
1. [Nama Anggota 1] – [NIM]
2. [Nama Anggota 2] – [NIM]
3. [Nama Anggota 3] – [NIM]

## Batasan dan Penyederhanaan
- Party maksimal berisi 6 Pokémon.
- Data hanya disimpan selama program berjalan.
- Pohon evolusi yang disimulasikan pada versi ini difokuskan pada Eevee dan tiga evolusinya yang tersedia di Pokémon FireRed.
- Penggunaan batu evolusi direpresentasikan melalui konfirmasi pengguna; inventaris batu tidak disimulasikan.
- Program ini merupakan model pembelajaran, bukan klaim mengenai implementasi internal asli Pokémon FireRed.

## Referensi
- Instruksi Tugas Besar Struktur Data Semester Ganjil 2026/2027, khususnya ketentuan struktur data, batasan scope, laporan, dan penilaian.
- Pokémon FireRed/LeafGreen sebagai sumber inspirasi mekanik Party Management dan evolusi Pokémon.
