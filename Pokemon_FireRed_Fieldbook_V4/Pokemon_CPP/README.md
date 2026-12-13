# Pokémon FireRed — Fusion Lab (C++17)
Revisi evaluasi laporan 2. Server HTTP lokal dan seluruh logika aplikasi ditulis dalam C++17, tanpa Python, JavaScript atau file HTML terpisah. Browser menerima markup HTML/CSS yang dihasilkan C++.

## Windows (MinGW-w64)
Pastikan `g++ --version` berhasil di terminal VS Code. Buka folder proyek, jalankan `run_windows.bat` atau perintah PowerShell:
```
g++ -std=c++17 -O2 main.cpp -o pokemon.exe -lws2_32
.\pokemon.exe
```
Buka http://127.0.0.1:8080. Hentikan dengan Ctrl+C.

## Linux / macOS
```
g++ -std=c++17 -O2 main.cpp -o pokemon
./pokemon
```
Alternatif: `cmake -S . -B build` lalu `cmake --build build`.

## Demonstrasi
1. Party Management: tambah, hapus, cari, tukar posisi (indeks 0–5). Maksimal 6 Pokémon.
2. Evolution Tree: pilih Pikachu, Api dan Air, klik Cari kombinasi. Hasil Pikachu · Uap.
3. Simpan ke inventori. Tree bertambah: Fusion Lab > Pikachu > Air+Api > Uap.
4. Inventori: Pasang ke party atau Hapus. Penyimpanan inventori menggunakan inventory.txt di folder kerja; party kembali ke kondisi awal setelah server restart.
5. Katalog: cari nama elemen atau hasil, misalnya Uap. Ada 8 elemen dan 13 resep; pasangan tidak terdaftar ditolak. Urutan elemen tidak memengaruhi hasil.

## Struktur data
Singly linked list dengan unique_ptr untuk party; N-ary tree dan DFS untuk cek kombinasi yang sudah tersimpan; map untuk lookup resep; vector untuk inventori. Kombinasi adalah aturan fan-made proyek, bukan evolusi resmi Pokémon. Tree baru menggantikan pohon Eevee lama. Semua Pokémon dalam party boleh mencoba resep yang sama.

Server sederhana untuk demo lokal satu pengguna, bukan deployment publik. Tidak ada autentikasi atau TLS. Windows belum diuji secara langsung.

## Fieldbook UI
Redesain antarmuka: sidebar, palet krem-merah, ilustrasi pixel SVG lokal, katalog resep dengan tombol Coba. Tidak memerlukan internet atau aset eksternal.
