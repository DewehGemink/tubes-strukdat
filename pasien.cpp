#include "pasien.h"

void createListPasien(ListPasien &L) {
    L.first = nullptr;
}

bool isEmptyPasien(ListPasien L) {
    return L.first == nullptr;
}

adrPasien createElmPasien(Pasien x) {
    adrPasien p = new elmPasien;
    p->info = x;
    p->next = nullptr;
    return p;
}

void insertFirstPasien(ListPasien &L, adrPasien p) {
    p->next = L.first;
    L.first = p;
}

adrPasien findPasien(ListPasien L, int noRM) {
    adrPasien p = L.first;
    while (p != nullptr && p->info.noRM != noRM) {
        p = p->next;
    }
    return p;
}

void deleteFirstPasien(ListPasien &L, adrPasien &p) {
    p = L.first;
    L.first = p->next;
    p->next = nullptr;
}

void deleteAfterPasien(ListPasien &L, adrPasien prec, adrPasien &p) {
    p = prec->next;
    prec->next = p->next;
    p->next = nullptr;
}

void removePasien(ListPasien &L, adrPasien p) {
    adrPasien prec;
    if (p == L.first) {
        deleteFirstPasien(L, p);
    } else {
        prec = L.first;
        while (prec->next != p) {
            prec = prec->next;
        }
        deleteAfterPasien(L, prec, p);
    }
    delete p;
}

void printHeaderPasien(int lebar) {
    garis(lebar);
    cout << left << setw(10) << "No. RM" << setw(26) << "Nama" << "Usia" << endl;
    garis(lebar);
}

void printPasien(adrPasien p) {
    cout << left << setw(10) << p->info.noRM << setw(26) << potong(p->info.nama, 26)
         << p->info.usia << endl;
}

void printListPasien(ListPasien L) {
    adrPasien p = L.first;
    if (isEmptyPasien(L)) {
        cout << "Belum ada data pasien." << endl;
    } else {
        printHeaderPasien(44);
        while (p != nullptr) {
            printPasien(p);
            p = p->next;
        }
        garis(44);
    }
}
