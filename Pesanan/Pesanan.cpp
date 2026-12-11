// ==================================================
// NAMA FILE : Pesanan.cpp
// JENIS     : Implementasi (.cpp) - Modul Pesanan Makanan
// ==================================================
#include "Pesanan.h"
#include "Meja.h"
#include "Menu.h"
#include "Pelanggan.h"
#include "Member.h"
#include "Util.h"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>

using namespace std;

static int idPesananBaru() {
    ifstream file("pesanan.txt");
    string baris;
    int terbesar = 0;
    while (getline(file, baris)) {
        baris = hapusCR(baris);
        if (baris.empty()) continue;
        vector<string> p = pisah(baris);
        if (p.empty()) continue;
        int id = atoi(p[0].c_str());
        if (id > terbesar) terbesar = id;
    }
    return terbesar + 1;
}

int hitungTotal(const Pesanan& p) {
    int total = 0;
    for (size_t i = 0; i < p.item.size(); i++) {
        total += p.item[i].harga * p.item[i].jumlah;
    }
    return total;
}

void tampilRingkasan(const Pesanan& p) {
    cout << "\n========== RINGKASAN PESANAN ==========\n";
    cout << "Layanan : " << formatLayananMeja(p.layanan) << "\n";
    cout << "-----------------------------------------------------\n";
    cout << left << setw(20) << "Menu" << setw(6) << "Qty"
         << setw(14) << "Harga" << "Subtotal\n";
    cout << "-----------------------------------------------------\n";
    for (size_t i = 0; i < p.item.size(); i++) {
        cout << left << setw(20) << p.item[i].nama_menu
             << setw(6) << p.item[i].jumlah
             << setw(14) << rupiah(p.item[i].harga)
             << rupiah(p.item[i].harga * p.item[i].jumlah) << "\n";
    }
    cout << "-----------------------------------------------------\n";
    cout << "TOTAL : " << rupiah(hitungTotal(p)) << "\n";
}

Pesanan buatPesanan() {
    Pesanan p;
    p.id_pesanan           = 0;
    p.id_pelanggan         = 0;
    p.layanan.tipe_pesanan = "Bawa Pulang";
    p.layanan.nomor_meja   = 0;

    // 1. Pilih pelanggan
    vector<DataPelanggan> pel = muatPelanggan();
    if (pel.empty()) {
        cout << "Belum ada pelanggan. Daftarkan dulu lewat menu Pelanggan.\n";
        return p;
    }
    tampilPelanggan();
    int idp = bacaInt("Masukkan ID pelanggan (0 = batal): ", 0, 1000000);
    if (idp == 0) return p;

    int idxPel = cariPelanggan(pel, idp);
    if (idxPel == -1) {
        cout << "ID pelanggan tidak ditemukan.\n";
        return p;
    }
    p.id_pelanggan = idp;

    if (cekApakahMember(idp)) {
        cout << "Pelanggan: " << pel[idxPel].nama_pelanggan
             << " [MEMBER - " << ambilPoinMember(idp) << " poin]\n";
    } else {
        cout << "Pelanggan: " << pel[idxPel].nama_pelanggan << " [Reguler]\n";
    }

    // 2. Pilih Makan di Sini (Meja) atau Bawa Pulang lewat modul meja.h
    p.layanan = pilihLayananMeja();

    // 3. Pilih menu (bisa berkali-kali)
    vector<DataMenu> daftar = muatMenu();
    while (true) {
        tampilMenu();
        int idm = bacaInt("Pilih ID menu (0 = selesai): ", 0, 1000000);
        if (idm == 0) break;

        int idx = cariMenu(daftar, idm);
        if (idx == -1) {
            cout << "ID menu tidak ditemukan.\n";
            continue;
        }

        int sudah = 0, posisi = -1;
        for (size_t i = 0; i < p.item.size(); i++) {
            if (p.item[i].id_menu == idm) {
                sudah = p.item[i].jumlah;
                posisi = (int)i;
            }
        }

        int sisa = daftar[idx].stok - sudah;
        if (sisa <= 0) {
            cout << "Maaf, stok menu ini habis.\n";
            continue;
        }

        int jml = bacaInt("Jumlah (maks " + intKeStr(sisa) + ", 0 = batal): ", 0, sisa);
        if (jml == 0) continue;

        if (posisi >= 0) {
            p.item[posisi].jumlah += jml;
        } else {
            ItemPesanan it;
            it.id_menu   = idm;
            it.nama_menu = daftar[idx].nama_menu;
            it.harga     = daftar[idx].harga;
            it.jumlah    = jml;
            p.item.push_back(it);
        }
        cout << "Ditambahkan ke keranjang.\n";
    }

    if (p.item.empty()) {
        cout << "Keranjang kosong, pesanan dibatalkan.\n";
        return p;
    }

    // 4. Konfirmasi
    tampilRingkasan(p);
    int ok = bacaInt("Konfirmasi pesanan? (1 = Ya, 2 = Batal): ", 1, 2);
    if (ok == 2) {
        p.item.clear();
        cout << "Pesanan dibatalkan.\n";
        return p;
    }

    // 5. Kurangi stok lalu simpan pesanan
    for (size_t i = 0; i < p.item.size(); i++) {
        int idx = cariMenu(daftar, p.item[i].id_menu);
        if (idx >= 0) daftar[idx].stok -= p.item[i].jumlah;
    }
    simpanMenu(daftar);

    p.id_pesanan = idPesananBaru();
    ofstream file("pesanan.txt", ios::app);
    for (size_t i = 0; i < p.item.size(); i++) {
        file << p.id_pesanan << "|"
             << p.id_pelanggan << "|"
             << p.layanan.tipe_pesanan << "|"
             << p.layanan.nomor_meja << "|"
             << p.item[i].id_menu << "|"
             << p.item[i].jumlah << "\n";
    }
    file.close();

    cout << "Pesanan tersimpan dengan ID " << p.id_pesanan << ".\n";
    return p;
}

bool muatPesanan(int id_pesanan, Pesanan& hasil) {
    ifstream file("pesanan.txt");
    vector<DataMenu> daftar = muatMenu();
    string baris;
    bool ketemu = false;

    hasil.id_pesanan           = id_pesanan;
    hasil.id_pelanggan         = 0;
    hasil.layanan.tipe_pesanan = "Bawa Pulang";
    hasil.layanan.nomor_meja   = 0;
    hasil.item.clear();

    while (getline(file, baris)) {
        baris = hapusCR(baris);
        if (baris.empty()) continue;
        vector<string> p = pisah(baris);
        if (p.size() < 4) continue;
        if (atoi(p[0].c_str()) != id_pesanan) continue;

        ketemu = true;
        hasil.id_pelanggan = atoi(p[1].c_str());

        ItemPesanan it;
        if (p.size() >= 6) {
            hasil.layanan.tipe_pesanan = p[2];
            hasil.layanan.nomor_meja   = atoi(p[3].c_str());
            it.id_menu                 = atoi(p[4].c_str());
            it.jumlah                  = atoi(p[5].c_str());
        } else {
            it.id_menu                 = atoi(p[2].c_str());
            it.jumlah                  = atoi(p[3].c_str());
        }

        int idx = cariMenu(daftar, it.id_menu);
        it.nama_menu = (idx >= 0) ? daftar[idx].nama_menu : "(menu dihapus)";
        it.harga     = (idx >= 0) ? daftar[idx].harga : 0;
        hasil.item.push_back(it);
    }
    return ketemu;
}
