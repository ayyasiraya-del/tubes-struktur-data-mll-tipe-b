# Tubes Struktur Data — Klinik Konsultasi (Multi Linked List Tipe B)

Proyek besar mata kuliah **Struktur Data**: sistem konsultasi klinik dengan struktur data
**Multi Linked List (MLL) Tipe B**, yaitu relasi *many-to-many* antara **Dokter** dan **Pasien**
yang dihubungkan oleh **List Relasi**.

- **List Dokter** → *parent*, double linked list (`prev` & `next`)
- **List Pasien** → *child*, single linked list (`next`)
- **List Relasi** → single linked list, tiap node menyimpan pointer ke satu **dokter** dan satu **pasien**, plus tanggal, biaya, dan status konsultasi

## Tim

- **Rafasha Attala Putra**
- **Raya Nabil Ayyasi**

Progress 2 · 13 Desember 2026

## Fitur Program (CLI)

Program berjalan di terminal dengan 21 menu:

| No | Menu | No | Menu |
| --- | --- | --- | --- |
| 1 | Insert dokter | 12 | Show pasien dari dokter + total |
| 2 | Insert pasien | 13 | Show dokter dari pasien + total |
| 3 | Insert relasi (daftar konsultasi) | 14 | Show tiap dokter + pasien + info |
| 4 | Delete dokter | 15 | Show tiap pasien + dokter + info |
| 5 | Delete pasien | 16 | Count pasien milik dokter |
| 6 | Delete relasi (batal konsultasi) | 17 | Count dokter milik pasien |
| 7 | Find dokter | 18 | Count pasien tanpa dokter |
| 8 | Find pasien | 19 | Count dokter tanpa pasien |
| 9 | Find relasi | 20 | Edit pasien dari dokter |
| 10 | Show all dokter | 21 | Edit dokter dari pasien |
| 11 | Show all pasien | 0 | Keluar |

Aturan utama:

- ID dokter dan ID pasien unik.
- Satu dokter boleh melayani banyak pasien, satu pasien boleh berkonsultasi ke banyak dokter.
- Pasangan dokter–pasien yang sama tidak boleh terdaftar dua kali.
- Menghapus dokter/pasien otomatis menghapus relasi yang terkait.
- Menambah relasi mengurangi sisa kuota dokter; membatalkan relasi mengembalikannya.

### Data contoh (dimuat otomatis saat program mulai)

| Dokter | Spesialis | Biaya | Kuota |
| --- | --- | --- | --- |
| D01 dr. Andi | Umum | Rp100.000 | 5 |
| D02 dr. Sinta | Anak | Rp150.000 | 3 |
| D03 drg. Budi | Gigi | Rp120.000 | 2 |

| Pasien | Umur | Keluhan |
| --- | --- | --- |
| P01 Rina | 25 | Demam |
| P02 Joko | 40 | Sakit gigi |
| P03 Dewi | 8 | Batuk |
| P04 Eko | 33 | Pusing |

Relasi awal: R1 D01–P01 (01-12-2025), R2 D01–P04 (02-12-2025),
R3 D02–P03 (03-12-2025), R4 D03–P02 (04-12-2025) — total biaya **Rp470.000**, semua berstatus *Terjadwal*.

## Struktur Folder

```
Archive/                  kode sumber C++ (versi final)
├── main.cpp              entry point
├── menu.h / menu.cpp     tampilan menu, input, data contoh
├── dokter.h / dokter.cpp List Dokter (double linked list)
├── pasien.h / pasien.cpp List Pasien (single linked list)
└── relasi.h / relasi.cpp List Relasi + operasi MLL Tipe B
```

Repo ini hanya berisi kode sumber. File laporan (`.docx`/`.pdf`), `Archive.zip`, dan binary
hasil compile (`Archive/app`) tidak di-commit — semuanya ada di `.gitignore` dan tetap tersimpan lokal.

## Cara Compile & Menjalankan

Butuh compiler C++17 (g++ / clang++). Jalankan dari folder `Archive/`:

```bash
cd Archive
g++ -std=c++17 main.cpp dokter.cpp menu.cpp pasien.cpp relasi.cpp -o app
./app
```

Di macOS dengan clang:

```bash
clang++ -std=c++17 main.cpp dokter.cpp menu.cpp pasien.cpp relasi.cpp -o app
./app
```

Setelah `./app` berjalan, ketik nomor menu lalu ikuti instruksi (misalnya `10` untuk melihat semua dokter, `0` untuk keluar).
