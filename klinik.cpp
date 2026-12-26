#include "klinik.h"

bool tambahDokter(ListDokter &LD, Dokter x) {
    bool berhasil = findDokter(LD, x.id) == nullptr;
    if (berhasil) {
        insertLastDokter(LD, createElmDokter(x));
    }
    return berhasil;
}

bool tambahPasien(ListPasien &LP, adrNode &root, Pasien x) {
    adrPasien p;
    bool berhasil = searchNode(root, x.noRM) == nullptr;
    if (berhasil) {
        p = createElmPasien(x);
        insertFirstPasien(LP, p);
        insertNode(root, createNode(p));
    }
    return berhasil;
}

void hapusDokter(ListDokter &LD, ListKonsultasi &LK, adrDokter d) {
    removeRelasiDokter(LK, d);
    removeDokter(LD, d);
}

void hapusPasien(ListPasien &LP, ListKonsultasi &LK, adrNode &root, adrPasien p) {
    removeRelasiPasien(LK, p);
    deleteNode(root, p->info.noRM);
    removePasien(LP, p);
}

int nomorAntreanBaru(ListKonsultasi LK, adrDokter d, int tanggal) {
    int terbesar = 0;
    adrKonsultasi r = LK.first;
    while (r != nullptr) {
        if (r->dokter == d && r->info.tanggal == tanggal && r->info.noAntrean > terbesar) {
            terbesar = r->info.noAntrean;
        }
        r = r->next;
    }
    return terbesar + 1;
}

int daftarKonsultasi(ListKonsultasi &LK, adrDokter d, adrPasien p, int tanggal,
                     string keluhan, int biaya) {
    int kode = 0;
    Konsultasi x;

    if (d == nullptr) {
        kode = 1;
    } else if (p == nullptr) {
        kode = 2;
    } else if (!d->info.praktik[hariDariTanggal(tanggal) - 1]) {
        kode = 3;
    } else if (findKonsultasi(LK, d, p, tanggal) != nullptr) {
        kode = 4;
    } else {
        x.tanggal = tanggal;
        x.noAntrean = nomorAntreanBaru(LK, d, tanggal);
        x.keluhan = keluhan;
        x.biaya = biaya;
        insertLastKonsultasi(LK, createElmKonsultasi(x, d, p));
    }
    return kode;
}

string pesanDaftar(int kode) {
    string pesan = "Konsultasi berhasil didaftarkan.";
    if (kode == 1) {
        pesan = "Gagal: dokter tidak ditemukan.";
    } else if (kode == 2) {
        pesan = "Gagal: pasien tidak ditemukan.";
    } else if (kode == 3) {
        pesan = "Gagal: dokter tidak praktik pada hari tersebut.";
    } else if (kode == 4) {
        pesan = "Gagal: pasien sudah terdaftar ke dokter ini pada tanggal tersebut.";
    }
    return pesan;
}

void printRiwayatPasien(adrNode root, ListKonsultasi LK, int noRM) {
    adrNode n = searchNode(root, noRM);
    adrPasien p;
    adrKonsultasi r;
    int total = 0;

    if (n == nullptr) {
        cout << "Pasien dengan nomor RM " << noRM << " tidak ditemukan." << endl;
    } else {
        p = n->info.pasien;
        cout << "No. RM : " << p->info.noRM << endl;
        cout << "Nama   : " << p->info.nama << endl;
        cout << "Usia   : " << p->info.usia << " tahun" << endl;
        printDokterDariPasien(LK, p);
        r = LK.first;
        while (r != nullptr) {
            if (r->pasien == p) {
                total = total + r->info.biaya;
            }
            r = r->next;
        }
        cout << "Total biaya: " << formatRupiah(total) << endl;
    }
}

int maxKonsultasiSpesialisasi(ListDokter LD, ListKonsultasi LK, string spesialisasi) {
    int maks = 0;
    int jumlah;
    adrDokter d = LD.first;
    while (d != nullptr) {
        if (samaTeks(d->info.spesialisasi, spesialisasi)) {
            jumlah = countKonsultasiDokter(LK, d);
            if (jumlah > maks) {
                maks = jumlah;
            }
        }
        d = d->next;
    }
    return maks;
}

