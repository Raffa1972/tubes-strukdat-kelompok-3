"""Subprogram mekanik Pokémon Evolution Tree."""

def tampilkan_pohon(tree):
    tree.show()


def cari_pokemon_pada_pohon(tree):
    nama = input("Nama Pokémon yang dicari: ").strip()
    node = tree.search(nama)
    if node is None:
        print(f"{nama} tidak ditemukan pada pohon evolusi.")
    else:
        print(f"Ditemukan: {node.nama} | Tipe: {node.tipe}")
        if node.batu:
            print(f"Batu evolusi: {node.batu}")


def tampilkan_pilihan_evolusi(tree):
    nama = input("Nama Pokémon: ").strip()
    tree.show_choices(nama)


def proses_evolusi(tree, party):
    print("\n--- PROSES EVOLUSI ---")
    party.show()
    nama = input("Nama Pokémon di party yang akan dievolusikan: ").strip()

    anggota = party.find_node(nama)
    if anggota is None:
        print("Pokémon tersebut tidak ada di party.")
        return

    node = tree.search(nama)
    if node is None or node.first_child is None:
        print("Pokémon tersebut tidak memiliki pilihan evolusi dalam simulasi ini.")
        return

    tree.show_choices(nama)
    try:
        pilihan = int(input("Pilih evolusi: "))
    except ValueError:
        print("Pilihan harus berupa angka.")
        return

    tujuan = tree.get_evolution_choice(nama, pilihan)
    if tujuan is None:
        print("Pilihan evolusi tidak valid.")
        return

    konfirmasi = input(
        f"Gunakan {tujuan.batu} untuk mengubah {nama} menjadi {tujuan.nama}? (y/n): "
    ).strip().lower()

    if konfirmasi != "y":
        print("Evolusi dibatalkan.")
        return

    berhasil, pesan = party.evolve_member(nama, tujuan.nama, tujuan.tipe)
    print(pesan)


def menu_evolusi(tree, party):
    while True:
        print("\n========== POKÉMON EVOLUTION TREE ==========")
        print("1. Tampilkan pohon evolusi")
        print("2. Cari Pokémon pada pohon")
        print("3. Lihat pilihan evolusi")
        print("4. Evolusikan Pokémon dalam party")
        print("0. Kembali")
        pilihan = input("Pilihan: ").strip()

        if pilihan == "1":
            tampilkan_pohon(tree)
        elif pilihan == "2":
            cari_pokemon_pada_pohon(tree)
        elif pilihan == "3":
            tampilkan_pilihan_evolusi(tree)
        elif pilihan == "4":
            proses_evolusi(tree, party)
        elif pilihan == "0":
            break
        else:
            print("Pilihan tidak tersedia.")
