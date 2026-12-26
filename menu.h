#ifndef MENU_H
#define MENU_H

#include "klinik.h"

void jeda();
/* I.S. -
   F.S. Program menunggu pengguna menekan Enter. */

void formTambahDokter(ListDokter &LD);
/* I.S. Terdefinisi LD.
   F.S. Dokter hasil input ditambahkan ke LD jika ID belum dipakai. */

void formTambahPasien(ListPasien &LP, adrNode &root);
/* I.S. Terdefinisi LP dan root.
   F.S. Pasien hasil input ditambahkan ke LP dan BST jika nomor RM belum dipakai. */

void formDaftarKonsultasi(ListDokter LD, ListKonsultasi &LK, adrNode root);
/* I.S. Terdefinisi LD, LK, dan root.
   F.S. Konsultasi hasil input ditambahkan ke LK jika memenuhi syarat. */

void formHapusDokter(ListDokter &LD, ListKonsultasi &LK);
/* I.S. Terdefinisi LD dan LK.
   F.S. Dokter yang dipilih beserta konsultasinya terhapus jika dikonfirmasi. */

void formHapusPasien(ListPasien &LP, ListKonsultasi &LK, adrNode &root);
/* I.S. Terdefinisi LP, LK, dan root.
   F.S. Pasien yang dipilih beserta konsultasinya terhapus jika dikonfirmasi. */

void formHapusKonsultasi(ListDokter LD, ListKonsultasi &LK, adrNode root);
/* I.S. Terdefinisi LD, LK, dan root.
   F.S. Satu konsultasi yang dipilih terhapus dari LK jika ditemukan. */

void formCekRelasi(ListDokter LD, ListPasien LP, ListKonsultasi LK);
/* I.S. Terdefinisi LD, LP, dan LK.
   F.S. Menampilkan apakah dokter dan pasien yang dipilih saling berelasi. */

void formRujukan(ListDokter LD, ListKonsultasi &LK, adrNode root);
/* I.S. Terdefinisi LD, LK, dan root.
   F.S. Pasien didaftarkan ke dokter spesialis lain jika ada yang tersedia. */

void menuDokter(ListDokter &LD, ListKonsultasi &LK);
/* I.S. Terdefinisi LD dan LK.
   F.S. Menjalankan menu data dokter sampai pengguna memilih kembali. */

void menuPasien(ListPasien &LP, ListKonsultasi &LK, adrNode &root);
/* I.S. Terdefinisi LP, LK, dan root.
   F.S. Menjalankan menu data pasien sampai pengguna memilih kembali. */

void menuKonsultasi(ListDokter LD, ListPasien LP, ListKonsultasi &LK, adrNode root);
/* I.S. Terdefinisi LD, LP, LK, dan root.
   F.S. Menjalankan menu konsultasi sampai pengguna memilih kembali. */

void menuBST(adrNode root);
/* I.S. Terdefinisi root.
   F.S. Menjalankan menu BST sampai pengguna memilih kembali. */

void menuLaporan(ListDokter LD, ListKonsultasi LK, adrNode root);
/* I.S. Terdefinisi LD, LK, dan root.
   F.S. Menjalankan menu laporan sampai pengguna memilih kembali. */

void menuUtama(ListDokter &LD, ListPasien &LP, ListKonsultasi &LK, adrNode &root);
/* I.S. LD, LP, LK, dan root sudah dibuat.
   F.S. Menjalankan program sampai pengguna memilih keluar. */

#endif