adrDokter findSpesialisasi(ListDokter LD, string spesialisasi) {
    adrDokter d = LD.first;
    while (d != nullptr && !samaTeks(d->info.spesialisasi, spesialisasi)) {
        d = d->next;
    }
    return d;
}

void printDokterTeratas(ListDokter LD, ListKonsultasi LK) {
    adrDokter d = LD.first;
    adrDokter e;
    int maks;

    if (isEmptyDokter(LD)) {
        cout << "Belum ada data dokter." << endl;
    }
    while (d != nullptr) {
        if (findSpesialisasi(LD, d->info.spesialisasi) == d) {
            maks = maxKonsultasiSpesialisasi(LD, LK, d->info.spesialisasi);
            cout << "Spesialisasi " << d->info.spesialisasi << ":" << endl;
            if (maks == 0) {
                cout << "  (belum ada konsultasi)" << endl;
            } else {
                e = d;
                while (e != nullptr) {
                    if (samaTeks(e->info.spesialisasi, d->info.spesialisasi)
                        && countKonsultasiDokter(LK, e) == maks) {
                        cout << "  " << e->info.id << " - " << e->info.nama << " ("
                             << maks << " konsultasi)" << endl;
                    }
                    e = e->next;
                }
            }
        }
        d = d->next;
    }
}

int pendapatanDokter(ListKonsultasi LK, adrDokter d) {
    int total = 0;
    adrKonsultasi r = LK.first;
    while (r != nullptr) {
        if (r->dokter == d) {
            total = total + r->info.biaya;
        }
        r = r->next;
    }
    return total;
}

void printPendapatan(ListDokter LD, ListKonsultasi LK) {
    adrDokter d = LD.first;
    int total = 0;
    int pendapatan;

    if (isEmptyDokter(LD)) {
        cout << "Belum ada data dokter." << endl;
    } else {
        garis(70);
        cout << left << setw(8) << "ID" << setw(26) << "Nama" << right << setw(12)
             << "Konsultasi" << setw(24) << "Pendapatan" << endl;
        garis(70);
        while (d != nullptr) {
            pendapatan = pendapatanDokter(LK, d);
            total = total + pendapatan;
            cout << left << setw(8) << potong(d->info.id, 8) << setw(26)
                 << potong(d->info.nama, 26) << right << setw(12)
                 << countKonsultasiDokter(LK, d) << setw(24) << formatRupiah(pendapatan) << endl;
            d = d->next;
        }
        garis(70);
        cout << left << setw(46) << "Total pendapatan klinik" << right << setw(24)
             << formatRupiah(total) << left << endl;
    }
}

void printPasienDariDokter(ListKonsultasi LK, adrDokter d) {
    adrKonsultasi r = LK.first;
    if (countKonsultasiDokter(LK, d) == 0) {
        cout << "  (belum memiliki pasien)" << endl;
    }
    while (r != nullptr) {
        if (r->dokter == d) {
            cout << "  -> " << left << setw(8) << r->pasien->info.noRM << setw(22)
                 << potong(r->pasien->info.nama, 22) << setw(12)
                 << formatTanggal(r->info.tanggal) << setw(24) << potong(r->info.keluhan, 24)
                 << formatRupiah(r->info.biaya) << endl;
        }
        r = r->next;
    }
}

void printDokterDariPasien(ListKonsultasi LK, adrPasien p) {
    adrKonsultasi r = LK.first;
    if (countDokterPasien(LK, p) == 0) {
        cout << "  (belum pernah konsultasi)" << endl;
    }
    while (r != nullptr) {
        if (r->pasien == p) {
            cout << "  -> " << left << setw(8) << potong(r->dokter->info.id, 8) << setw(22)
                 << potong(r->dokter->info.nama, 22) << setw(12)
                 << formatTanggal(r->info.tanggal) << setw(24) << potong(r->info.keluhan, 24)
                 << formatRupiah(r->info.biaya) << endl;
        }
        r = r->next;
    }
}

