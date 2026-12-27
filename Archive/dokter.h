#ifndef DOKTER_H
#define DOKTER_H
#include <iostream>
#include <string>
using namespace std;

// ===== LIST PARENT : DOKTER (Double Linked List) =====
struct Dokter {
    string id, nama, spesialis;
    int tarif, kuota;            // tarif konsultasi (Rp), kuota konsultasi tersedia
};

typedef struct ElmDokter *adrDokter;
struct ElmDokter { Dokter info; adrDokter next; adrDokter prev; };
struct ListDokter { adrDokter first; };

void createListDokter(ListDokter &L);
Dokter buatDokter(string id, string nama, string spesialis, int tarif, int kuota);
adrDokter createElmDokter(Dokter x);
void tampilDokter(adrDokter P);
bool insertDokter(ListDokter &L, Dokter x);                    // a
bool deleteDokter(ListDokter &LD, string id);                  // d (hapus elemen dokter dari list)
adrDokter findDokter(ListDokter L, string id);                 // g
void showAllDokter(ListDokter L);                              // j

#endif
