# Penjelasan Kode Pokémon FireRed Trainer Fieldbook V5

Dokumen ini dibuat sebagai panduan memahami program dan menjelaskannya saat presentasi. Gunakan penjelasan sederhana berikut, lalu tunjukkan bagian kode yang disebutkan.

## 1. Program ini sebenarnya membuat apa?

Program ini adalah aplikasi web lokal bertema Pokémon. Kode utama ditulis dengan C++17. Ketika program dijalankan, C++ membuka server di komputer sendiri. Browser kemudian digunakan untuk membuka halaman aplikasi.

Pengguna bisa mengelola enam Pokémon dalam satu party, mencoba kombinasi dua elemen, menyimpan hasilnya ke inventori, dan melihat susunan hasil kombinasi dalam bentuk tree.

**Kalimat mudah untuk presentasi:**

“Program kami adalah aplikasi pengelolaan party Pokémon. C++ digunakan untuk mengatur data dan prosesnya, sedangkan HTML dan CSS digunakan untuk menampilkan halaman yang dibuka melalui browser.”

## 2. Alur kerja aplikasi

1. Program mulai dijalankan dari fungsi `main()`.
2. Program membaca data party dari `party.txt` dan hasil kombinasi dari `inventory.txt`.
3. Jika file party belum tersedia, program membuat tiga Pokémon awal.
4. Program membuka server lokal pada port 8080.
5. Pengguna membuka alamat `http://127.0.0.1:8080` melalui browser.
6. Saat pengguna menekan tombol, browser mengirim data ke program.
7. C++ memproses perintah, memperbarui struktur data, dan menyimpan perubahan.
8. Program mengirim halaman terbaru kembali ke browser.

Jadi, browser hanya menjadi tempat pengguna berinteraksi. Pengolahan data tetap dilakukan oleh program C++.

## 3. Penjelasan bagian kode

### A. Library dan pengaturan sistem operasi

Di bagian awal terdapat `#include`, yaitu library yang dibutuhkan program.

Contohnya:
- `iostream`: menampilkan informasi ke terminal.
- `string`: mengolah teks.
- `vector`: menyimpan kumpulan data yang ukurannya bisa berubah.
- `memory`: mengelola pointer dengan `unique_ptr`.
- `map`: menyimpan pasangan kunci dan nilai.
- `fstream`: membaca dan menulis file.
- `winsock2.h`: komunikasi jaringan pada Windows.

Program memiliki pengaturan socket yang berbeda untuk Windows dan Linux. Tujuannya agar server bisa dikompilasi pada kedua sistem tersebut.

### B. Fungsi bantuan teks dan formulir

- `lower()`: mengubah teks menjadi huruf kecil agar pencarian tidak terlalu bergantung pada huruf besar atau kecil.
- `esc()`: mengamankan karakter khusus sebelum teks dimasukkan ke HTML.
- `decode()`: mengubah karakter URL menjadi teks yang bisa dibaca.
- `params()`: memisahkan data yang dikirim dari formulir browser.

Bagian ini membantu komunikasi antara formulir browser dan program C++.

### C. Struct Pokemon dan Node

`Pokemon` menyimpan tiga informasi: nama, tipe, dan level.

`Node` adalah satu tempat penyimpanan dalam Linked List. Node berisi data Pokémon dan pointer `next` yang mengarah ke node selanjutnya.

Gambaran sederhananya:

```text
Head
  |
  v
[Pikachu | next] -> [Eevee | next] -> [Charizard | null]
```

Data tidak harus disimpan bersebelahan di memori. Setiap node cukup mengetahui alamat node berikutnya.

### D. Class Party – Singly Linked List

Class `Party` mengatur daftar Pokémon menggunakan Singly Linked List.

Operasi yang tersedia:
- `add()`: menambahkan Pokémon di bagian akhir party.
- `remove()`: menghapus Pokémon berdasarkan posisi.
- `find()`: mencari Pokémon berdasarkan nama.
- `swapAt()`: menukar data Pokémon pada dua posisi.
- `all()`: membaca semua anggota party untuk ditampilkan.

Party dibatasi maksimal enam Pokémon. Jika sudah penuh, penambahan baru akan ditolak.

**Mengapa menggunakan Linked List?**

Karena proyek ini perlu menunjukkan cara data disimpan dalam node yang saling terhubung. Penambahan dan penghapusan dilakukan dengan mengubah hubungan pointer, bukan menggeser seluruh elemen seperti pada array biasa.

Untuk pencarian dan traversal, program perlu melewati node satu per satu sehingga waktunya O(n).

### E. Struct Tree – N-ary Tree

Tree digunakan untuk menyusun hasil kombinasi elemen.

Contoh bentuk sederhananya:

```text
Fusion Lab
  └── Pikachu
       └── Api + Air
            └── Uap
```

Satu node dapat mempunyai banyak anak. Itulah alasan struktur ini disebut N-ary Tree.

- `child()`: mencari anak dengan label tertentu. Jika belum ada, fungsi ini membuat anak baru.
- `dfs()`: mencari label dengan cara menelusuri node secara mendalam dari satu cabang ke cabang lainnya.

Tree membantu aplikasi menampilkan hubungan Pokémon, pasangan elemen, dan hasil kombinasi yang sudah disimpan.

### F. Map dan daftar resep elemen

Program menyimpan resep menggunakan `map<string,string>`.

Contoh:
- Api + Air menghasilkan Uap.
- Api + Tanah menghasilkan Lava.
- Air + Listrik menghasilkan Arus Petir.

Fungsi `key()` mengurutkan nama elemen sebelum dijadikan kunci. Dengan begitu, Api + Air dan Air + Api dianggap sebagai pasangan yang sama.

