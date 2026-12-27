#include <cstdlib>
#include "menu.h"
#include "dokter.h"
#include "pasien.h"
#include "relasi.h"

string baca(string label) {
    string s;
    cout << label;
    getline(cin, s);
    return s;
}
int bacaInt(string label) { return atoi(baca(label).c_str()); }

void isiDataAwal(ListDokter &LD, ListPasien &LP, ListRelasi &LR) {
    insertDokter(LD, buatDokter("D01", "dr. Andi", "Umum", 100000, 5));
    insertDokter(LD, buatDokter("D02", "dr. Sinta", "Anak", 150000, 3));
    insertDokter(LD, buatDokter("D03", "drg. Budi", "Gigi", 120000, 2));
    insertPasien(LP, buatPasien("P01", "Rina", 25, "Demam"));
    insertPasien(LP, buatPasien("P02", "Joko", 40, "Sakit gigi"));
    insertPasien(LP, buatPasien("P03", "Dewi", 8, "Batuk"));
    insertPasien(LP, buatPasien("P04", "Eko", 33, "Pusing"));
    insertRelasi(LD, LP, LR, "D01", "P01", "01-12-2025");
    insertRelasi(LD, LP, LR, "D01", "P04", "02-12-2025");
    insertRelasi(LD, LP, LR, "D02", "P03", "03-12-2025");
    insertRelasi(LD, LP, LR, "D03", "P02", "04-12-2025");
}

void menu() {
    cout << "\n===== KONSULTASI DOKTER DAN PASIEN KLINIK (MLL TIPE B) =====" << endl;
    cout << " 1. Insert dokter           12. Show pasien dari dokter + total" << endl;
    cout << " 2. Insert pasien           13. Show dokter dari pasien + total" << endl;
    cout << " 3. Insert relasi (daftar)  14. Show tiap dokter + pasien + info" << endl;
    cout << " 4. Delete dokter           15. Show tiap pasien + dokter + info" << endl;
    cout << " 5. Delete pasien           16. Count pasien milik dokter" << endl;
    cout << " 6. Delete relasi (batal)   17. Count dokter milik pasien" << endl;
    cout << " 7. Find dokter             18. Count pasien tanpa dokter" << endl;
    cout << " 8. Find pasien             19. Count dokter tanpa pasien" << endl;
    cout << " 9. Find relasi             20. Edit pasien dari dokter" << endl;
    cout << "10. Show all dokter         21. Edit dokter dari pasien" << endl;
    cout << "11. Show all pasien          0. Keluar" << endl;
}

void jalankanMenu() {
    ListDokter LD;
    ListPasien LP;
    ListRelasi LR;
    createListDokter(LD);
    createListPasien(LP);
    createListRelasi(LR);
    isiDataAwal(LD, LP, LR);   // data contoh, hapus baris ini jika tidak diperlukan

    int pilih = -1;
    while (pilih != 0) {
        menu();
        pilih = bacaInt("Pilih: ");
        string id, id2, id3, tgl;
        adrDokter P;
        adrPasien C;
        switch (pilih) {
        case 1: {  // a
            Dokter x;
            x.id = baca("ID dokter: ");
            x.nama = baca("Nama: ");
            x.spesialis = baca("Spesialis: ");
            x.tarif = bacaInt("Tarif (Rp): ");
            x.kuota = bacaInt("Kuota konsultasi: ");
            cout << (insertDokter(LD, x) ? "Dokter ditambahkan." : "ID dokter sudah dipakai.") << endl;
            break;
        }
        case 2: {  // b
            Pasien x;
            x.id = baca("ID pasien: ");
            x.nama = baca("Nama: ");
            x.umur = bacaInt("Umur: ");
            x.keluhan = baca("Keluhan: ");
            cout << (insertPasien(LP, x) ? "Pasien ditambahkan." : "ID pasien sudah dipakai.") << endl;
            break;
        }
        case 3:    // c
            id = baca("ID dokter: "); id2 = baca("ID pasien: "); tgl = baca("Tanggal (dd-mm-yyyy): ");
            if (insertRelasi(LD, LP, LR, id, id2, tgl)) cout << "Konsultasi dijadwalkan." << endl;
            break;
        case 4:    // d
            id = baca("ID dokter: ");
            cout << (hapusDokter(LD, LR, id) ? "Dokter dan relasinya dihapus." : "Dokter tidak ditemukan.") << endl;
            break;
        case 5:    // e
            id = baca("ID pasien: ");
            cout << (hapusPasien(LP, LR, id) ? "Pasien dan relasinya dihapus." : "Pasien tidak ditemukan.") << endl;
            break;
        case 6:    // f
            id = baca("ID dokter: "); id2 = baca("ID pasien: ");
            if (deleteRelasi(LD, LP, LR, id, id2)) cout << "Konsultasi dibatalkan." << endl;
            break;
        case 7:    // g
            P = findDokter(LD, baca("ID dokter: "));
            if (P != NULL) tampilDokter(P); else cout << "Dokter tidak ditemukan." << endl;
            break;
        case 8:    // h
            C = findPasien(LP, baca("ID pasien: "));
            if (C != NULL) tampilPasien(C); else cout << "Pasien tidak ditemukan." << endl;
            break;
        case 9:    // i
            id = baca("ID dokter: "); id2 = baca("ID pasien: ");
            cekRelasi(LD, LP, LR, id, id2);
            break;
        case 10: showAllDokter(LD); break;                                    // j
        case 11: showAllPasien(LP); break;                                    // k
        case 12: showPasienDariDokter(LD, LR, baca("ID dokter: ")); break;    // l
        case 13: showDokterDariPasien(LD, LP, LR, baca("ID pasien: ")); break;// m
        case 14: showDokterBesertaPasien(LD, LR); break;                      // n
        case 15: showPasienBesertaDokter(LP, LR); break;                      // o
        case 16:   // p
            P = findDokter(LD, baca("ID dokter: "));
            if (P != NULL) cout << P->info.nama << " memiliki " << countPasienDokter(LR, P) << " pasien." << endl;
            else cout << "Dokter tidak ditemukan." << endl;
            break;
        case 17:   // q
            C = findPasien(LP, baca("ID pasien: "));
            if (C != NULL) cout << C->info.nama << " memiliki " << countDokterPasien(LR, C) << " dokter." << endl;
            else cout << "Pasien tidak ditemukan." << endl;
            break;
        case 18:   // r
            cout << countPasienTanpaDokter(LP, LR) << " pasien belum memiliki dokter." << endl;
            break;
        case 19:   // s
            cout << countDokterTanpaPasien(LD, LR) << " dokter belum memiliki pasien." << endl;
            break;
        case 20:   // t (1)
            id = baca("ID dokter: ");
            id2 = baca("ID pasien lama: ");
            id3 = baca("ID pasien baru: ");
            if (editPasienDariDokter(LD, LP, LR, id, id2, id3)) cout << "Relasi diubah." << endl;
            break;
        case 21:   // t (2)
            id = baca("ID pasien: ");
            id2 = baca("ID dokter lama: ");
            id3 = baca("ID dokter baru: ");
            if (editDokterDariPasien(LD, LP, LR, id, id2, id3)) cout << "Relasi diubah." << endl;
            break;
        case 0: cout << "Selesai." << endl; break;
        default: cout << "Pilihan tidak valid." << endl;
        }
    }
}
