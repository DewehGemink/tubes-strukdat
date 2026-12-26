#ifndef PASIEN_H
#define PASIEN_H

#include "util.h"

typedef struct elmPasien *adrPasien;

struct Pasien {
    int noRM;
    string nama;
    int usia;
};

struct elmPasien {
    Pasien info;
    adrPasien next;
};

struct ListPasien {
    adrPasien first;
};

void createListPasien(ListPasien &L);
/* I.S. -
   F.S. Terbentuk list pasien kosong, first bernilai nullptr. */

bool isEmptyPasien(ListPasien L);
/* I.S. Terdefinisi list pasien L.
   F.S. Mengembalikan true jika L kosong. */

adrPasien createElmPasien(Pasien x);
/* I.S. Terdefinisi data pasien x.
   F.S. Mengembalikan alamat elemen baru berisi x, next bernilai nullptr. */

void insertFirstPasien(ListPasien &L, adrPasien p);
/* I.S. Terdefinisi L (mungkin kosong) dan elemen p.
   F.S. p menjadi elemen pertama L. */

adrPasien findPasien(ListPasien L, int noRM);
/* I.S. Terdefinisi L dan noRM yang dicari.
   F.S. Mengembalikan alamat pasien dengan noRM tersebut, atau nullptr jika tidak ada. */

void deleteFirstPasien(ListPasien &L, adrPasien &p);
/* I.S. L tidak kosong.
   F.S. p berisi elemen pertama yang sudah dilepas dari L. */

void deleteAfterPasien(ListPasien &L, adrPasien prec, adrPasien &p);
/* I.S. prec adalah elemen L dan prec->next tidak nullptr.
   F.S. p berisi elemen setelah prec yang sudah dilepas dari L. */

void removePasien(ListPasien &L, adrPasien p);
/* I.S. p adalah elemen L yang sudah tidak ditunjuk relasi maupun node BST.
   F.S. p dilepas dari L dan memorinya dibebaskan. */

void printHeaderPasien(int lebar);
/* I.S. Terdefinisi lebar garis tabel.
   F.S. Menampilkan kepala tabel pasien. */

void printPasien(adrPasien p);
/* I.S. p tidak nullptr.
   F.S. Menampilkan satu baris data pasien p. */

void printListPasien(ListPasien L);
/* I.S. Terdefinisi L (mungkin kosong).
   F.S. Menampilkan seluruh pasien sesuai urutan list dalam bentuk tabel. */

#endif
