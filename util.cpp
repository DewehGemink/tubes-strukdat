#include "util.h"

string hurufKecil(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] - 'A' + 'a';
        }
    }
    return s;
}

bool samaTeks(string a, string b) {
    return hurufKecil(a) == hurufKecil(b);
}

string potong(string s, int lebar) {
    if ((int)s.length() >= lebar) {
        s = s.substr(0, lebar - 2) + ".";
    }
    return s;
}

string formatRupiah(int nilai) {
    string angka = to_string(nilai);
    string hasil = "";
    int n = angka.length();
    for (int i = 0; i < n; i++) {
        if (i > 0 && (n - i) % 3 == 0) {
            hasil = hasil + ".";
        }
        hasil = hasil + angka[i];
    }
    return "Rp" + hasil;
}

void garis(int panjang) {
    cout << string(panjang, '-') << endl;
}

void judul(string teks) {
    cout << endl << string(60, '=') << endl;
    cout << "  " << teks << endl;
    cout << string(60, '=') << endl;
}

bool tanggalValid(int tanggal) {
    int tahun = tanggal / 10000;
    int bulan = (tanggal / 100) % 100;
    int hari = tanggal % 100;
    int jumlahHari = 31;

    if (bulan == 4 || bulan == 6 || bulan == 9 || bulan == 11) {
        jumlahHari = 30;
    } else if (bulan == 2) {
        jumlahHari = 28;
        if ((tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0) {
            jumlahHari = 29;
        }
    }
    return tahun >= 1900 && tahun <= 2100 && bulan >= 1 && bulan <= 12
           && hari >= 1 && hari <= jumlahHari;
}

int hariDariTanggal(int tanggal) {
    int tahun = tanggal / 10000;
    int bulan = (tanggal / 100) % 100;
    int hari = tanggal % 100;
    int h;

    if (bulan < 3) {
        bulan = bulan + 12;
        tahun = tahun - 1;
    }
    h = (hari + 13 * (bulan + 1) / 5 + tahun + tahun / 4 - tahun / 100 + tahun / 400) % 7;
    return (h + 5) % 7 + 1;
}

string namaHari(int hari) {
    string nama[7] = {"Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu", "Minggu"};
    string hasil = "-";
    if (hari >= 1 && hari <= 7) {
        hasil = nama[hari - 1];
    }
    return hasil;
}

string formatTanggal(int tanggal) {
    string s = to_string(tanggal);
    string hasil = s;
    if (s.length() == 8) {
        hasil = s.substr(6, 2) + "-" + s.substr(4, 2) + "-" + s.substr(0, 4);
    }
    return hasil;
}

int bacaInt(string pesan, int minimum, int maksimum) {
    string baris;
    int nilai;
    int hasil = minimum;
    bool valid = false;

    while (!valid && cin) {
        cout << pesan;
        if (getline(cin, baris)) {
            valid = baris.length() > 0 && baris.length() <= 9;
            nilai = 0;
            for (int i = 0; i < (int)baris.length() && valid; i++) {
                valid = baris[i] >= '0' && baris[i] <= '9';
                nilai = nilai * 10 + (baris[i] - '0');
            }
            valid = valid && nilai >= minimum && nilai <= maksimum;
            if (valid) {
                hasil = nilai;
            } else {
                cout << "  Masukkan angka " << minimum << " s.d. " << maksimum << "." << endl;
            }
        }
    }
    return hasil;
}

string bacaTeks(string pesan) {
    string baris = "";
    bool valid = false;

    while (!valid && cin) {
        cout << pesan;
        if (getline(cin, baris)) {
            valid = baris.length() > 0 && baris[0] != ' ';
            if (!valid) {
                cout << "  Input tidak boleh kosong atau diawali spasi." << endl;
            }
        }
    }
    return baris;
}

int bacaTanggal(string pesan) {
    int tanggal = bacaInt(pesan + " (YYYYMMDD): ", 19000101, 21001231);
    while (!tanggalValid(tanggal) && cin) {
        cout << "  Tanggal tidak ada di kalender." << endl;
        tanggal = bacaInt(pesan + " (YYYYMMDD): ", 19000101, 21001231);
    }
    return tanggal;
}

bool konfirmasi(string pesan) {
    return samaTeks(bacaTeks(pesan + " (y/t): "), "y");
}
