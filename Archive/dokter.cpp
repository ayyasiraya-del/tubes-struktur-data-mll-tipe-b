#include "dokter.h"

void createListDokter(ListDokter &L) { L.first = NULL; }

Dokter buatDokter(string id, string nama, string spesialis, int tarif, int kuota) {
    Dokter x;
    x.id = id; x.nama = nama; x.spesialis = spesialis;
    x.tarif = tarif; x.kuota = kuota;
    return x;
}

adrDokter createElmDokter(Dokter x) {
    adrDokter P = new ElmDokter;
    P->info = x;
    P->next = NULL;
    P->prev = NULL;
    return P;
}

void tampilDokter(adrDokter P) {
    cout << P->info.id << " | " << P->info.nama << " | " << P->info.spesialis
         << " | Tarif Rp" << P->info.tarif << " | Kuota " << P->info.kuota << endl;
}

// a. Insert dokter (elemen terakhir, ID harus unik)
bool insertDokter(ListDokter &L, Dokter x) {
    if (findDokter(L, x.id) != NULL) return false;
    adrDokter P = createElmDokter(x);
    if (L.first == NULL) L.first = P;
    else {
        adrDokter Q = L.first;
        while (Q->next != NULL) Q = Q->next;
        Q->next = P;
        P->prev = Q;
    }
    return true;
}

// d. Delete dokter (relasi dibereskan oleh modul relasi lewat hapusDokter)
bool deleteDokter(ListDokter &LD, string id) {
    adrDokter P = findDokter(LD, id);
    if (P == NULL) return false;
    if (P->prev == NULL) LD.first = P->next;      // P elemen pertama
    else P->prev->next = P->next;
    if (P->next != NULL) P->next->prev = P->prev;
    delete P;
    return true;
}

// g. Find dokter
adrDokter findDokter(ListDokter L, string id) {
    adrDokter P = L.first;
    while (P != NULL && P->info.id != id) P = P->next;
    return P;
}

// j. Show all dokter
void showAllDokter(ListDokter L) {
    if (L.first == NULL) { cout << "List dokter kosong." << endl; return; }
    for (adrDokter P = L.first; P != NULL; P = P->next) tampilDokter(P);
}
