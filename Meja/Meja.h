// ==================================================
// NAMA FILE : Meja.h
// JENIS     : Header (.h) - Modul BARU (Makan di Sini / Bawa Pulang & Pilih Meja)
// ==================================================
#ifndef MEJA_H
#define MEJA_H

#include <string>

using namespace std;

// Struktur baru khusus fitur Makan di Sini / Bawa Pulang
struct LayananMeja {
    string tipe_pesanan;   // "Makan di Sini" atau "Bawa Pulang"
    int nomor_meja;        // 1..20 jika Makan di Sini, 0 jika Bawa Pulang
};

LayananMeja pilihLayananMeja();
string formatLayananMeja(const LayananMeja& l);

#endif
