#include "dokter.h"

void createListDokter(ListDokter &L) {
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyDokter(ListDokter L) {
    return L.first == nullptr && L.last == nullptr;
}

adrDokter createElmDokter(Dokter x) {
    adrDokter p = new elmDokter;
    p->info = x;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

void insertLastDokter(ListDokter &L, adrDokter p) {
    if (isEmptyDokter(L)) {
        L.first = p;
        L.last = p;
    } else {
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
}

adrDokter findDokter(ListDokter L, string id) {
    adrDokter p = L.first;
    while (p != nullptr && !samaTeks(p->info.id, id)) {
        p = p->next;
    }
    return p;
}

void deleteFirstDokter(ListDokter &L, adrDokter &p) {
    p = L.first;
    if (L.first == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    } else {
        L.first = p->next;
        L.first->prev = nullptr;
        p->next = nullptr;
    }
}

void deleteLastDokter(ListDokter &L, adrDokter &p) {
    p = L.last;
    if (L.first == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    } else {
        L.last = p->prev;
        L.last->next = nullptr;
        p->prev = nullptr;
    }
}

void deleteAfterDokter(ListDokter &L, adrDokter prec, adrDokter &p) {
    p = prec->next;
    prec->next = p->next;
    p->next->prev = prec;
    p->next = nullptr;
    p->prev = nullptr;
}

void removeDokter(ListDokter &L, adrDokter p) {
    if (p == L.first) {
        deleteFirstDokter(L, p);
    } else if (p == L.last) {
        deleteLastDokter(L, p);
    } else {
        deleteAfterDokter(L, p->prev, p);
    }
    delete p;
}

string teksHariPraktik(Dokter x) {
    string hasil = "";
    for (int i = 0; i < 7; i++) {
        if (x.praktik[i]) {
            if (hasil != "") {
                hasil = hasil + " ";
            }
            hasil = hasil + namaHari(i + 1).substr(0, 3);
        }
    }
    return hasil;
}

void setHariPraktik(Dokter &x, string kode) {
    for (int i = 0; i < 7; i++) {
        x.praktik[i] = kode.find(to_string(i + 1)) != string::npos;
    }
}

void printHeaderDokter(int lebar) {
    garis(lebar);
    cout << left << setw(8) << "ID" << setw(24) << "Nama" << setw(20) << "Spesialisasi"
         << "Hari Praktik" << endl;
    garis(lebar);
}

void printDokter(adrDokter p) {
    cout << left << setw(8) << potong(p->info.id, 8) << setw(24) << potong(p->info.nama, 24)
         << setw(20) << potong(p->info.spesialisasi, 20) << teksHariPraktik(p->info) << endl;
}

void printListDokter(ListDokter L) {
    adrDokter p = L.first;
    if (isEmptyDokter(L)) {
        cout << "Belum ada data dokter." << endl;
    } else {
        printHeaderDokter(80);
        while (p != nullptr) {
            printDokter(p);
            p = p->next;
        }
        garis(80);
    }
}
