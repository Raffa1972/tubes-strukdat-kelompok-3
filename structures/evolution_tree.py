"""ADT pohon evolusi Pokémon menggunakan struktur Tree n-ary.

Representasi anak memakai first_child dan next_sibling. Dengan demikian,
setiap node dapat memiliki lebih dari dua anak tanpa memakai list Python
sebagai pengganti ADT Tree.
"""


class EvolutionNode:
    def __init__(self, nama, tipe, batu=None):
        self.nama = nama
        self.tipe = tipe
        self.batu = batu
        self.first_child = None
        self.next_sibling = None


class EvolutionTree:
    def __init__(self):
        self.root = EvolutionNode("Eevee", "Normal")
        self._add_child(self.root, EvolutionNode("Vaporeon", "Water", "Water Stone"))
        self._add_child(self.root, EvolutionNode("Jolteon", "Electric", "Thunder Stone"))
        self._add_child(self.root, EvolutionNode("Flareon", "Fire", "Fire Stone"))

    def _add_child(self, parent, child):
        """Operasi primitif: menambahkan anak pada rantai sibling."""
        if parent.first_child is None:
            parent.first_child = child
            return
        current = parent.first_child
        while current.next_sibling is not None:
            current = current.next_sibling
        current.next_sibling = child

    def search(self, nama, node=None):
        """Pencarian DFS (preorder) pada pohon."""
        if node is None:
            node = self.root
        if node.nama.lower() == nama.strip().lower():
            return node

        child = node.first_child
        while child is not None:
            hasil = self.search(nama, child)
            if hasil is not None:
                return hasil
            child = child.next_sibling
        return None

    def show(self):
        print("\n--- EVOLUTION TREE: EEVEE ---")
        print("Eevee (Normal)")
        child = self.root.first_child
        while child is not None:
            print(f"  └── {child.nama} ({child.tipe}) - {child.batu}")
            child = child.next_sibling

    def show_choices(self, nama):
        node = self.search(nama)
        if node is None:
            print(f"{nama} tidak ditemukan dalam Evolution Tree.")
            return False
        if node.first_child is None:
            print(f"{node.nama} tidak memiliki evolusi lanjutan pada simulasi ini.")
            return True

        print(f"\nPilihan evolusi untuk {node.nama}:")
        child = node.first_child
        nomor = 1
        while child is not None:
            print(f"{nomor}. {child.nama} | Tipe: {child.tipe} | Syarat: {child.batu}")
            child = child.next_sibling
            nomor += 1
        return True

    def get_evolution_choice(self, nama, nomor_pilihan):
        node = self.search(nama)
        if node is None or nomor_pilihan < 1:
            return None
        child = node.first_child
        nomor = 1
        while child is not None:
            if nomor == nomor_pilihan:
                return child
            child = child.next_sibling
            nomor += 1
        return None
