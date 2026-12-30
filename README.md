# Tugas Besar Struktur Data: Konsultasi Dokter dan Pasien

Kelas IF-05-04, Topik 12

| Nama | NIM |
|---|---|
| I Made Diksatya Wilwadarma | 108072500069 |
| Razan Mahardhika | 108072500084 |
| Ilman Baruna | 108072500147 |

Topik 12, model MLL-02 (list relasi terpisah) dan Binary Search Tree.

## Menjalankan program

    g++ main.cpp menu.cpp klinik.cpp konsultasi.cpp dokter.cpp pasien.cpp bst.cpp util.cpp -o tubes
    .\tubes

Di Code::Blocks: buat Console Application kosong, lalu tambahkan semua file `.h` dan `.cpp`.
Pilih menu 6 (Muat data contoh) untuk mengisi 5 dokter, 8 pasien, dan 10 konsultasi.

## Struktur data

| Bagian | Bentuk | Penambahan | Isi |
|---|---|---|---|
| Dokter (parent) | Doubly Linked List | insert last | ID, nama, spesialisasi, hari praktik |
| Pasien (child) | Singly Linked List | insert first | nomor RM, nama, usia |
| Konsultasi (relasi) | Doubly Linked List | insert last | tanggal, nomor antrean, keluhan, biaya, pointer ke dokter dan pasien |
| BST | key nomor RM | aturan BST | nomor RM dan pointer ke elemen pasien |

- Relasi berada di list sendiri, bukan di dalam dokter atau pasien. Itu ciri MLL-02.
- Node BST hanya menunjuk ke elemen pasien, jadi data pasien tidak tersimpan dua kali.
- Konsultasi memakai insert last supaya nomor antrean terurut di dalam list.
- Urutan hapus pasien: relasi, node BST, lalu elemen pasien. Jika dibalik, relasi dan BST
  akan menunjuk memori yang sudah dibebaskan.
- Tinggi pohon dihitung dalam edge, sesuai slide: daun = 0, pohon kosong = -1.

## Desain

### Struct

![Desain struct](desain/1_Desain_Struct.png)

### Multi Linked List

![Desain Multi Linked List](desain/2_Desain_MLL.png)

### Binary Search Tree

![Desain Binary Search Tree](desain/3_Desain_BST.png)

## File

| File | Isi |
|---|---|
| `main.cpp` | program utama |
| `menu` | menu dan form input |
| `klinik` | fungsionalitas gabungan dan laporan |
| `konsultasi` | ADT list relasi |
| `dokter`, `pasien` | ADT list parent dan child |
| `bst` | ADT Binary Search Tree |
| `util` | bantuan teks, tanggal, dan input |

## Letak fungsionalitas

| Permintaan | Subprogram | Menu |
|---|---|---|
| Tambah parent, child, relasi | `tambahDokter`, `tambahPasien`, `daftarKonsultasi` | 1-1, 2-1, 3-1 |
| Hapus parent, child, relasi | `hapusDokter`, `hapusPasien`, `removeKonsultasi` | 1-4, 2-4, 3-3 |
| Cari parent, child, cek relasi | `findDokter`, `findPasien`, `findRelasi` | 1-3, 2-3, 3-4 |
| Parent beserta child dan sebaliknya | `printSemuaDokterPasien`, `printSemuaPasienDokter` | 3-5, 3-6 |
| Hitung child dan parent | `countPasienDokter`, `countDokterPasien` | 1-3, 2-3 |
| Insert dan delete BST | `insertNode`, `deleteNode` | 2-1, 2-4 |
| Cari dan traversal BST | `searchNode`, `printInOrder`, `printPreOrder`, `printPostOrder` | 4-1 s.d. 4-4 |
| Min, maks, tinggi, jumlah node | `getMinNode`, `getMaxNode`, `heightTree`, `countNode` | 4-5 |
| Khusus 1: konsultasi dengan cek hari praktik | `daftarKonsultasi`, `hariDariTanggal` | 3-1 |
| Khusus 2: riwayat pasien lewat BST | `printRiwayatPasien` | 5-1 |
| Khusus 3: dokter teratas per spesialisasi | `printDokterTeratas` | 5-2 |
| Khusus 4: pendapatan per dokter | `printPendapatan` | 5-3 |
| Saran: nomor antrean | `nomorAntreanBaru`, `printAntrean` | 3-1, 3-7 |
| Saran: rujukan | `cariDokterRujukan` | 3-8 |
| Saran: statistik keluhan | `printStatistikKeluhan` | 5-4 |

## Contoh untuk demo (setelah memuat data contoh)

1. Menu 3-1: D01, RM 1050, tanggal 20261226. Ditolak karena Sabtu bukan hari praktik.
2. Menu 3-1: D01, RM 1060, tanggal 20261221. Berhasil dengan nomor antrean 3.
3. Menu 4-6, lalu hapus RM 1050 di menu 2-4, lalu 4-6 lagi. RM 1050 adalah akar dengan dua
   anak, sehingga digantikan inorder successor-nya, yaitu 1060.
