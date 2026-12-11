// ==================================================
// NAMA FILE : Pesanan.h
// JENIS     : Header (.h) - Modul Pesanan Makanan
// ==================================================
#ifndef PESANAN_H
#define PESANAN_H

#include <string>
#include <vector>
#include "Meja.h"

using namespace std;

// Format pesanan.txt:
// id_pesanan|id_pelanggan|tipe_pesanan|nomor_meja|id_menu|jumlah
struct ItemPesanan {
    int id_menu;
    string nama_menu;
    int harga;
    int jumlah;
};

struct Pesanan {
    int id_pesanan;          // 0 = pesanan batal / tidak jadi
    int id_pelanggan;
    LayananMeja layanan;     // menggunakan struct baru dari meja.h
    vector<ItemPesanan> item;
};

int hitungTotal(const Pesanan& p);
void tampilRingkasan(const Pesanan& p);
Pesanan buatPesanan();
bool muatPesanan(int id_pesanan, Pesanan& hasil);

#endif
