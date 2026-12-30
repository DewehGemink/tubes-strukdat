#include "menu.h"

void jeda() {
    string baris;
    cout << endl << "Tekan Enter untuk melanjutkan...";
    getline(cin, baris);
}

void formTambahDokter(ListDokter &LD) {
    Dokter x;
    x.id = bacaTeks("ID dokter     : ");
    if (findDokter(LD, x.id) != nullptr) {
        cout << "Gagal: ID dokter sudah dipakai." << endl;
    } else {
        x.nama = bacaTeks("Nama          : ");
        x.spesialisasi = bacaTeks("Spesialisasi  : ");
        cout << "Hari: 1=Senin 2=Selasa 3=Rabu 4=Kamis 5=Jumat 6=Sabtu 7=Minggu" << endl;
        setHariPraktik(x, bacaTeks("Hari praktik (contoh 135): "));
        while (teksHariPraktik(x) == "" && cin) {
            cout << "  Isi minimal satu angka 1 s.d. 7." << endl;
            setHariPraktik(x, bacaTeks("Hari praktik (contoh 135): "));
        }
        tambahDokter(LD, x);
        cout << "Dokter berhasil ditambahkan. Praktik: " << teksHariPraktik(x) << endl;
    }
}

void formTambahPasien(ListPasien &LP, adrNode &root) {
    Pasien x;
    x.noRM = bacaInt("Nomor RM : ", 1, 999999);
    if (searchNode(root, x.noRM) != nullptr) {
        cout << "Gagal: nomor RM sudah dipakai." << endl;
    } else {
        x.nama = bacaTeks("Nama     : ");
        x.usia = bacaInt("Usia     : ", 0, 150);
        tambahPasien(LP, root, x);
        cout << "Pasien berhasil ditambahkan ke list dan BST." << endl;
    }
}

void formDaftarKonsultasi(ListDokter LD, ListKonsultasi &LK, adrNode root) {
    adrDokter d;
    adrNode n;
    int tanggal, biaya, kode;
    string keluhan;

    printListDokter(LD);
    d = findDokter(LD, bacaTeks("ID dokter : "));
    if (d == nullptr) {
        cout << pesanDaftar(1) << endl;
    } else {
        n = searchNode(root, bacaInt("Nomor RM  : ", 1, 999999));
        if (n == nullptr) {
            cout << pesanDaftar(2) << endl;
        } else {
            cout << "Pasien    : " << n->info.pasien->info.nama << endl;
            tanggal = bacaTanggal("Tanggal");
            if (!d->info.praktik[hariDariTanggal(tanggal) - 1]) {
                cout << pesanDaftar(3) << endl;
                cout << formatTanggal(tanggal) << " adalah hari "
                     << namaHari(hariDariTanggal(tanggal)) << ", sedangkan "
                     << d->info.nama << " praktik: " << teksHariPraktik(d->info) << endl;
            } else {
                keluhan = bacaTeks("Keluhan   : ");
                biaya = bacaInt("Biaya (Rp): ", 0, 10000000);
                kode = daftarKonsultasi(LK, d, n->info.pasien, tanggal, keluhan, biaya);
                cout << pesanDaftar(kode) << endl;
                if (kode == 0) {
                    cout << "Nomor antrean: " << LK.last->info.noAntrean << " ("
                         << namaHari(hariDariTanggal(tanggal)) << ", " << formatTanggal(tanggal)
                         << ")" << endl;
                }
            }
        }
    }
}

void formHapusDokter(ListDokter &LD, ListKonsultasi &LK) {
    adrDokter d = findDokter(LD, bacaTeks("ID dokter yang dihapus: "));
    if (d == nullptr) {
        cout << "Dokter tidak ditemukan." << endl;
    } else {
        cout << d->info.nama << " memiliki " << countKonsultasiDokter(LK, d)
             << " konsultasi yang ikut terhapus." << endl;
        if (konfirmasi("Lanjutkan?")) {
            hapusDokter(LD, LK, d);
            cout << "Dokter beserta relasinya berhasil dihapus." << endl;
        } else {
            cout << "Penghapusan dibatalkan." << endl;
        }
    }
}

