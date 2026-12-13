"""Program utama Pokémon FireRed Console Simulator."""

from structures.linked_list import PokemonParty
from structures.evolution_tree import EvolutionTree
from features.party_management import menu_party
from features.evolution_management import menu_evolusi


def tampilkan_informasi_struktur():
    print("\n========== STRUKTUR DATA ==========")
    print("1. Singly Linked List")
    print("   Digunakan untuk menyimpan party Pokémon secara berurutan.")
    print("   Operasi: insert di akhir, delete berdasarkan posisi,")
    print("   search berdasarkan nama, swap data, dan traversal.")
    print("\n2. Tree (N-ary Tree)")
    print("   Digunakan untuk merepresentasikan hubungan evolusi Eevee.")
    print("   Setiap node dapat memiliki beberapa anak.")
    print("   Pencarian dilakukan menggunakan DFS.")


def main():
    party = PokemonParty()
    evolution_tree = EvolutionTree()

    # Data awal untuk memudahkan demonstrasi. Dapat diubah melalui menu.
    party.add("Pikachu", "Electric", 15)
    party.add("Eevee", "Normal", 10)
    party.add("Charizard", "Fire/Flying", 36)

    while True:
        print("\n==============================================")
        print("       POKÉMON FIRED RED - CONSOLE SIMULATOR")
        print("==============================================")
        print("1. Pokémon Party Management")
        print("2. Pokémon Evolution Tree")
        print("3. Informasi Struktur Data")
        print("0. Keluar")
        pilihan = input("Pilihan: ").strip()

        if pilihan == "1":
            menu_party(party)
        elif pilihan == "2":
            menu_evolusi(evolution_tree, party)
        elif pilihan == "3":
            tampilkan_informasi_struktur()
        elif pilihan == "0":
            print("Terima kasih telah menggunakan simulator Pokémon.")
            break
        else:
            print("Pilihan tidak tersedia.")


if __name__ == "__main__":
    main()
