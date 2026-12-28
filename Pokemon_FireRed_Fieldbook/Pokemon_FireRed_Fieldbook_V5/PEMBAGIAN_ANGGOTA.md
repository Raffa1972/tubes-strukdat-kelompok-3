# Pembagian Tugas dan Penjelasan Kode – Kelompok 3

Dokumen ini membagi materi kode V5 menjadi tiga bagian agar setiap anggota memiliki tanggung jawab yang jelas. Nama anggota dapat diisi sesuai susunan kelompok.

## Anggota 1 – Party Management dan Singly Linked List

**Bagian kode yang dijelaskan:**
- `struct Pokemon`
- `struct Node`
- `class Party`
- Fungsi `add()`, `remove()`, `find()`, `swapAt()`, dan `all()`
- Fungsi `saveParty()` dan `loadParty()`

**Tugas utama:**
Menjelaskan cara program menyimpan dan mengelola maksimal enam Pokémon dalam party.

**Penjelasan sederhana:**
“Setiap Pokémon disimpan dalam sebuah node. Node tersebut memiliki pointer yang mengarah ke node berikutnya. Dengan cara ini, data Pokémon tersusun seperti rantai. Class Party mengatur proses menambah, menghapus, mencari, melihat, dan menukar posisi Pokémon. Data party juga disimpan ke file agar tidak hilang setelah program ditutup.”

**Demo yang dibawakan:**
1. Tambahkan satu Pokémon.
2. Cari Pokémon berdasarkan nama.
3. Tukar posisi dua Pokémon.
4. Hapus satu Pokémon.
5. Tutup dan jalankan ulang aplikasi untuk menunjukkan data tetap tersimpan.

## Anggota 2 – Element Fusion, Map, N-ary Tree, dan Inventori

**Bagian kode yang dijelaskan:**
- `struct Fusion`
- `elements`, `key()`, dan `recipes`
- `struct Tree`, `child()`, dan `dfs()`
- `vector<Fusion> inventory`
- Fungsi `save()` dan `load()`
- Proses `preview`, `saveFusion`, `deleteFusion`, dan `equip` di dalam `render()`

**Tugas utama:**
Menjelaskan proses memilih dua elemen, mencari hasil kombinasi, menyimpan hasil, dan menampilkannya di inventori serta tree.

**Penjelasan sederhana:**
“Daftar resep kombinasi disimpan di Map. Saat pengguna memilih dua elemen, program membuat kunci pasangan elemen lalu mencari hasilnya. Jika hasil disimpan, data masuk ke Vector sebagai inventori dan juga disusun dalam N-ary Tree. Tree membuat hubungan Pokémon, pasangan elemen, dan hasil kombinasi terlihat seperti cabang.”

**Demo yang dibawakan:**
1. Pilih Pokémon.
2. Pilih dua elemen.
3. Tampilkan hasil kombinasi.
4. Simpan hasil ke inventori.
5. Buka menu Evolution Tree dan Inventori.
6. Coba pasang atau hapus hasil kombinasi.

## Anggota 3 – Web Server, HTML/CSS, dan Alur Program

**Bagian kode yang dijelaskan:**
- Fungsi bantuan `lower()`, `esc()`, `decode()`, dan `params()`
- Fungsi pembentuk formulir dan tampilan seperti `opts()`, `form()`, `btn()`, dan `portrait()`
- Fungsi `render()`
- HTML/CSS di dalam `render()`
- Fungsi `main()` dan pengaturan socket

**Tugas utama:**
Menjelaskan bagaimana kode C++ terhubung dengan browser dan bagaimana tampilan aplikasi dibuat.

**Penjelasan sederhana:**
“Program C++ menjalankan server lokal pada port 8080. Browser membuka alamat lokal tersebut untuk menampilkan aplikasi. Ketika tombol ditekan, browser mengirim data melalui GET atau POST. Fungsi render memproses perintah itu dan membentuk halaman HTML yang dikirim kembali ke browser.”

**Demo yang dibawakan:**
1. Jalankan program dari terminal.
2. Tunjukkan alamat server lokal.
3. Buka aplikasi di browser.
4. Pindah menu Party, Fusion, Inventori, dan Struktur Data.
5. Jelaskan bahwa tampilan HTML/CSS dibuat langsung dari kode C++.

## Urutan presentasi kelompok

1. **Anggota 3** membuka presentasi dengan menjelaskan gambaran aplikasi dan cara aplikasi berjalan.
2. **Anggota 1** menjelaskan struktur Singly Linked List dan demo pengelolaan party.
3. **Anggota 2** menjelaskan Map, N-ary Tree, Vector, dan demo kombinasi elemen.
4. **Anggota 3** menutup dengan alur server, penyimpanan, dan kesimpulan.

Urutan ini bisa diubah sesuai kebutuhan kelompok. Setiap anggota sebaiknya memahami gambaran umum semua fitur, walaupun penjelasan kode dibagi per bagian.

## Jika dosen bertanya tentang penggunaan AI

Jawaban yang aman dan jujur:

“AI kami gunakan sebagai alat bantu untuk mencari referensi, memahami error, dan merapikan penjelasan kode. Namun, kami tetap mempelajari struktur data yang digunakan, mencoba menjalankan program, mengecek hasilnya, dan menyiapkan penjelasan serta demonstrasi sendiri. Jadi, AI bukan pengganti pemahaman anggota kelompok.”

Sesuaikan jawaban tersebut dengan penggunaan AI yang benar-benar dilakukan oleh kelompok.