void formHapusPasien(ListPasien &LP, ListKonsultasi &LK, adrNode &root) {
    adrNode n = searchNode(root, bacaInt("Nomor RM yang dihapus: ", 1, 999999));
    if (n == nullptr) {
        cout << "Pasien tidak ditemukan." << endl;
    } else {
        cout << n->info.pasien->info.nama << " pernah ditangani "
             << countDokterPasien(LK, n->info.pasien)
             << " dokter. Seluruh konsultasinya ikut terhapus." << endl;
        if (konfirmasi("Lanjutkan?")) {
            hapusPasien(LP, LK, root, n->info.pasien);
            cout << "Pasien berhasil dihapus dari list, relasi, dan BST." << endl;
        } else {
            cout << "Penghapusan dibatalkan." << endl;
        }
    }
}

void formHapusKonsultasi(ListDokter LD, ListKonsultasi &LK, adrNode root) {
    adrDokter d;
    adrNode n;
    adrKonsultasi r = nullptr;

    printListKonsultasi(LK);
    d = findDokter(LD, bacaTeks("ID dokter : "));
    n = searchNode(root, bacaInt("Nomor RM  : ", 1, 999999));
    if (d == nullptr || n == nullptr) {
        cout << "Dokter atau pasien tidak ditemukan." << endl;
    } else {
        r = findKonsultasi(LK, d, n->info.pasien, bacaTanggal("Tanggal"));
        if (r == nullptr) {
            cout << "Konsultasi tidak ditemukan." << endl;
        } else {
            removeKonsultasi(LK, r);
            cout << "Konsultasi berhasil dihapus." << endl;
        }
    }
}

void formCekRelasi(ListDokter LD, ListPasien LP, ListKonsultasi LK) {
    adrDokter d = findDokter(LD, bacaTeks("ID dokter : "));
    adrPasien p = findPasien(LP, bacaInt("Nomor RM  : ", 1, 999999));
    if (d == nullptr || p == nullptr) {
        cout << "Dokter atau pasien tidak ditemukan." << endl;
    } else if (findRelasi(LK, d, p) != nullptr) {
        cout << p->info.nama << " PERNAH berkonsultasi ke " << d->info.nama << "." << endl;
    } else {
        cout << p->info.nama << " BELUM pernah berkonsultasi ke " << d->info.nama << "." << endl;
    }
}

void formRujukan(ListDokter LD, ListKonsultasi &LK, adrNode root) {
    adrDokter asal, tujuan;
    adrNode n;
    adrKonsultasi r;
    string spesialisasi;
    int tanggal, biaya, kode;

    asal = findDokter(LD, bacaTeks("ID dokter perujuk : "));
    n = searchNode(root, bacaInt("Nomor RM pasien   : ", 1, 999999));
    if (asal == nullptr || n == nullptr) {
        cout << "Dokter atau pasien tidak ditemukan." << endl;
    } else {
        r = findRelasi(LK, asal, n->info.pasien);
        if (r == nullptr) {
            cout << "Pasien belum pernah berkonsultasi ke dokter perujuk." << endl;
        } else {
            spesialisasi = bacaTeks("Spesialisasi tujuan: ");
            tanggal = bacaTanggal("Tanggal rujukan");
            tujuan = cariDokterRujukan(LD, LK, asal, spesialisasi, tanggal);
            if (tujuan == nullptr) {
                cout << "Tidak ada dokter " << spesialisasi << " yang praktik pada hari "
                     << namaHari(hariDariTanggal(tanggal)) << "." << endl;
            } else {
                cout << "Dokter tujuan: " << tujuan->info.nama << " (antrean saat ini "
                     << countAntrean(LK, tujuan, tanggal) << ")" << endl;
                biaya = bacaInt("Biaya (Rp): ", 0, 10000000);
                kode = daftarKonsultasi(LK, tujuan, n->info.pasien, tanggal,
                                        bacaTeks("Keluhan   : "), biaya);
                cout << pesanDaftar(kode) << endl;
                if (kode == 0) {
                    cout << "Nomor antrean: " << LK.last->info.noAntrean << endl;
                }
            }
        }
    }
}

