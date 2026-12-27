#include "pasien.h"

void createListPasien(ListPasien &L) { L.first = NULL; }

Pasien buatPasien(string id, string nama, int umur, string keluhan) {
    Pasien x;
    x.id = id; x.nama = nama; x.umur = umur; x.keluhan = keluhan;
    return x;
}

adrPasien createElmPasien(Pasien x) {
    adrPasien C = new ElmPasien;
    C->info = x;
    C->next = NULL;
    return C;
}

void tampilPasien(adrPasien C) {
    cout << C->info.id << " | " << C->info.nama << " | Umur " << C->info.umur
         << " | Keluhan: " << C->info.keluhan << endl;
}

// b. Insert pasien (elemen terakhir, ID harus unik)
bool insertPasien(ListPasien &L, Pasien x) {
    if (findPasien(L, x.id) != NULL) return false;
    adrPasien C = createElmPasien(x);
    if (L.first == NULL) L.first = C;
    else {
        adrPasien Q = L.first;
        while (Q->next != NULL) Q = Q->next;
        Q->next = C;
    }
    return true;
}

// e. Delete pasien (relasi dibereskan oleh modul relasi lewat hapusPasien)
bool deletePasien(ListPasien &LP, string id) {
    adrPasien C = findPasien(LP, id);
    if (C == NULL) return false;
    if (LP.first == C) LP.first = C->next;
    else {
        adrPasien Q = LP.first;
        while (Q->next != C) Q = Q->next;
        Q->next = C->next;
    }
    delete C;
    return true;
}

// h. Find pasien
adrPasien findPasien(ListPasien L, string id) {
    adrPasien C = L.first;
    while (C != NULL && C->info.id != id) C = C->next;
    return C;
}

// k. Show all pasien
void showAllPasien(ListPasien L) {
    if (L.first == NULL) { cout << "List pasien kosong." << endl; return; }
    for (adrPasien C = L.first; C != NULL; C = C->next) tampilPasien(C);
}
