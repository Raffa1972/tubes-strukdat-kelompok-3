# Pokémon FireRed – Trainer Fieldbook V5

**Tugas Besar Struktur Data Kelompok 3**  
Aplikasi web lokal untuk mengelola party Pokémon dan menggabungkan elemen menggunakan C++17.

## 1. Gambaran singkat

Program dijalankan melalui terminal, lalu membuka server lokal. Pengguna mengakses aplikasi melalui browser di alamat:

`http://127.0.0.1:8080`

Logika program dan server ditulis menggunakan C++. Tampilan halaman dibuat dengan HTML dan CSS yang disiapkan langsung dari file `main.cpp`.

## 2. Fitur aplikasi

- **Party Management:** menambah, menghapus, mencari, dan menukar posisi Pokémon. Kapasitas party maksimal enam Pokémon.
- **Element Fusion:** memilih satu Pokémon dan dua elemen untuk melihat hasil kombinasi.
- **Evolution Tree:** menampilkan susunan Pokémon, pasangan elemen, dan hasil kombinasi yang sudah disimpan.
- **Inventori:** menyimpan, memasang, dan menghapus kekuatan hasil kombinasi.
- **Penyimpanan data:** party disimpan di `party.txt`, sedangkan hasil kombinasi disimpan di `inventory.txt`.

Catatan: kombinasi elemen merupakan fitur kreasi proyek, bukan mekanik resmi Pokémon FireRed.

## 3. Struktur data yang digunakan

| Struktur data | Penggunaan dalam program | Penjelasan sederhana |
|---|---|---|
| Singly Linked List | Party Pokémon | Setiap Pokémon disimpan dalam node yang menunjuk ke node berikutnya. |
| N-ary Tree | Evolution/Fusion Tree | Satu node dapat memiliki banyak cabang untuk menyusun hasil kombinasi. |
| Map | Daftar resep elemen | Menyimpan pasangan elemen dan hasilnya agar pencarian resep lebih teratur. |
| Vector | Inventori | Menyimpan daftar hasil kombinasi yang jumlahnya dapat bertambah atau berkurang. |

## 4. Isi folder

- `main.cpp` – kode utama aplikasi, sudah diberi komentar penjelasan Bahasa Indonesia.
- `CMakeLists.txt` – konfigurasi jika ingin membangun program menggunakan CMake.
- `run_windows.bat` – cara praktis untuk compile dan menjalankan aplikasi di Windows.
- `run_tunnel.bat` – pilihan tambahan untuk membuat tautan sementara melalui Cloudflare Tunnel.
- `Dockerfile` dan `.dockerignore` – konfigurasi untuk menjalankan aplikasi melalui Docker.
- `.gitignore` – mencegah file hasil compile dan file data lokal ikut masuk ke Git.
- `PENJELASAN_KODE.md` – penjelasan alur program dan kode dengan bahasa sederhana.
- `PEMBAGIAN_ANGGOTA.md` – contoh pembagian bagian kode untuk tiga anggota kelompok.

File `pokemon.exe` tidak disertakan karena dapat dibuat ulang dari `main.cpp`. File `main.cpp.bak` juga tidak diperlukan untuk menjalankan versi final. File data `party.txt` dan `inventory.txt` akan dibuat otomatis ketika dibutuhkan; jangan menghapusnya jika ingin mempertahankan data yang sudah tersimpan.

## 5. Cara menjalankan di Windows / VS Code

Pastikan MinGW-w64 atau GCC sudah terpasang dan perintah `g++` dapat dipanggil dari terminal.

1. Buka folder `Pokemon_FireRed_Fieldbook_V5` di VS Code.
2. Pilih **Terminal → New Terminal**.
3. Pastikan terminal berada di folder yang berisi `main.cpp`. Periksa dengan:

   ```powershell
   Get-ChildItem
   ```

4. Periksa compiler:

   ```powershell
   g++ --version
   ```

5. Compile program:

   ```powershell
   g++ -std=c++17 -O2 main.cpp -o pokemon.exe -lws2_32
   ```

6. Jika proses compile berhasil, jalankan:

   ```powershell
   .\pokemon.exe
   ```

7. Buka browser dan akses `http://127.0.0.1:8080`.

Untuk menghentikan server, kembali ke terminal dan tekan **Ctrl + C**.

### Cara lebih praktis

Klik dua kali `run_windows.bat`, atau jalankan file tersebut dari terminal:

```powershell
.\run_windows.bat
```

File batch akan memeriksa compiler, melakukan compile, lalu menjalankan program.

## 6. Cara menjalankan di Linux

```bash
g++ -std=c++17 -O2 main.cpp -o pokemon
./pokemon
```

Kemudian buka `http://127.0.0.1:8080` di browser.

## 7. File data dan keamanan

- `party.txt` menyimpan daftar Pokémon, tipe, level, dan urutannya.
- `inventory.txt` menyimpan hasil kombinasi elemen.
- Kedua file tersebut dibuat di folder kerja tempat program dijalankan.
- Jika ingin mempertahankan progres, jangan menghapus kedua file tersebut.
- Secara default server hanya menerima koneksi dari komputer sendiri.
- Jangan memasukkan informasi pribadi. Jika memakai tunnel, orang yang memiliki tautannya dapat mengakses aplikasi selama server dan tunnel aktif.

## 8. Catatan pengembangan

- Versi bahasa: C++17.
- Di Windows, program membutuhkan library Winsock melalui opsi `-lws2_32`.
- Port bawaan: 8080. Jika port tersebut sedang digunakan aplikasi lain, hentikan aplikasi tersebut sebelum menjalankan program.
- `run_tunnel.bat` hanya diperlukan jika aplikasi ingin dibagikan melalui tautan sementara. Cloudflared harus sudah terpasang.
- Dockerfile disediakan untuk kebutuhan deployment berbasis Docker. Pengujian Windows tetap perlu dilakukan pada komputer yang digunakan saat presentasi.