void menuDokter(ListDokter &LD, ListKonsultasi &LK) {
    int pilihan = -1;
    adrDokter d;
    while (pilihan != 0) {
        judul("DATA DOKTER");
        cout << "1. Tambah dokter" << endl;
        cout << "2. Tampilkan semua dokter" << endl;
        cout << "3. Cari dokter dan hitung pasiennya" << endl;
        cout << "4. Hapus dokter beserta relasinya" << endl;
        cout << "0. Kembali" << endl;
        pilihan = bacaInt("Pilihan: ", 0, 4);
        cout << endl;
        if (pilihan == 1) {
            formTambahDokter(LD);
        } else if (pilihan == 2) {
            printListDokter(LD);
        } else if (pilihan == 3) {
            d = findDokter(LD, bacaTeks("ID dokter: "));
            if (d == nullptr) {
                cout << "Dokter tidak ditemukan." << endl;
            } else {
                printHeaderDokter(80);
                printDokter(d);
                cout << endl << "Jumlah pasien    : " << countPasienDokter(LK, d) << endl;
                cout << "Jumlah konsultasi: " << countKonsultasiDokter(LK, d) << endl;
                printPasienDariDokter(LK, d);
            }
        } else if (pilihan == 4) {
            formHapusDokter(LD, LK);
        }
        if (pilihan != 0) {
            jeda();
        }
    }
}

void menuPasien(ListPasien &LP, ListKonsultasi &LK, adrNode &root) {
    int pilihan = -1;
    adrPasien p;
    while (pilihan != 0) {
        judul("DATA PASIEN");
        cout << "1. Tambah pasien" << endl;
        cout << "2. Tampilkan semua pasien" << endl;
        cout << "3. Cari pasien dan hitung dokternya" << endl;
        cout << "4. Hapus pasien beserta relasinya" << endl;
        cout << "0. Kembali" << endl;
        pilihan = bacaInt("Pilihan: ", 0, 4);
        cout << endl;
        if (pilihan == 1) {
            formTambahPasien(LP, root);
        } else if (pilihan == 2) {
            printListPasien(LP);
        } else if (pilihan == 3) {
            p = findPasien(LP, bacaInt("Nomor RM: ", 1, 999999));
            if (p == nullptr) {
                cout << "Pasien tidak ditemukan." << endl;
            } else {
                printHeaderPasien(44);
                printPasien(p);
                cout << endl << "Jumlah dokter: " << countDokterPasien(LK, p) << endl;
                printDokterDariPasien(LK, p);
            }
        } else if (pilihan == 4) {
            formHapusPasien(LP, LK, root);
        }
        if (pilihan != 0) {
            jeda();
        }
    }
}

void menuKonsultasi(ListDokter LD, ListPasien LP, ListKonsultasi &LK, adrNode root) {
    int pilihan = -1;
    adrDokter d;
    while (pilihan != 0) {
        judul("KONSULTASI (RELASI DOKTER - PASIEN)");
        cout << "1. Daftarkan konsultasi" << endl;
        cout << "2. Tampilkan semua konsultasi" << endl;
        cout << "3. Hapus konsultasi tertentu" << endl;
        cout << "4. Cek relasi dokter dan pasien" << endl;
        cout << "5. Tampilkan semua dokter beserta pasiennya" << endl;
        cout << "6. Tampilkan semua pasien beserta dokternya" << endl;
        cout << "7. Lihat antrean dokter per tanggal" << endl;
        cout << "8. Rujuk pasien ke spesialis lain" << endl;
        cout << "0. Kembali" << endl;
        pilihan = bacaInt("Pilihan: ", 0, 8);
        cout << endl;
        if (pilihan == 1) {
            formDaftarKonsultasi(LD, LK, root);
        } else if (pilihan == 2) {
            printListKonsultasi(LK);
        } else if (pilihan == 3) {
            formHapusKonsultasi(LD, LK, root);
        } else if (pilihan == 4) {
            formCekRelasi(LD, LP, LK);
        } else if (pilihan == 5) {
            printSemuaDokterPasien(LD, LK);
        } else if (pilihan == 6) {
            printSemuaPasienDokter(LP, LK);
        } else if (pilihan == 7) {
            d = findDokter(LD, bacaTeks("ID dokter: "));
            if (d == nullptr) {
                cout << "Dokter tidak ditemukan." << endl;
            } else {
                printAntrean(LK, d, bacaTanggal("Tanggal"));
            }
        } else if (pilihan == 8) {
            formRujukan(LD, LK, root);
        }
        if (pilihan != 0) {
            jeda();
        }
    }
}

