// ==================================================
// NAMA FILE : Transaksi.cpp
// JENIS     : Implementasi (.cpp) - Modul Transaksi & Pembayaran
// ==================================================
#include "Transaksi.h"
#include "Pelanggan.h"
#include "Member.h"
#include "Struk.h"
#include "Util.h"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>

using namespace std;

vector<DataTransaksi> muatTransaksi() {
    vector<DataTransaksi> daftar;
    ifstream file("transaksi.txt");
    string baris;

    while (getline(file, baris)) {
        baris = hapusCR(baris);
        if (baris.empty()) continue;
        vector<string> p = pisah(baris);
        if (p.size() < 7) continue;

        DataTransaksi t;
        if (p.size() >= 12) {
            t.id_transaksi = atoi(p[0].c_str());
            t.id_pesanan   = atoi(p[1].c_str());
            t.subtotal     = atoi(p[2].c_str());
            t.diskon_poin  = atoi(p[3].c_str());
            t.total        = atoi(p[4].c_str());
            t.bayar        = atoi(p[5].c_str());
            t.kembali      = atoi(p[6].c_str());
            t.metode       = p[7];
            t.tanggal      = p[8];
            t.poin_dipakai = atoi(p[9].c_str());
            t.poin_didapat = atoi(p[10].c_str());
            t.item_gratis  = p[11];
        } else {
            t.id_transaksi = atoi(p[0].c_str());
            t.id_pesanan   = atoi(p[1].c_str());
            t.subtotal     = atoi(p[2].c_str());
            t.diskon_poin  = 0;
            t.total        = atoi(p[2].c_str());
            t.bayar        = atoi(p[3].c_str());
            t.kembali      = atoi(p[4].c_str());
            t.metode       = p[5];
            t.tanggal      = p[6];
            t.poin_dipakai = 0;
            t.poin_didapat = 0;
            t.item_gratis  = "-";
        }
        daftar.push_back(t);
    }
    return daftar;
}

void prosesPembayaran(const Pesanan& p) {
    DataTransaksi t;
    t.id_pesanan   = p.id_pesanan;
    t.subtotal     = hitungTotal(p);
    t.diskon_poin  = 0;
    t.total        = t.subtotal;
    t.poin_dipakai = 0;
    t.poin_didapat = 0;
    t.item_gratis  = "-";

    vector<DataTransaksi> daftar = muatTransaksi();
    t.id_transaksi = 1;
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].id_transaksi >= t.id_transaksi) {
            t.id_transaksi = daftar[i].id_transaksi + 1;
        }
    }

    cout << "\n=========== PEMBAYARAN ===========\n";
    cout << "Layanan  : " << formatLayananMeja(p.layanan) << "\n";
    cout << "Subtotal : " << rupiah(t.subtotal) << "\n";

    // Panggil modul baru member.h untuk penukaran poin
    bool isMember = cekApakahMember(p.id_pelanggan);
    if (isMember) {
        HasilTukarPoin tukar = prosesTukarPoin(p.id_pelanggan, t.subtotal);
        t.poin_dipakai = tukar.poin_dipakai;
        t.diskon_poin  = tukar.diskon_poin;
        t.item_gratis  = tukar.item_gratis;
        t.total        = t.subtotal - t.diskon_poin;
    } else {
        cout << "Status   : Reguler (Daftar Member untuk dapat poin setiap belanja Rp 1.000)\n";
    }

    cout << "\nTotal yang harus dibayar: " << rupiah(t.total) << "\n";
    cout << "Metode: 1. Tunai  2. Transfer  3. QRIS\n";
    int m = bacaInt("Pilih metode: ", 1, 3);
    t.metode = (m == 1) ? "Tunai" : (m == 2) ? "Transfer" : "QRIS";

    do {
        t.bayar = bacaInt("Jumlah bayar: ", 0, 1000000000);
        if (t.bayar < t.total) {
            cout << "Uang kurang, minimal " << rupiah(t.total) << ".\n";
        }
    } while (t.bayar < t.total);

    t.kembali = t.bayar - t.total;
    t.tanggal = tanggalSekarang();

    // Setiap pembelian Rp 1.000 = 1 poin (modul member.h)
    if (isMember) {
        t.poin_didapat = hitungPoinBelanja(t.total);
        tambahPoinMember(p.id_pelanggan, t.poin_didapat);
    }

    ofstream file("transaksi.txt", ios::app);
    file << t.id_transaksi << "|" << t.id_pesanan << "|" << t.subtotal << "|"
         << t.diskon_poin << "|" << t.total << "|" << t.bayar << "|"
         << t.kembali << "|" << t.metode << "|" << t.tanggal << "|"
         << t.poin_dipakai << "|" << t.poin_didapat << "|" << t.item_gratis << "\n";
    file.close();

    cout << "Pembayaran berhasil. Kembalian: " << rupiah(t.kembali) << "\n";
    if (isMember) {
        cout << "Poin didapat: +" << t.poin_didapat
             << " poin | Saldo poin sekarang: " << ambilPoinMember(p.id_pelanggan) << " poin.\n";
    }

    // Panggil modul baru struk.h untuk cetak struk web
    cetakStrukWeb(t);
}

void tampilRiwayat() {
    vector<DataTransaksi> daftar = muatTransaksi();
    cout << "\n=============== RIWAYAT TRANSAKSI ===============\n";
    if (daftar.empty()) {
        cout << "(belum ada transaksi)\n";
        return;
    }
    cout << left << setw(6) << "ID" << setw(10) << "Pesanan" << setw(14) << "Total"
         << setw(10) << "Metode" << setw(8) << "Poin" << "Tanggal\n";
    cout << "----------------------------------------------------------\n";
    for (size_t i = 0; i < daftar.size(); i++) {
        cout << left << setw(6) << daftar[i].id_transaksi
             << setw(10) << daftar[i].id_pesanan
             << setw(14) << rupiah(daftar[i].total)
             << setw(10) << daftar[i].metode
             << setw(8) << daftar[i].poin_didapat
             << daftar[i].tanggal << "\n";
    }
    cout << "----------------------------------------------------------\n";
}
