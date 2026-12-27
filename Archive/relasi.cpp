#include "relasi.h"

// ================= HELPER (internal) =================
static void tampilRelasi(adrRelasi R) {
    cout << "tgl " << R->info.tanggal << " | " << R->info.status
         << " | biaya Rp" << R->info.biaya;
}

static void tambahRelasiAkhir(ListRelasi &LR, adrRelasi R) {
    if (LR.first == NULL) LR.first = R;
    else {
        adrRelasi Q = LR.first;
        while (Q->next != NULL) Q = Q->next;
        Q->next = R;
    }
}

static void lepasRelasi(ListRelasi &LR, adrRelasi R) {
    if (LR.first == R) LR.first = R->next;
    else {
        adrRelasi Q = LR.first;
        while (Q->next != R) Q = Q->next;
        Q->next = R->next;
    }
    delete R;
}

void createListRelasi(ListRelasi &L) { L.first = NULL; }

// ================= INSERT / DELETE / FIND RELASI =================
// c. Insert relasi (pasien berkonsultasi ke dokter)
bool insertRelasi(ListDokter LD, ListPasien LP, ListRelasi &LR,
                  string idDokter, string idPasien, string tanggal) {
    adrDokter P = findDokter(LD, idDokter);
    adrPasien C = findPasien(LP, idPasien);
    if (P == NULL) { cout << "Dokter tidak ditemukan." << endl; return false; }
    if (C == NULL) { cout << "Pasien tidak ditemukan." << endl; return false; }
    if (P->info.kuota <= 0) { cout << "Kuota konsultasi dokter habis." << endl; return false; }
    if (findRelasi(LR, P, C) != NULL) {
        cout << "Pasien sudah terdaftar pada dokter ini." << endl; return false;
    }
    adrRelasi R = new ElmRelasi;
    R->parent = P;
    R->child = C;
    R->info.tanggal = tanggal;
    R->info.status = "Terjadwal";
    R->info.biaya = P->info.tarif;
    R->next = NULL;
    tambahRelasiAkhir(LR, R);
    P->info.kuota--;
    return true;
}

// f. Delete relasi (pembatalan): kuota dokter bertambah 1
bool deleteRelasi(ListDokter LD, ListPasien LP, ListRelasi &LR,
                  string idDokter, string idPasien) {
    adrDokter P = findDokter(LD, idDokter);
    adrPasien C = findPasien(LP, idPasien);
    if (P == NULL) { cout << "Dokter tidak ditemukan." << endl; return false; }
    if (C == NULL) { cout << "Pasien tidak ditemukan." << endl; return false; }
    adrRelasi R = findRelasi(LR, P, C);
    if (R == NULL) { cout << "Relasi tidak ditemukan." << endl; return false; }
    P->info.kuota++;
    lepasRelasi(LR, R);
    return true;
}

// i. Find relasi: apakah dokter P dan pasien C memiliki relasi
adrRelasi findRelasi(ListRelasi LR, adrDokter P, adrPasien C) {
    adrRelasi R = LR.first;
    while (R != NULL && !(R->parent == P && R->child == C)) R = R->next;
    return R;
}

void cekRelasi(ListDokter LD, ListPasien LP, ListRelasi LR,
               string idDokter, string idPasien) {
    adrDokter P = findDokter(LD, idDokter);
    adrPasien C = findPasien(LP, idPasien);
    if (P == NULL) { cout << "Dokter tidak ditemukan." << endl; return; }
    if (C == NULL) { cout << "Pasien tidak ditemukan." << endl; return; }
    adrRelasi R = findRelasi(LR, P, C);
    if (R == NULL) cout << C->info.nama << " tidak terdaftar pada " << P->info.nama << "." << endl;
    else {
        cout << C->info.nama << " terdaftar pada " << P->info.nama << " -> ";
        tampilRelasi(R);
        cout << endl;
    }
}

// ================= DELETE DOKTER / PASIEN BESERTA RELASI =================
static void hapusRelasiDokter(ListRelasi &LR, adrDokter P) {
    adrRelasi R = LR.first;
    while (R != NULL) {
        adrRelasi nxt = R->next;
        if (R->parent == P) lepasRelasi(LR, R);
        R = nxt;
    }
}

static void hapusRelasiPasien(ListRelasi &LR, adrPasien C) {
    adrRelasi R = LR.first;
    while (R != NULL) {
        adrRelasi nxt = R->next;
        if (R->child == C) {
            R->parent->info.kuota++;   // kuota dokter dikembalikan
            lepasRelasi(LR, R);
        }
        R = nxt;
    }
}

bool hapusDokter(ListDokter &LD, ListRelasi &LR, string id) {
    adrDokter P = findDokter(LD, id);
    if (P == NULL) return false;
    hapusRelasiDokter(LR, P);      // relasi dulu, baru dokter
    return deleteDokter(LD, id);
}

bool hapusPasien(ListPasien &LP, ListRelasi &LR, string id) {
    adrPasien C = findPasien(LP, id);
    if (C == NULL) return false;
    hapusRelasiPasien(LR, C);
    return deletePasien(LP, id);
}

// ================= SHOW =================
// l. Show pasien dari dokter tertentu + total biaya
void showPasienDariDokter(ListDokter LD, ListRelasi LR, string idDokter) {
    adrDokter P = findDokter(LD, idDokter);
    if (P == NULL) { cout << "Dokter tidak ditemukan." << endl; return; }
    tampilDokter(P);
    int n = 0, total = 0;
    for (adrRelasi R = LR.first; R != NULL; R = R->next)
        if (R->parent == P) {
            n++;
            cout << "   - " << R->child->info.id << " | " << R->child->info.nama
                 << " | Umur " << R->child->info.umur
                 << " | Keluhan: " << R->child->info.keluhan << endl;
            total += R->info.biaya;
        }
    if (n == 0) cout << "   (belum ada pasien)" << endl;
    else cout << "   Total biaya konsultasi: Rp" << total << endl;
}

