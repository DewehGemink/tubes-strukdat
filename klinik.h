#ifndef KLINIK_H
#define KLINIK_H

#include "konsultasi.h"
#include "bst.h"

bool tambahDokter(ListDokter &LD, Dokter x);
/* I.S. Terdefinisi LD dan data dokter x.
   F.S. Jika ID belum dipakai, x menjadi elemen terakhir LD dan mengembalikan true.
        Jika sudah dipakai, LD tetap dan mengembalikan false. */

bool tambahPasien(ListPasien &LP, adrNode &root, Pasien x);
/* I.S. Terdefinisi LP, root, dan data pasien x.
   F.S. Jika nomor RM belum dipakai, x masuk ke LP dan BST lalu mengembalikan true.
        Jika sudah dipakai, keduanya tetap dan mengembalikan false. */

void hapusDokter(ListDokter &LD, ListKonsultasi &LK, adrDokter d);
/* I.S. d adalah elemen LD.
   F.S. Seluruh konsultasi milik d terhapus dari LK, lalu d terhapus dari LD. */

void hapusPasien(ListPasien &LP, ListKonsultasi &LK, adrNode &root, adrPasien p);
/* I.S. p adalah elemen LP.
   F.S. Seluruh konsultasi milik p terhapus dari LK, lalu p terhapus dari BST dan LP. */

int nomorAntreanBaru(ListKonsultasi LK, adrDokter d, int tanggal);
/* I.S. Terdefinisi LK, dokter d, dan tanggal.
   F.S. Mengembalikan nomor antrean berikutnya untuk d pada tanggal tersebut. */

int daftarKonsultasi(ListKonsultasi &LK, adrDokter d, adrPasien p, int tanggal,
                     string keluhan, int biaya);
/* I.S. Terdefinisi LK. d dan p mungkin nullptr, tanggal valid.
   F.S. Mengembalikan kode hasil:
        0 = berhasil, konsultasi menjadi elemen terakhir LK
        1 = dokter tidak ditemukan
        2 = pasien tidak ditemukan
        3 = dokter tidak praktik pada hari tersebut
        4 = pasien sudah terdaftar ke dokter itu pada tanggal yang sama
        Selain kode 0, LK tidak berubah. */

string pesanDaftar(int kode);
/* I.S. kode berasal dari daftarKonsultasi.
   F.S. Mengembalikan penjelasan dari kode tersebut. */

void printRiwayatPasien(adrNode root, ListKonsultasi LK, int noRM);
/* I.S. Terdefinisi root, LK, dan noRM.
   F.S. Pasien dicari lewat BST, lalu riwayat konsultasi dan total biayanya ditampilkan. */

int maxKonsultasiSpesialisasi(ListDokter LD, ListKonsultasi LK, string spesialisasi);
/* I.S. Terdefinisi LD, LK, dan spesialisasi.
   F.S. Mengembalikan jumlah konsultasi terbanyak di antara dokter spesialisasi itu. */

adrDokter findSpesialisasi(ListDokter LD, string spesialisasi);
/* I.S. Terdefinisi LD dan spesialisasi.
   F.S. Mengembalikan dokter pertama dengan spesialisasi itu, atau nullptr jika tidak ada. */

void printDokterTeratas(ListDokter LD, ListKonsultasi LK);
/* I.S. Terdefinisi LD dan LK.
   F.S. Menampilkan dokter dengan konsultasi terbanyak pada tiap spesialisasi.
        Jika jumlahnya seri, semua dokter yang seri ditampilkan. */

int pendapatanDokter(ListKonsultasi LK, adrDokter d);
/* I.S. Terdefinisi LK dan dokter d.
   F.S. Mengembalikan jumlah biaya seluruh konsultasi yang ditangani d. */

void printPendapatan(ListDokter LD, ListKonsultasi LK);
/* I.S. Terdefinisi LD dan LK.
   F.S. Menampilkan pendapatan per dokter dan total pendapatan klinik. */

void printPasienDariDokter(ListKonsultasi LK, adrDokter d);
/* I.S. Terdefinisi LK dan dokter d.
   F.S. Menampilkan konsultasi d beserta nama pasiennya. */

void printDokterDariPasien(ListKonsultasi LK, adrPasien p);
/* I.S. Terdefinisi LK dan pasien p.
   F.S. Menampilkan konsultasi p beserta nama dokternya. */

void printSemuaDokterPasien(ListDokter LD, ListKonsultasi LK);
/* I.S. Terdefinisi LD dan LK.
   F.S. Menampilkan seluruh dokter (parent) beserta pasiennya (child). */

void printSemuaPasienDokter(ListPasien LP, ListKonsultasi LK);
/* I.S. Terdefinisi LP dan LK.
   F.S. Menampilkan seluruh pasien (child) beserta dokternya (parent). */

void printListKonsultasi(ListKonsultasi LK);
/* I.S. Terdefinisi LK (mungkin kosong).
   F.S. Menampilkan seluruh konsultasi dalam bentuk tabel. */

void printAntrean(ListKonsultasi LK, adrDokter d, int tanggal);
/* I.S. Terdefinisi LK, dokter d, dan tanggal.
   F.S. Menampilkan antrean pasien d pada tanggal tersebut. */

int countAntrean(ListKonsultasi LK, adrDokter d, int tanggal);
/* I.S. Terdefinisi LK, dokter d, dan tanggal.
   F.S. Mengembalikan banyaknya pasien d pada tanggal tersebut. */

adrDokter cariDokterRujukan(ListDokter LD, ListKonsultasi LK, adrDokter asal,
                            string spesialisasi, int tanggal);
/* I.S. Terdefinisi LD, LK, dokter asal, spesialisasi tujuan, dan tanggal valid.
   F.S. Mengembalikan dokter selain asal dengan spesialisasi itu yang praktik pada
        tanggal tersebut dan antreannya paling sedikit, atau nullptr jika tidak ada. */

int countKeluhan(ListKonsultasi LK, string keluhan);
/* I.S. Terdefinisi LK dan keluhan.
   F.S. Mengembalikan banyaknya konsultasi dengan keluhan itu (huruf besar/kecil sama saja). */

adrKonsultasi findKeluhan(ListKonsultasi LK, string keluhan);
/* I.S. Terdefinisi LK dan keluhan.
   F.S. Mengembalikan konsultasi pertama dengan keluhan itu, atau nullptr jika tidak ada. */

void printStatistikKeluhan(ListKonsultasi LK);
/* I.S. Terdefinisi LK (mungkin kosong).
   F.S. Menampilkan jumlah tiap keluhan dan keluhan yang paling sering muncul. */

void isiDataContoh(ListDokter &LD, ListPasien &LP, ListKonsultasi &LK, adrNode &root);
/* I.S. LD, LP, LK, dan root sudah dibuat.
   F.S. Data contoh ditambahkan. Data yang ID atau nomor RM-nya sudah ada dilewati. */

void hapusSemua(ListDokter &LD, ListPasien &LP, ListKonsultasi &LK, adrNode &root);
/* I.S. LD, LP, LK, dan root terdefinisi.
   F.S. Seluruh memori dibebaskan, semua list dan BST kosong. */

#endif