void menuBST(adrNode root) {
    int pilihan = -1;
    adrNode n;
    while (pilihan != 0) {
        judul("BST PASIEN (KEY: NOMOR REKAM MEDIS)");
        cout << "1. Cari pasien berdasarkan nomor RM" << endl;
        cout << "2. Traversal in-order" << endl;
        cout << "3. Traversal pre-order" << endl;
        cout << "4. Traversal post-order" << endl;
        cout << "5. Minimum, maksimum, tinggi, dan jumlah node" << endl;
        cout << "6. Tampilkan bentuk pohon" << endl;
        cout << "0. Kembali" << endl;
        pilihan = bacaInt("Pilihan: ", 0, 6);
        cout << endl;
        if (pilihan != 0 && root == nullptr) {
            cout << "BST masih kosong." << endl;
        } else if (pilihan == 1) {
            n = searchNode(root, bacaInt("Nomor RM: ", 1, 999999));
            if (n == nullptr) {
                cout << "Pasien tidak ditemukan di BST." << endl;
            } else {
                printHeaderPasien(44);
                printPasien(n->info.pasien);
            }
        } else if (pilihan == 2) {
            printHeaderPasien(44);
            printInOrder(root);
        } else if (pilihan == 3) {
            printHeaderPasien(44);
            printPreOrder(root);
        } else if (pilihan == 4) {
            printHeaderPasien(44);
            printPostOrder(root);
        } else if (pilihan == 5) {
            cout << "RM minimum  : " << getMinNode(root)->info.noRM << " ("
                 << getMinNode(root)->info.pasien->info.nama << ")" << endl;
            cout << "RM maksimum : " << getMaxNode(root)->info.noRM << " ("
                 << getMaxNode(root)->info.pasien->info.nama << ")" << endl;
            cout << "Tinggi pohon: " << heightTree(root) << endl;
            cout << "Jumlah node : " << countNode(root) << endl;
        } else if (pilihan == 6) {
            cout << "(akar di kiri, subtree kanan di atas)" << endl << endl;
            printBentukPohon(root, 0);
        }
        if (pilihan != 0) {
            jeda();
        }
    }
}

void menuLaporan(ListDokter LD, ListKonsultasi LK, adrNode root) {
    int pilihan = -1;
    while (pilihan != 0) {
        judul("LAPORAN KLINIK");
        cout << "1. Riwayat konsultasi pasien (dicari lewat BST)" << endl;
        cout << "2. Dokter dengan konsultasi terbanyak per spesialisasi" << endl;
        cout << "3. Pendapatan klinik per dokter" << endl;
        cout << "4. Statistik keluhan" << endl;
        cout << "0. Kembali" << endl;
        pilihan = bacaInt("Pilihan: ", 0, 4);
        cout << endl;
        if (pilihan == 1) {
            printRiwayatPasien(root, LK, bacaInt("Nomor RM: ", 1, 999999));
        } else if (pilihan == 2) {
            printDokterTeratas(LD, LK);
        } else if (pilihan == 3) {
            printPendapatan(LD, LK);
        } else if (pilihan == 4) {
            printStatistikKeluhan(LK);
        }
        if (pilihan != 0) {
            jeda();
        }
    }
}

void menuUtama(ListDokter &LD, ListPasien &LP, ListKonsultasi &LK, adrNode &root) {
    int pilihan = -1;
    while (pilihan != 0) {
        judul("SISTEM KONSULTASI DOKTER DAN PASIEN");
        cout << "1. Data dokter" << endl;
        cout << "2. Data pasien" << endl;
        cout << "3. Konsultasi" << endl;
        cout << "4. BST pasien" << endl;
        cout << "5. Laporan klinik" << endl;
        cout << "6. Muat data contoh" << endl;
        cout << "0. Keluar" << endl;
        pilihan = bacaInt("Pilihan: ", 0, 6);
        if (pilihan == 1) {
            menuDokter(LD, LK);
        } else if (pilihan == 2) {
            menuPasien(LP, LK, root);
        } else if (pilihan == 3) {
            menuKonsultasi(LD, LP, LK, root);
        } else if (pilihan == 4) {
            menuBST(root);
        } else if (pilihan == 5) {
            menuLaporan(LD, LK, root);
        } else if (pilihan == 6) {
            isiDataContoh(LD, LP, LK, root);
            cout << "Data contoh sudah dimuat." << endl;
            jeda();
        }
    }
}
