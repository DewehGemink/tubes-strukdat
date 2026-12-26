#include "konsultasi.h"

void createListKonsultasi(ListKonsultasi &L) {
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyKonsultasi(ListKonsultasi L) {
    return L.first == nullptr && L.last == nullptr;
}

adrKonsultasi createElmKonsultasi(Konsultasi x, adrDokter d, adrPasien p) {
    adrKonsultasi r = new elmKonsultasi;
    r->info = x;
    r->dokter = d;
    r->pasien = p;
    r->next = nullptr;
    r->prev = nullptr;
    return r;
}

void insertLastKonsultasi(ListKonsultasi &L, adrKonsultasi r) {
    if (isEmptyKonsultasi(L)) {
        L.first = r;
        L.last = r;
    } else {
        r->prev = L.last;
        L.last->next = r;
        L.last = r;
    }
}

adrKonsultasi findRelasi(ListKonsultasi L, adrDokter d, adrPasien p) {
    adrKonsultasi r = L.first;
    while (r != nullptr && !(r->dokter == d && r->pasien == p)) {
        r = r->next;
    }
    return r;
}

adrKonsultasi findKonsultasi(ListKonsultasi L, adrDokter d, adrPasien p, int tanggal) {
    adrKonsultasi r = L.first;
    while (r != nullptr && !(r->dokter == d && r->pasien == p && r->info.tanggal == tanggal)) {
        r = r->next;
    }
    return r;
}

void deleteFirstKonsultasi(ListKonsultasi &L, adrKonsultasi &r) {
    r = L.first;
    if (L.first == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    } else {
        L.first = r->next;
        L.first->prev = nullptr;
        r->next = nullptr;
    }
}

void deleteLastKonsultasi(ListKonsultasi &L, adrKonsultasi &r) {
    r = L.last;
    if (L.first == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    } else {
        L.last = r->prev;
        L.last->next = nullptr;
        r->prev = nullptr;
    }
}

void deleteAfterKonsultasi(ListKonsultasi &L, adrKonsultasi prec, adrKonsultasi &r) {
    r = prec->next;
    prec->next = r->next;
    r->next->prev = prec;
    r->next = nullptr;
    r->prev = nullptr;
}

void removeKonsultasi(ListKonsultasi &L, adrKonsultasi r) {
    if (r == L.first) {
        deleteFirstKonsultasi(L, r);
    } else if (r == L.last) {
        deleteLastKonsultasi(L, r);
    } else {
        deleteAfterKonsultasi(L, r->prev, r);
    }
    delete r;
}

void removeRelasiDokter(ListKonsultasi &L, adrDokter d) {
    adrKonsultasi r = L.first;
    adrKonsultasi berikut;
    while (r != nullptr) {
        berikut = r->next;
        if (r->dokter == d) {
            removeKonsultasi(L, r);
        }
        r = berikut;
    }
}

void removeRelasiPasien(ListKonsultasi &L, adrPasien p) {
    adrKonsultasi r = L.first;
    adrKonsultasi berikut;
    while (r != nullptr) {
        berikut = r->next;
        if (r->pasien == p) {
            removeKonsultasi(L, r);
        }
        r = berikut;
    }
}

int countKonsultasiDokter(ListKonsultasi L, adrDokter d) {
    int jumlah = 0;
    adrKonsultasi r = L.first;
    while (r != nullptr) {
        if (r->dokter == d) {
            jumlah++;
        }
        r = r->next;
    }
    return jumlah;
}

int countPasienDokter(ListKonsultasi L, adrDokter d) {
    int jumlah = 0;
    adrKonsultasi r = L.first;
    while (r != nullptr) {
        if (r->dokter == d && findRelasi(L, d, r->pasien) == r) {
            jumlah++;
        }
        r = r->next;
    }
    return jumlah;
}

int countDokterPasien(ListKonsultasi L, adrPasien p) {
    int jumlah = 0;
    adrKonsultasi r = L.first;
    while (r != nullptr) {
        if (r->pasien == p && findRelasi(L, r->dokter, p) == r) {
            jumlah++;
        }
        r = r->next;
    }
    return jumlah;
}
