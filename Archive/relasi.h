#ifndef RELASI_H
#define RELASI_H
#include "dokter.h"
#include "pasien.h"

// ===== LIST RELASI (Tipe B) : list tersendiri, Single Linked List =====
struct InfoKonsul {
    string tanggal, status;      // status: Terjadwal
    int biaya;                   // tarif dokter saat konsultasi dijadwalkan
};

typedef struct ElmRelasi *adrRelasi;
struct ElmRelasi {
    adrDokter parent;            // pointer ke dokter
    adrPasien child;             // pointer ke pasien
    InfoKonsul info;
    adrRelasi next;
};
struct ListRelasi { adrRelasi first; };

void createListRelasi(ListRelasi &L);

// --- insert / delete / find relasi ---
bool insertRelasi(ListDokter LD, ListPasien LP, ListRelasi &LR,
                  string idDokter, string idPasien, string tanggal);     // c
bool deleteRelasi(ListDokter LD, ListPasien LP, ListRelasi &LR,
                  string idDokter, string idPasien);                     // f
adrRelasi findRelasi(ListRelasi LR, adrDokter P, adrPasien C);           // i (inti)
void cekRelasi(ListDokter LD, ListPasien LP, ListRelasi LR,
               string idDokter, string idPasien);                        // i (tampil)

// --- delete dokter / pasien beserta relasinya (a/d dan b/e dari sisi relasi) ---
bool hapusDokter(ListDokter &LD, ListRelasi &LR, string id);   // d : relasi dokter ikut terhapus
bool hapusPasien(ListPasien &LP, ListRelasi &LR, string id);   // e : relasi ikut terhapus, kuota dokter +1

// --- show ---
void showPasienDariDokter(ListDokter LD, ListRelasi LR, string idDokter);  // l
void showDokterDariPasien(ListDokter LD, ListPasien LP, ListRelasi LR,
                          string idPasien);                                // m
void showDokterBesertaPasien(ListDokter LD, ListRelasi LR);                // n
void showPasienBesertaDokter(ListPasien LP, ListRelasi LR);                // o

// --- count ---
int countPasienDokter(ListRelasi LR, adrDokter P);                         // p
int countDokterPasien(ListRelasi LR, adrPasien C);                         // q
int countPasienTanpaDokter(ListPasien LP, ListRelasi LR);                  // r
int countDokterTanpaPasien(ListDokter LD, ListRelasi LR);                  // s

// --- edit ---
bool editPasienDariDokter(ListDokter LD, ListPasien LP, ListRelasi &LR,
                          string idDokter, string idLama, string idBaru);  // t (1)
bool editDokterDariPasien(ListDokter LD, ListPasien LP, ListRelasi &LR,
                          string idPasien, string idLama, string idBaru);  // t (2)

#endif
