"""ADT Singly Linked List untuk Pokémon Party (maksimal 6 Pokémon)."""

BATAS_PARTY = 6


class PokemonNode:
    """Node berisi data satu Pokémon dan pointer ke node berikutnya."""
    def __init__(self, nama, tipe="Unknown", level=5):
        self.nama = nama
        self.tipe = tipe
        self.level = level
        self.next = None


class PokemonParty:
    """Singly Linked List dengan operasi primitif yang dibuat manual."""

    def __init__(self):
        self.head = None
        self.jumlah = 0

    def is_empty(self):
        return self.head is None

    def is_full(self):
        return self.jumlah >= BATAS_PARTY

    def size(self):
        return self.jumlah

    def find_node(self, nama):
        """Mencari Pokémon berdasarkan nama; mengembalikan node atau None."""
        current = self.head
        while current is not None:
            if current.nama.lower() == nama.strip().lower():
                return current
            current = current.next
        return None

    def get_node_at(self, posisi):
        """Posisi menggunakan nomor urut mulai dari 1."""
        if posisi < 1 or posisi > self.jumlah:
            return None
        current = self.head
        nomor = 1
        while current is not None and nomor < posisi:
            current = current.next
            nomor += 1
        return current

    def add(self, nama, tipe="Unknown", level=5):
        nama = nama.strip()
        if nama == "":
            return False, "Nama Pokémon tidak boleh kosong."
        if self.is_full():
            return False, "Party sudah penuh. Maksimal 6 Pokémon."
        if self.find_node(nama) is not None:
            return False, f"{nama} sudah ada di party."

        node_baru = PokemonNode(nama, tipe, level)
        if self.head is None:
            self.head = node_baru
        else:
            current = self.head
            while current.next is not None:
                current = current.next
            current.next = node_baru

        self.jumlah += 1
        return True, f"{nama} berhasil ditambahkan."

    def remove(self, posisi):
        if posisi < 1 or posisi > self.jumlah:
            return False, "Nomor urut tidak valid."

        if posisi == 1:
            node_dihapus = self.head
            self.head = self.head.next
        else:
            sebelum = self.get_node_at(posisi - 1)
            node_dihapus = sebelum.next
            sebelum.next = node_dihapus.next

        nama = node_dihapus.nama
        node_dihapus.next = None
        self.jumlah -= 1
        return True, f"{nama} berhasil dihapus dari party."

    def swap(self, posisi_a, posisi_b):
        if (posisi_a < 1 or posisi_a > self.jumlah or
                posisi_b < 1 or posisi_b > self.jumlah):
            return False, "Nomor urut tidak valid."
        if posisi_a == posisi_b:
            return False, "Pilih dua posisi yang berbeda."

        node_a = self.get_node_at(posisi_a)
        node_b = self.get_node_at(posisi_b)

        # Menukar isi data node; relasi pointer tetap.
        node_a.nama, node_b.nama = node_b.nama, node_a.nama
        node_a.tipe, node_b.tipe = node_b.tipe, node_a.tipe
        node_a.level, node_b.level = node_b.level, node_a.level
        return True, "Urutan Pokémon berhasil ditukar."

    def show(self):
        """Traversal dari head sampai NIL."""
        if self.is_empty():
            print("Party masih kosong.")
            return

        print("\n--- DAFTAR POKÉMON PARTY ---")
        current = self.head
        nomor = 1
        while current is not None:
            print(f"{nomor}. {current.nama} | Tipe: {current.tipe} | Level: {current.level}")
            current = current.next
            nomor += 1
        print(f"Jumlah Pokémon: {self.jumlah}/{BATAS_PARTY}")

    def evolve_member(self, nama_lama, nama_baru, tipe_baru):
        """Memperbarui data anggota party setelah evolusi yang valid."""
        node = self.find_node(nama_lama)
        if node is None:
            return False, f"{nama_lama} tidak ditemukan di party."
        if self.find_node(nama_baru) is not None:
            return False, f"{nama_baru} sudah ada di party."
        node.nama = nama_baru
        node.tipe = tipe_baru
        return True, f"{nama_lama} berhasil berevolusi menjadi {nama_baru}."
