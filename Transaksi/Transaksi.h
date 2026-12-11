// ==================================================
// NAMA FILE : Transaksi.h
// JENIS     : Header (.h) - Modul Transaksi & Pembayaran
// ==================================================
#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include <string>
#include <vector>
#include "Pesanan.h"

using namespace std;

// Format transaksi.txt:
// id_transaksi|id_pesanan|subtotal|diskon_poin|total|bayar|kembali|metode|tanggal|poin_dipakai|poin_didapat|item_gratis
struct DataTransaksi {
    int id_transaksi;
    int id_pesanan;
    int subtotal;
    int diskon_poin;
    int total;
    int bayar;
    int kembali;
    string metode;
    string tanggal;
    int poin_dipakai;
    int poin_didapat;
    string item_gratis;
};

vector<DataTransaksi> muatTransaksi();
void prosesPembayaran(const Pesanan& p);
void tampilRiwayat();

#endif
