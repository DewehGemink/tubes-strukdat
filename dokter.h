#ifndef DOKTER_H
#define DOKTER_H

#include "util.h"

typedef struct elmDokter *adrDokter;

struct Dokter {
    string id;
    string nama;
    string spesialisasi;
    bool praktik[7];
};

struct elmDokter {
    Dokter info;
    adrDokter next;
    adrDokter prev;
};

struct ListDokter {
    adrDokter first;
    adrDokter last;
};

void createListDokter(ListDokter &L);
/* I.S. -
   F.S. Terbentuk list dokter kosong, first dan last bernilai nullptr. */

bool isEmptyDokter(ListDokter L);
/* I.S. Terdefinisi list dokter L.
   F.S. Mengembalikan true jika L kosong. */

adrDokter createElmDokter(Dokter x);
/* I.S. Terdefinisi data dokter x.
   F.S. Mengembalikan alamat elemen baru berisi x, next dan prev bernilai nullptr. */

void insertLastDokter(ListDokter &L, adrDokter p);
/* I.S. Terdefinisi L (mungkin kosong) dan elemen p.
   F.S. p menjadi elemen terakhir L. */

adrDokter findDokter(ListDokter L, string id);
/* I.S. Terdefinisi L dan id yang dicari.
   F.S. Mengembalikan alamat dokter dengan ID tersebut, atau nullptr jika tidak ada. */

void deleteFirstDokter(ListDokter &L, adrDokter &p);
/* I.S. L tidak kosong.
   F.S. p berisi elemen pertama yang sudah dilepas dari L. */

void deleteLastDokter(ListDokter &L, adrDokter &p);
/* I.S. L tidak kosong.
   F.S. p berisi elemen terakhir yang sudah dilepas dari L. */

void deleteAfterDokter(ListDokter &L, adrDokter prec, adrDokter &p);
/* I.S. prec adalah elemen L dan prec->next bukan elemen terakhir maupun nullptr.
   F.S. p berisi elemen setelah prec yang sudah dilepas dari L. */

void removeDokter(ListDokter &L, adrDokter p);
/* I.S. p adalah elemen L yang sudah tidak ditunjuk relasi mana pun.
   F.S. p dilepas dari L dan memorinya dibebaskan. */

string teksHariPraktik(Dokter x);
/* I.S. Terdefinisi data dokter x.
   F.S. Mengembalikan daftar hari praktik, contoh "Sen Rab Jum". */

void setHariPraktik(Dokter &x, string kode);
/* I.S. kode berisi gabungan digit 1 (Senin) s.d. 7 (Minggu), contoh "135".
   F.S. x.praktik bernilai true hanya pada hari yang ada di kode. */

void printHeaderDokter(int lebar);
/* I.S. Terdefinisi lebar garis tabel.
   F.S. Menampilkan kepala tabel dokter. */

void printDokter(adrDokter p);
/* I.S. p tidak nullptr.
   F.S. Menampilkan satu baris data dokter p. */

void printListDokter(ListDokter L);
/* I.S. Terdefinisi L (mungkin kosong).
   F.S. Menampilkan seluruh dokter dalam bentuk tabel. */

#endif
