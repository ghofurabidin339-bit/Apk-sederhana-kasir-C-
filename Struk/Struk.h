// ==================================================
// NAMA FILE : Struk.h
// JENIS     : Header (.h) - Modul BARU (Cetak Struk Belanjaan Web / HTML)
// ==================================================
#ifndef STRUK_H
#define STRUK_H

#include <string>
#include "Transaksi.h"

using namespace std;

// Struktur baru khusus data tampilan Struk Web
struct DataStruk {
    DataTransaksi transaksi;
    Pesanan pesanan;
    string nama_pelanggan;
    string no_wa;
    bool is_member;
    int saldo_poin;
};

void bukaBrowser(const string& namaFile);
void cetakStrukWeb(const DataTransaksi& t);
void cetakUlangStrukWeb();

#endif