// m. Show dokter dari pasien tertentu + total biaya
void showDokterDariPasien(ListDokter LD, ListPasien LP, ListRelasi LR, string idPasien) {
    adrPasien C = findPasien(LP, idPasien);
    if (C == NULL) { cout << "Pasien tidak ditemukan." << endl; return; }
    tampilPasien(C);
    int n = 0, total = 0;
    for (adrRelasi R = LR.first; R != NULL; R = R->next)
        if (R->child == C) {
            n++;
            cout << "   - " << R->parent->info.id << " | " << R->parent->info.nama
                 << " | " << R->parent->info.spesialis << endl;
            total += R->info.biaya;
        }
    if (n == 0) cout << "   (belum memiliki dokter)" << endl;
    else cout << "   Total biaya konsultasi: Rp" << total << endl;
}

// n. Show setiap dokter + pasien + info relasi
void showDokterBesertaPasien(ListDokter LD, ListRelasi LR) {
    if (LD.first == NULL) { cout << "List dokter kosong." << endl; return; }
    for (adrDokter P = LD.first; P != NULL; P = P->next) {
        tampilDokter(P);
        int n = 0;
        for (adrRelasi R = LR.first; R != NULL; R = R->next)
            if (R->parent == P) {
                n++;
                cout << "   - " << R->child->info.id << " | " << R->child->info.nama
                     << " | Relasi: ";
                tampilRelasi(R);
                cout << endl;
            }
        if (n == 0) cout << "   (belum ada pasien)" << endl;
    }
}

// o. Show setiap pasien + dokter + info relasi
void showPasienBesertaDokter(ListPasien LP, ListRelasi LR) {
    if (LP.first == NULL) { cout << "List pasien kosong." << endl; return; }
    for (adrPasien C = LP.first; C != NULL; C = C->next) {
        tampilPasien(C);
        int n = 0;
        for (adrRelasi R = LR.first; R != NULL; R = R->next)
            if (R->child == C) {
                n++;
                cout << "   - " << R->parent->info.id << " | " << R->parent->info.nama
                     << " | Relasi: ";
                tampilRelasi(R);
                cout << endl;
            }
        if (n == 0) cout << "   (belum memiliki dokter)" << endl;
    }
}

// ================= COUNT =================
// p. Count pasien milik dokter tertentu
int countPasienDokter(ListRelasi LR, adrDokter P) {
    int n = 0;
    for (adrRelasi R = LR.first; R != NULL; R = R->next)
        if (R->parent == P) n++;
    return n;
}

// q. Count dokter milik pasien tertentu
int countDokterPasien(ListRelasi LR, adrPasien C) {
    int n = 0;
    for (adrRelasi R = LR.first; R != NULL; R = R->next)
        if (R->child == C) n++;
    return n;
}

// r. Count pasien yang belum memiliki dokter
int countPasienTanpaDokter(ListPasien LP, ListRelasi LR) {
    int n = 0;
    for (adrPasien C = LP.first; C != NULL; C = C->next)
        if (countDokterPasien(LR, C) == 0) n++;
    return n;
}

// s. Count dokter yang belum memiliki pasien
int countDokterTanpaPasien(ListDokter LD, ListRelasi LR) {
    int n = 0;
    for (adrDokter P = LD.first; P != NULL; P = P->next)
        if (countPasienDokter(LR, P) == 0) n++;
    return n;
}

// ================= EDIT =================
// t (1). Ganti pasien dari dokter tertentu
bool editPasienDariDokter(ListDokter LD, ListPasien LP, ListRelasi &LR,
                          string idDokter, string idLama, string idBaru) {
    adrDokter P = findDokter(LD, idDokter);
    adrPasien lama = findPasien(LP, idLama);
    adrPasien baru = findPasien(LP, idBaru);
    if (P == NULL) { cout << "Dokter tidak ditemukan." << endl; return false; }
    if (lama == NULL || baru == NULL) { cout << "Pasien tidak ditemukan." << endl; return false; }
    adrRelasi R = findRelasi(LR, P, lama);
    if (R == NULL) { cout << "Pasien lama tidak terdaftar pada dokter ini." << endl; return false; }
    if (findRelasi(LR, P, baru) != NULL) {
        cout << "Pasien baru sudah terdaftar pada dokter ini." << endl; return false;
    }
    R->child = baru;                 // kuota dokter tidak berubah
    return true;
}

// t (2). Ganti dokter dari pasien tertentu
bool editDokterDariPasien(ListDokter LD, ListPasien LP, ListRelasi &LR,
                          string idPasien, string idLama, string idBaru) {
    adrPasien C = findPasien(LP, idPasien);
    adrDokter lama = findDokter(LD, idLama);
    adrDokter baru = findDokter(LD, idBaru);
    if (C == NULL) { cout << "Pasien tidak ditemukan." << endl; return false; }
    if (lama == NULL || baru == NULL) { cout << "Dokter tidak ditemukan." << endl; return false; }
    adrRelasi R = findRelasi(LR, lama, C);
    if (R == NULL) { cout << "Pasien tidak terdaftar pada dokter lama." << endl; return false; }
    if (findRelasi(LR, baru, C) != NULL) {
        cout << "Pasien sudah terdaftar pada dokter baru." << endl; return false;
    }
    if (baru->info.kuota <= 0) { cout << "Kuota dokter baru habis." << endl; return false; }
    lama->info.kuota++;
    baru->info.kuota--;
    R->parent = baru;
    R->info.biaya = baru->info.tarif;   // biaya mengikuti tarif dokter baru
    return true;
}