void printSemuaDokterPasien(ListDokter LD, ListKonsultasi LK) {
    adrDokter d = LD.first;
    if (isEmptyDokter(LD)) {
        cout << "Belum ada data dokter." << endl;
    }
    while (d != nullptr) {
        cout << "[" << d->info.id << "] " << d->info.nama << " - " << d->info.spesialisasi
             << " (" << countPasienDokter(LK, d) << " pasien, "
             << countKonsultasiDokter(LK, d) << " konsultasi)" << endl;
        printPasienDariDokter(LK, d);
        d = d->next;
    }
}

void printSemuaPasienDokter(ListPasien LP, ListKonsultasi LK) {
    adrPasien p = LP.first;
    if (isEmptyPasien(LP)) {
        cout << "Belum ada data pasien." << endl;
    }
    while (p != nullptr) {
        cout << "[" << p->info.noRM << "] " << p->info.nama << ", " << p->info.usia
             << " tahun (" << countDokterPasien(LK, p) << " dokter)" << endl;
        printDokterDariPasien(LK, p);
        p = p->next;
    }
}

void printListKonsultasi(ListKonsultasi LK) {
    adrKonsultasi r = LK.first;
    if (isEmptyKonsultasi(LK)) {
        cout << "Belum ada data konsultasi." << endl;
    } else {
        garis(100);
        cout << left << setw(12) << "Tanggal" << setw(8) << "Hari" << setw(5) << "No"
             << setw(22) << "Dokter" << setw(20) << "Pasien" << setw(20) << "Keluhan"
             << "Biaya" << endl;
        garis(100);
        while (r != nullptr) {
            cout << left << setw(12) << formatTanggal(r->info.tanggal) << setw(8)
                 << namaHari(hariDariTanggal(r->info.tanggal)) << setw(5) << r->info.noAntrean
                 << setw(22) << potong(r->dokter->info.nama, 22) << setw(20)
                 << potong(r->pasien->info.nama, 20) << setw(20) << potong(r->info.keluhan, 20)
                 << formatRupiah(r->info.biaya) << endl;
            r = r->next;
        }
        garis(100);
    }
}

int countAntrean(ListKonsultasi LK, adrDokter d, int tanggal) {
    int jumlah = 0;
    adrKonsultasi r = LK.first;
    while (r != nullptr) {
        if (r->dokter == d && r->info.tanggal == tanggal) {
            jumlah++;
        }
        r = r->next;
    }
    return jumlah;
}

void printAntrean(ListKonsultasi LK, adrDokter d, int tanggal) {
    adrKonsultasi r = LK.first;
    cout << "Antrean " << d->info.nama << ", " << namaHari(hariDariTanggal(tanggal)) << " "
         << formatTanggal(tanggal) << endl;
    if (countAntrean(LK, d, tanggal) == 0) {
        cout << "  (tidak ada antrean)" << endl;
    }
    while (r != nullptr) {
        if (r->dokter == d && r->info.tanggal == tanggal) {
            cout << "  " << r->info.noAntrean << ". " << r->pasien->info.nama << " (RM "
                 << r->pasien->info.noRM << ") - " << r->info.keluhan << endl;
        }
        r = r->next;
    }
}

adrDokter cariDokterRujukan(ListDokter LD, ListKonsultasi LK, adrDokter asal,
                            string spesialisasi, int tanggal) {
    adrDokter hasil = nullptr;
    adrDokter d = LD.first;
    int hari = hariDariTanggal(tanggal);
    while (d != nullptr) {
        if (d != asal && samaTeks(d->info.spesialisasi, spesialisasi)
            && d->info.praktik[hari - 1]) {
            if (hasil == nullptr
                || countAntrean(LK, d, tanggal) < countAntrean(LK, hasil, tanggal)) {
                hasil = d;
            }
        }
        d = d->next;
    }
    return hasil;
}

int countKeluhan(ListKonsultasi LK, string keluhan) {
    int jumlah = 0;
    adrKonsultasi r = LK.first;
    while (r != nullptr) {
        if (samaTeks(r->info.keluhan, keluhan)) {
            jumlah++;
        }
        r = r->next;
    }
    return jumlah;
}

