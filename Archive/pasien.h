#ifndef PASIEN_H
#define PASIEN_H
#include <iostream>
#include <string>
using namespace std;

// ===== LIST CHILD : PASIEN (Single Linked List) =====
struct Pasien {
    string id, nama, keluhan;
    int umur;
};

typedef struct ElmPasien *adrPasien;
struct ElmPasien { Pasien info; adrPasien next; };
struct ListPasien { adrPasien first; };

void createListPasien(ListPasien &L);
Pasien buatPasien(string id, string nama, int umur, string keluhan);
adrPasien createElmPasien(Pasien x);
void tampilPasien(adrPasien C);
bool insertPasien(ListPasien &L, Pasien x);                    // b
bool deletePasien(ListPasien &LP, string id);                  // e (hapus elemen pasien dari list)
adrPasien findPasien(ListPasien L, string id);                 // h
void showAllPasien(ListPasien L);                              // k

#endif
