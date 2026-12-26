#ifndef KONSULTASI_H
#define KONSULTASI_H

#include "dokter.h"
#include "pasien.h"

typedef struct elmKonsultasi *adrKonsultasi;

struct Konsultasi {
    int tanggal;
    int noAntrean;
    string keluhan;
    int biaya;
};

struct elmKonsultasi {
    Konsultasi info;
    adrDokter dokter;
    adrPasien pasien;
    adrKonsultasi next;
    adrKonsultasi prev;
};

struct ListKonsultasi {
    adrKonsultasi first;
    adrKonsultasi last;
};

void createListKonsultasi(ListKonsultasi &L);
/* I.S. -
   F.S. Terbentuk list konsultasi kosong, first dan last bernilai nullptr. */

bool isEmptyKonsultasi(ListKonsultasi L);
/* I.S. Terdefinisi list konsultasi L.
   F.S. Mengembalikan true jika L kosong. */

adrKonsultasi createElmKonsultasi(Konsultasi x, adrDokter d, adrPasien p);
/* I.S. Terdefinisi data x, d dan p tidak nullptr.
   F.S. Mengembalikan alamat elemen baru yang menghubungkan d dan p. */

void insertLastKonsultasi(ListKonsultasi &L, adrKonsultasi r);
/* I.S. Terdefinisi L (mungkin kosong) dan elemen r.
   F.S. r menjadi elemen terakhir L. */

adrKonsultasi findRelasi(ListKonsultasi L, adrDokter d, adrPasien p);
/* I.S. Terdefinisi L, dokter d, dan pasien p.
   F.S. Mengembalikan konsultasi pertama antara d dan p, atau nullptr jika tidak berelasi. */

adrKonsultasi findKonsultasi(ListKonsultasi L, adrDokter d, adrPasien p, int tanggal);
/* I.S. Terdefinisi L, dokter d, pasien p, dan tanggal.
   F.S. Mengembalikan konsultasi d dan p pada tanggal tersebut, atau nullptr jika tidak ada. */

void deleteFirstKonsultasi(ListKonsultasi &L, adrKonsultasi &r);
/* I.S. L tidak kosong.
   F.S. r berisi elemen pertama yang sudah dilepas dari L. */

void deleteLastKonsultasi(ListKonsultasi &L, adrKonsultasi &r);
/* I.S. L tidak kosong.
   F.S. r berisi elemen terakhir yang sudah dilepas dari L. */

void deleteAfterKonsultasi(ListKonsultasi &L, adrKonsultasi prec, adrKonsultasi &r);
/* I.S. prec adalah elemen L dan prec->next bukan elemen terakhir maupun nullptr.
   F.S. r berisi elemen setelah prec yang sudah dilepas dari L. */

void removeKonsultasi(ListKonsultasi &L, adrKonsultasi r);
/* I.S. r adalah elemen L.
   F.S. r dilepas dari L dan memorinya dibebaskan. Dokter dan pasien tidak berubah. */

void removeRelasiDokter(ListKonsultasi &L, adrDokter d);
/* I.S. Terdefinisi L (mungkin kosong) dan dokter d.
   F.S. Seluruh konsultasi milik d terhapus dari L. */

void removeRelasiPasien(ListKonsultasi &L, adrPasien p);
/* I.S. Terdefinisi L (mungkin kosong) dan pasien p.
   F.S. Seluruh konsultasi milik p terhapus dari L. */

int countKonsultasiDokter(ListKonsultasi L, adrDokter d);
/* I.S. Terdefinisi L dan dokter d.
   F.S. Mengembalikan banyaknya konsultasi yang ditangani d. */

int countPasienDokter(ListKonsultasi L, adrDokter d);
/* I.S. Terdefinisi L dan dokter d.
   F.S. Mengembalikan jumlah child dari d. Pasien yang datang berkali-kali dihitung satu. */

int countDokterPasien(ListKonsultasi L, adrPasien p);
/* I.S. Terdefinisi L dan pasien p.
   F.S. Mengembalikan jumlah parent dari p. Dokter yang sama dihitung satu. */

#endif