Map cocok untuk mencari hasil resep berdasarkan pasangan elemen. Pencarian pada `std::map` umumnya O(log R), dengan R sebagai jumlah resep.

### G. Vector dan inventori

`vector<Fusion>` digunakan untuk menyimpan hasil kombinasi yang berhasil dibuat.

Vector dipilih karena jumlah hasil kombinasi bisa bertambah atau berkurang selama aplikasi digunakan.

Operasi inventori meliputi:
- Menyimpan hasil kombinasi.
- Memasang kekuatan ke Pokémon.
- Menghapus hasil kombinasi.

### H. Penyimpanan file

Program menggunakan dua file data utama:

| File | Isi |
|---|---|
| `party.txt` | Nama, tipe, level, dan urutan Pokémon dalam party. |
| `inventory.txt` | Pokémon, dua elemen yang dipilih, dan hasil kombinasi. |

Fungsi `saveParty()` menyimpan party ke file sementara terlebih dahulu, kemudian menggantikan file utama. Tujuannya mengurangi risiko data utama rusak saat penyimpanan.

Fungsi `loadParty()` membaca dan memeriksa data party ketika program mulai.

Fungsi `save()` dan `load()` digunakan untuk menyimpan serta membaca inventori.

**Penting:** jangan menghapus `party.txt` atau `inventory.txt` jika ingin mempertahankan progres.

### I. Fungsi render dan tampilan HTML/CSS

Fungsi `render()` menjadi penghubung antara perintah pengguna dan tampilan aplikasi.

Contohnya:
- Ketika pengguna menambah Pokémon, fungsi ini memanggil operasi party.
- Ketika pengguna mencari kombinasi, fungsi ini memeriksa resep di map.
- Ketika pengguna menyimpan kombinasi, hasilnya dimasukkan ke vector dan tree.
- Setelah proses selesai, fungsi ini membentuk halaman HTML untuk browser.

HTML dan CSS disimpan sebagai teks di dalam `main.cpp`. Karena itu, aplikasi tidak membutuhkan folder frontend terpisah untuk dijalankan.

### J. Fungsi main dan server lokal

Fungsi `main()` adalah bagian pertama yang dijalankan program.

Tugas utamanya:
1. Menyiapkan koneksi jaringan sesuai sistem operasi.
2. Membaca data party dan inventori.
3. Membuat server pada port 8080.
4. Menunggu permintaan dari browser.
5. Membaca metode GET atau POST.
6. Memanggil `render()` untuk memproses permintaan.
7. Mengirim hasil halaman ke browser.

Alamat lokalnya adalah `http://127.0.0.1:8080`.

## 4. Ringkasan struktur data dan kompleksitas

| Struktur data | Operasi yang terlihat | Perkiraan kompleksitas |
|---|---|---|
| Singly Linked List | Traversal, pencarian, penambahan di akhir, penghapusan berdasarkan posisi | Umumnya O(n) |
| N-ary Tree | Menambah/mencari anak dan DFS | DFS O(V), V adalah jumlah node |
| Map | Mencari resep berdasarkan pasangan elemen | O(log R) |
| Vector | Menambah dan membaca inventori | Akses indeks O(1), penambahan di akhir rata-rata O(1) |

Kompleksitas dapat berbeda tergantung operasi dan posisi data. Tabel ini merupakan gambaran umum untuk menjelaskan konsep saat presentasi.

## 5. Contoh penjelasan singkat saat demo

“Pertama, kami menambahkan Pokémon ke dalam party. Data party disimpan menggunakan Singly Linked List, jadi setiap Pokémon berada di dalam node yang terhubung ke node berikutnya.

Setelah itu, kami membuka menu Fusion. Kami memilih Pokémon dan dua elemen. Program mencari pasangan tersebut di dalam Map untuk mendapatkan hasil kombinasinya.

Jika hasilnya sesuai, kami menyimpannya. Data hasil kombinasi masuk ke Vector sebagai inventori dan disusun juga di N-ary Tree agar hubungan kombinasinya bisa ditampilkan.

Semua perubahan party dan inventori disimpan ke file, sehingga data masih bisa dibaca ketika program dijalankan kembali.”

## 6. Pertanyaan yang mungkin ditanyakan dosen

**Mengapa party menggunakan Linked List?**  
Karena anggota party disimpan dalam node yang saling terhubung. Ini menjadi penerapan Singly Linked List pada pengelolaan data Pokémon.

**Mengapa menggunakan Tree?**  
Untuk menyusun hubungan antara Pokémon, pasangan elemen, dan hasil kombinasi dalam bentuk cabang.

**Apa fungsi Map?**  
Untuk menyimpan resep pasangan elemen dan mencari hasilnya dengan cepat dan teratur.

**Apa fungsi Vector?**  
Untuk menyimpan daftar hasil kombinasi yang jumlahnya bisa berubah.

**Apa perbedaan Map dan Tree di program ini?**  
Map dipakai untuk mencari resep. Tree dipakai untuk menyusun dan menampilkan hubungan hasil kombinasi.

**Mengapa menggunakan file TXT?**  
Agar data party dan inventori tidak langsung hilang ketika program ditutup.

**Apakah aplikasi ini berjalan di internet?**  
Secara bawaan aplikasi berjalan di komputer sendiri. Aplikasi baru bisa dibagikan melalui tautan jika pengguna menjalankan layanan tunnel tambahan.

**Apakah semua mekanik berasal dari Pokémon FireRed asli?**  
Tidak. Proyek ini mengambil tema Pokémon FireRed, sedangkan fitur kombinasi elemen merupakan mekanik buatan proyek.
