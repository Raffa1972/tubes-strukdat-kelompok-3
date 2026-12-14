# Pokemon FireRed — Trainer Fieldbook V5

Tubes Struktur Data Kelompok 3. C++17, HTTP server lokal, HTML/CSS dirender oleh C++.

## Fitur
- Party (Singly Linked List): tambah, hapus, cari, tukar posisi, maksimal 6.
- Fusion: 8 elemen, 13 resep dengan std::map; N-ary Tree dan DFS untuk deteksi duplikasi.
- Inventori std::vector, pemasangan kekuatan dan penyimpanan inventory.txt.
- V5: party.txt menyimpan nama, tipe, level, dan urutan setelah setiap perubahan berhasil. File kosong berarti party kosong. File rusak ditolak saat startup agar tidak tertimpa. Penulisan party menggunakan file sementara lalu penggantian file tujuan; perubahan RAM dibatalkan bila penyimpanan gagal.

## Windows
Tutup server lama dengan Ctrl+C. Jalankan run_windows.bat dari folder ini, atau:
```
g++ -std=c++17 -O2 main.cpp -o pokemon.exe -lws2_32
.\pokemon.exe
```
Buka http://127.0.0.1:8080. Jalankan run_tunnel.bat di terminal lain jika memerlukan HTTPS sementara (cloudflared harus terpasang). Bagikan URL baru. Kedua proses harus tetap hidup. Quick Tunnel tidak menjamin uptime. Pengunjung berbagi state; jangan masukkan data pribadi.

## Migrasi dari V4
Backup inventory.txt bila ada, lalu salin ke folder ini. Data party yang dahulu hanya ada di RAM tidak bisa dipulihkan dari ZIP. Pada startup pertama tanpa party.txt, tiga Pokemon default dibuat. Setelah itu perubahan party dipulihkan saat restart. Jangan hapus party.txt atau inventory.txt. Untuk kembali ke default secara manual, hentikan server dan pindahkan kedua file data ke folder backup sebelum menjalankan ulang. Tidak ada tombol reset baru.

## GitHub
Paket hanya berisi versi C++ final. Prototipe Python/HTML tidak dibutuhkan untuk menjalankan aplikasi. Simpan riwayat proyek di Git atau backup. Jika ingin mempertahankan URL repository dan konfigurasi Render lama, salin file paket ini ke Pokemon_FireRed_Fieldbook_V4/Pokemon_CPP (nama folder boleh tetap V4) dan commit perubahan. Jangan timpa file data. Jangan hapus .git. File runtime diabaikan oleh Git.

## Linux / Docker
`g++ -std=c++17 -O2 main.cpp -o pokemon` lalu `./pokemon`.
Dockerfile tersedia; PORT default 8080, PUBLIC_BIND=1 mengaktifkan bind semua interface. Penyimpanan file dalam container membutuhkan volume agar bertahan setelah container diganti. Docker belum diuji. Server lokal bind loopback secara default.

## Verifikasi
Kompilasi dan pengujian HTTP Linux: tambah, hapus, swap, equip, restart, inventori/duplikasi, party kosong dan penolakan file rusak. Windows dan Docker perlu diuji langsung. Desain serta algoritma utama V4 dipertahankan. Penyimpanan inventori menggunakan mekanisme lama; bukan database multi-user.
