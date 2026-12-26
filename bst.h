#ifndef BST_H
#define BST_H

#include "pasien.h"

typedef struct Node *adrNode;

struct infotype {
    int noRM;
    adrPasien pasien;
};

struct Node {
    infotype info;
    adrNode left;
    adrNode right;
};

void createTree(adrNode &root);
/* I.S. -
   F.S. Terbentuk BST kosong, root bernilai nullptr. */

adrNode createNode(adrPasien p);
/* I.S. p tidak nullptr.
   F.S. Mengembalikan alamat node baru untuk pasien p, left dan right bernilai nullptr. */

void insertNode(adrNode &root, adrNode p);
/* I.S. Terdefinisi root (mungkin nullptr). Key pada p belum ada di BST.
   F.S. p menjadi daun baru dan aturan BST tetap terpenuhi. */

adrNode searchNode(adrNode root, int noRM);
/* I.S. Terdefinisi root (mungkin nullptr) dan key noRM.
   F.S. Mengembalikan alamat node dengan key noRM, atau nullptr jika tidak ada. */

adrNode getMinNode(adrNode root);
/* I.S. Terdefinisi root (mungkin nullptr).
   F.S. Mengembalikan node dengan key terkecil, atau nullptr jika BST kosong. */

adrNode getMaxNode(adrNode root);
/* I.S. Terdefinisi root (mungkin nullptr).
   F.S. Mengembalikan node dengan key terbesar, atau nullptr jika BST kosong. */

void deleteNode(adrNode &root, int noRM);
/* I.S. Terdefinisi root (mungkin nullptr) dan key noRM.
   F.S. Node dengan key noRM dihapus (kasus daun, satu anak, atau dua anak).
        BST tidak berubah jika key tidak ditemukan. */

int heightTree(adrNode root);
/* I.S. Terdefinisi root (mungkin nullptr).
   F.S. Mengembalikan tinggi pohon dalam jumlah edge: satu node = 0, pohon kosong = -1. */

int countNode(adrNode root);
/* I.S. Terdefinisi root (mungkin nullptr).
   F.S. Mengembalikan jumlah node pada BST. */

void printInOrder(adrNode root);
/* I.S. Terdefinisi root (mungkin nullptr).
   F.S. Menampilkan pasien dengan urutan kiri - akar - kanan (terurut menaik). */

void printPreOrder(adrNode root);
/* I.S. Terdefinisi root (mungkin nullptr).
   F.S. Menampilkan pasien dengan urutan akar - kiri - kanan. */

void printPostOrder(adrNode root);
/* I.S. Terdefinisi root (mungkin nullptr).
   F.S. Menampilkan pasien dengan urutan kiri - kanan - akar. */

void printBentukPohon(adrNode root, int level);
/* I.S. Terdefinisi root (mungkin nullptr), level = 0 pada pemanggilan pertama.
   F.S. Menampilkan bentuk pohon yang direbahkan: akar di kiri, subtree kanan di atas. */

void deleteTree(adrNode &root);
/* I.S. Terdefinisi root (mungkin nullptr).
   F.S. Seluruh node dibebaskan dan root bernilai nullptr. */

#endif