adrKonsultasi findKeluhan(ListKonsultasi LK, string keluhan) {
    adrKonsultasi r = LK.first;
    while (r != nullptr && !samaTeks(r->info.keluhan, keluhan)) {
        r = r->next;
    }
    return r;
}

void printStatistikKeluhan(ListKonsultasi LK) {
    adrKonsultasi r = LK.first;
    int maks = 0;
    int jumlah;

    if (isEmptyKonsultasi(LK)) {
        cout << "Belum ada data konsultasi." << endl;
    } else {
        while (r != nullptr) {
            if (findKeluhan(LK, r->info.keluhan) == r) {
                jumlah = countKeluhan(LK, r->info.keluhan);
                cout << left << setw(26) << potong(r->info.keluhan, 26) << setw(4) << jumlah
                     << string(jumlah, '#') << endl;
                if (jumlah > maks) {
                    maks = jumlah;
                }
            }
            r = r->next;
        }
        cout << endl << "Paling sering muncul (" << maks << " kali):" << endl;
        r = LK.first;
        while (r != nullptr) {
            if (findKeluhan(LK, r->info.keluhan) == r
                && countKeluhan(LK, r->info.keluhan) == maks) {
                cout << "  - " << r->info.keluhan << endl;
            }
            r = r->next;
        }
    }
}

void isiDataContoh(ListDokter &LD, ListPasien &LP, ListKonsultasi &LK, adrNode &root) {
    const int ND = 5, NP = 8, NK = 10;
    string idDokter[ND] = {"D01", "D02", "D03", "D04", "D05"};
    string namaDokter[ND] = {"dr. Diksatya", "dr. Ilman Baruna", "dr. Razan Mahardhika",
                             "dr. Gede", "dr. Agung"};
    string spesialis[ND] = {"Umum", "Umum", "Jantung", "Anak", "Kulit"};
    string hari[ND] = {"12345", "246", "135", "124", "36"};

    int noRM[NP] = {1050, 1030, 1070, 1020, 1040, 1060, 1080, 1010};
    string namaPasien[NP] = {"Aldora", "Cokro", "Yudis", "Sastra",
                             "Suryadi", "Satria", "Dawuh", "Pony"};
    int usia[NP] = {28, 45, 7, 33, 21, 60, 5, 52};

    string kDokter[NK] = {"D01", "D01", "D03", "D04", "D02", "D05", "D03", "D01", "D04", "D02"};
    int kPasien[NK] = {1050, 1030, 1060, 1070, 1050, 1040, 1010, 1020, 1080, 1030};
    int kTanggal[NK] = {20261221, 20261221, 20261221, 20261222, 20261222,
                        20261223, 20261223, 20261224, 20261224, 20261226};
    string kKeluhan[NK] = {"Demam", "Batuk", "Nyeri dada", "Demam", "Sakit kepala",
                           "Gatal-gatal", "Nyeri dada", "Demam", "Batuk", "Demam"};
    int kBiaya[NK] = {100000, 100000, 350000, 200000, 120000,
                      250000, 350000, 100000, 200000, 120000};
    Dokter x;
    Pasien y;

    for (int i = 0; i < ND; i++) {
        x.id = idDokter[i];
        x.nama = namaDokter[i];
        x.spesialisasi = spesialis[i];
        setHariPraktik(x, hari[i]);
        tambahDokter(LD, x);
    }
    for (int i = 0; i < NP; i++) {
        y.noRM = noRM[i];
        y.nama = namaPasien[i];
        y.usia = usia[i];
        tambahPasien(LP, root, y);
    }
    for (int i = 0; i < NK; i++) {
        daftarKonsultasi(LK, findDokter(LD, kDokter[i]), findPasien(LP, kPasien[i]),
                         kTanggal[i], kKeluhan[i], kBiaya[i]);
    }
}

void hapusSemua(ListDokter &LD, ListPasien &LP, ListKonsultasi &LK, adrNode &root) {
    while (!isEmptyKonsultasi(LK)) {
        removeKonsultasi(LK, LK.first);
    }
    deleteTree(root);
    while (!isEmptyPasien(LP)) {
        removePasien(LP, LP.first);
    }
    while (!isEmptyDokter(LD)) {
        removeDokter(LD, LD.first);
    }
}
