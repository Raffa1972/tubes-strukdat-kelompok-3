"""Subprogram mekanik Pokémon Party Management."""

def tambah_pokemon(party):
    print("\n--- TAMBAH POKÉMON ---")
    nama = input("Nama Pokémon: ").strip()
    tipe = input("Tipe Pokémon (contoh: Electric): ").strip() or "Unknown"
    while True:
        teks_level = input("Level Pokémon (1-100): ").strip()
        try:
            level = int(teks_level)
            if 1 <= level <= 100:
                break
            print("Level harus berada pada rentang 1 sampai 100.")
        except ValueError:
            print("Level harus berupa angka.")
    berhasil, pesan = party.add(nama, tipe, level)
    print(pesan)


def hapus_pokemon(party):
    party.show()
    if party.is_empty():
        return
    try:
        posisi = int(input("Nomor Pokémon yang akan dihapus: "))
        berhasil, pesan = party.remove(posisi)
        print(pesan)
    except ValueError:
        print("Input harus berupa angka.")


def tukar_urutan(party):
    party.show()
    if party.size() < 2:
        print("Minimal harus ada dua Pokémon untuk ditukar.")
        return
    try:
        a = int(input("Nomor Pokémon pertama: "))
        b = int(input("Nomor Pokémon kedua: "))
        berhasil, pesan = party.swap(a, b)
        print(pesan)
    except ValueError:
        print("Input harus berupa angka.")


def cari_pokemon(party):
    nama = input("Masukkan nama Pokémon yang dicari: ").strip()
    node = party.find_node(nama)
    if node is None:
        print(f"{nama} tidak ditemukan di party.")
    else:
        print(f"Ditemukan: {node.nama} | Tipe: {node.tipe} | Level: {node.level}")


def menu_party(party):
    while True:
        print("\n========== POKÉMON PARTY MANAGEMENT ==========")
        print("1. Tambah Pokémon")
        print("2. Tampilkan seluruh Pokémon")
        print("3. Cari Pokémon")
        print("4. Hapus Pokémon")
        print("5. Tukar urutan Pokémon")
        print("0. Kembali")
        pilihan = input("Pilihan: ").strip()

        if pilihan == "1":
            tambah_pokemon(party)
        elif pilihan == "2":
            party.show()
        elif pilihan == "3":
            cari_pokemon(party)
        elif pilihan == "4":
            hapus_pokemon(party)
        elif pilihan == "5":
            tukar_urutan(party)
        elif pilihan == "0":
            break
        else:
            print("Pilihan tidak tersedia.")
