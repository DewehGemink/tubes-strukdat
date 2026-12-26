#ifndef UTIL_H
#define UTIL_H

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

string hurufKecil(string s);
/* I.S. Terdefinisi string s.
   F.S. Mengembalikan salinan s dengan seluruh huruf menjadi huruf kecil. */

bool samaTeks(string a, string b);
/* I.S. Terdefinisi string a dan b.
   F.S. Mengembalikan true jika a sama dengan b tanpa membedakan huruf besar/kecil. */

string potong(string s, int lebar);
/* I.S. Terdefinisi string s dan lebar kolom (lebar > 2).
   F.S. Mengembalikan s yang panjangnya kurang dari lebar, agar tabel tetap rapi. */

string formatRupiah(int nilai);
/* I.S. Terdefinisi nilai >= 0.
   F.S. Mengembalikan teks rupiah, contoh 150000 menjadi "Rp150.000". */

void garis(int panjang);
/* I.S. Terdefinisi panjang.
   F.S. Menampilkan garis '-' sebanyak panjang di layar. */

void judul(string teks);
/* I.S. Terdefinisi teks.
   F.S. Menampilkan teks sebagai judul halaman di layar. */

bool tanggalValid(int tanggal);
/* I.S. Terdefinisi tanggal dengan format YYYYMMDD.
   F.S. Mengembalikan true jika tanggal ada di kalender (tahun 1900 s.d. 2100). */

int hariDariTanggal(int tanggal);
/* I.S. Terdefinisi tanggal valid dengan format YYYYMMDD.
   F.S. Mengembalikan nomor hari: 1 = Senin, 2 = Selasa, ..., 7 = Minggu. */

string namaHari(int hari);
/* I.S. Terdefinisi hari (1 s.d. 7).
   F.S. Mengembalikan nama hari, atau "-" jika hari di luar rentang. */

string formatTanggal(int tanggal);
/* I.S. Terdefinisi tanggal dengan format YYYYMMDD.
   F.S. Mengembalikan teks tanggal dengan format DD-MM-YYYY. */

int bacaInt(string pesan, int minimum, int maksimum);
/* I.S. Terdefinisi pesan dan rentang nilai yang diterima.
   F.S. Mengembalikan bilangan bulat masukan pengguna di dalam rentang.
        Input diulang selama belum valid. Jika input habis, mengembalikan minimum. */

string bacaTeks(string pesan);
/* I.S. Terdefinisi pesan.
   F.S. Mengembalikan teks masukan pengguna yang tidak kosong dan tidak diawali spasi. */

int bacaTanggal(string pesan);
/* I.S. Terdefinisi pesan.
   F.S. Mengembalikan tanggal valid dengan format YYYYMMDD. */

bool konfirmasi(string pesan);
/* I.S. Terdefinisi pesan pertanyaan.
   F.S. Mengembalikan true jika pengguna menjawab y. */

#endif
