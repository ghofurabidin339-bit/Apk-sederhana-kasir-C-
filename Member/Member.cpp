// ==================================================
// NAMA FILE : Member.cpp
// JENIS     : Implementasi (.cpp) - Modul BARU (Member & Sistem Poin)
// ==================================================
#include "Member.h"
#include "Pelanggan.h"
#include "Menu.h"
#include "Util.h"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>

using namespace std;

vector<DataMember> muatMember() {
    vector<DataMember> daftar;
    ifstream file("member.txt");
    string baris;

    while (getline(file, baris)) {
        baris = hapusCR(baris);
        if (baris.empty()) continue;
        vector<string> p = pisah(baris);
        if (p.size() < 2) continue;

        DataMember m;
        m.id_pelanggan = atoi(p[0].c_str());
        m.poin         = atoi(p[1].c_str());
        daftar.push_back(m);
    }
    file.close();
    return daftar;
}

void simpanMember(const vector<DataMember>& daftar) {
    ofstream file("member.txt");
    for (size_t i = 0; i < daftar.size(); i++) {
        file << daftar[i].id_pelanggan << "|" << daftar[i].poin << "\n";
    }
    file.close();
}

int cariMember(const vector<DataMember>& daftar, int id_pelanggan) {
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].id_pelanggan == id_pelanggan) return (int)i;
    }
    return -1;
}

bool cekApakahMember(int id_pelanggan) {
    vector<DataMember> daftar = muatMember();
    return cariMember(daftar, id_pelanggan) != -1;
}

int ambilPoinMember(int id_pelanggan) {
    vector<DataMember> daftar = muatMember();
    int idx = cariMember(daftar, id_pelanggan);
    return (idx >= 0) ? daftar[idx].poin : 0;
}

void daftarMemberBaru() {
    vector<DataPelanggan> pel = muatPelanggan();
    if (pel.empty()) {
        cout << "Belum ada pelanggan. Daftarkan pelanggan dulu lewat menu Pelanggan.\n";
        return;
    }

    tampilPelanggan();
    int id = bacaInt("Masukkan ID pelanggan untuk dijadikan Member (0 = batal): ", 0, 1000000);
    if (id == 0) return;

    int idxPel = cariPelanggan(pel, id);
    if (idxPel == -1) {
        cout << "ID pelanggan tidak ditemukan.\n";
        return;
    }

    vector<DataMember> daftar = muatMember();
    if (cariMember(daftar, id) != -1) {
        cout << pel[idxPel].nama_pelanggan << " sudah terdaftar sebagai Member.\n";
        return;
    }

    DataMember m;
    m.id_pelanggan = id;
    m.poin         = 0;
    daftar.push_back(m);
    simpanMember(daftar);

    cout << "Selamat! " << pel[idxPel].nama_pelanggan << " sekarang resmi menjadi MEMBER.\n";
    cout << "Setiap pembelian Rp 1.000 mendapatkan 1 poin.\n";
}

void tampilDaftarMember() {
    vector<DataMember> daftar = muatMember();
    vector<DataPelanggan> pel = muatPelanggan();

    cout << "\n================ DAFTAR MEMBER & POIN ================\n";
    if (daftar.empty()) {
        cout << "(belum ada member terdaftar)\n";
        return;
    }
    cout << left << setw(6) << "ID" << setw(22) << "Nama"
         << setw(16) << "No. WA" << "Poin\n";
    cout << "------------------------------------------------------\n";
    for (size_t i = 0; i < daftar.size(); i++) {
        int idx = cariPelanggan(pel, daftar[i].id_pelanggan);
        string nama = (idx >= 0) ? pel[idx].nama_pelanggan : "(tidak ditemukan)";
        string wa   = (idx >= 0) ? pel[idx].no_wa : "-";
        cout << left << setw(6) << daftar[i].id_pelanggan
             << setw(22) << nama
             << setw(16) << wa
             << daftar[i].poin << " poin\n";
    }
    cout << "------------------------------------------------------\n";
}

void tampilInfoMember() {
    cout << "\n============== PROGRAM MEMBER & POIN ==============\n";
    cout << "- Setiap transaksi Rp 1.000 mendapatkan 1 poin.\n";
    cout << "- Tukar Diskon : 1 poin = potongan Rp 100.\n";
    cout << "- Tukar Makanan/Minuman Gratis (saat pembayaran):\n";

    vector<DataMenu> daftar = muatMenu();
    for (size_t i = 0; i < daftar.size(); i++) {
        int butuh = daftar[i].harga / 100;
        if (butuh < 1) butuh = 1;
        cout << "    * " << left << setw(20) << daftar[i].nama_menu
             << " : " << butuh << " poin (Stok: " << daftar[i].stok << ")\n";
    }
    cout << "===================================================\n";
}

int hitungPoinBelanja(int total_bayar) {
    if (total_bayar < 1000) return 0;
    return total_bayar / 1000;
}

void tambahPoinMember(int id_pelanggan, int tambahan_poin) {
    if (tambahan_poin <= 0) return;
    vector<DataMember> daftar = muatMember();
    int idx = cariMember(daftar, id_pelanggan);
    if (idx >= 0) {
        daftar[idx].poin += tambahan_poin;
        simpanMember(daftar);
    }
}

bool kurangiPoinMember(int id_pelanggan, int jumlah_poin) {
    if (jumlah_poin <= 0) return false;
    vector<DataMember> daftar = muatMember();
    int idx = cariMember(daftar, id_pelanggan);
    if (idx >= 0 && daftar[idx].poin >= jumlah_poin) {
        daftar[idx].poin -= jumlah_poin;
        simpanMember(daftar);
        return true;
    }
    return false;
}

HasilTukarPoin prosesTukarPoin(int id_pelanggan, int subtotal) {
    HasilTukarPoin hasil;
    hasil.poin_dipakai = 0;
    hasil.diskon_poin  = 0;
    hasil.item_gratis  = "-";

    if (!cekApakahMember(id_pelanggan)) return hasil;

    int poinMember = ambilPoinMember(id_pelanggan);
    cout << "Status       : MEMBER (Saldo Poin: " << poinMember << " poin)\n";
    if (poinMember <= 0) return hasil;

    cout << "\nIngin menukar poin sekarang?\n";
    cout << "1. Tukar Poin dengan Diskon (1 poin = Rp 100)\n";
    cout << "2. Tukar Poin dengan Makanan/Minuman Gratis\n";
    cout << "3. Tidak menukar poin\n";
    int pil = bacaInt("Pilihan (1-3): ", 1, 3);

    if (pil == 1) {
        int maksDariTotal = subtotal / 100;
        int maksPakai = (poinMember < maksDariTotal) ? poinMember : maksDariTotal;
        if (maksPakai <= 0) {
            cout << "Poin atau subtotal belum mencukupi untuk diskon.\n";
            return hasil;
        }
        int pakai = bacaInt("Jumlah poin yang ditukar (0 - " + intKeStr(maksPakai) + "): ", 0, maksPakai);
        if (pakai > 0 && kurangiPoinMember(id_pelanggan, pakai)) {
            hasil.poin_dipakai = pakai;
            hasil.diskon_poin  = pakai * 100;
            cout << "Berhasil! Diskon " << rupiah(hasil.diskon_poin)
                 << " (" << pakai << " poin dipakai).\n";
        }
    } else if (pil == 2) {
        vector<DataMenu> menuList = muatMenu();
        cout << "\n--- Katalog Makanan/Minuman Gratis ---\n";
        bool ada = false;
        for (size_t i = 0; i < menuList.size(); i++) {
            int butuh = menuList[i].harga / 100;
            if (butuh < 1) butuh = 1;
            if (menuList[i].stok > 0 && poinMember >= butuh) {
                cout << "ID " << setw(3) << menuList[i].id_menu << " | "
                     << left << setw(20) << menuList[i].nama_menu
                     << " | " << butuh << " poin (Stok: " << menuList[i].stok << ")\n";
                ada = true;
            }
        }
        if (!ada) {
            cout << "Maaf, poin Anda (" << poinMember << " poin) belum cukup untuk menu gratis.\n";
            return hasil;
        }
        int idGratis = bacaInt("Pilih ID menu gratis (0 = batal): ", 0, 1000000);
        if (idGratis == 0) return hasil;

        int idxMenu = cariMenu(menuList, idGratis);
        if (idxMenu >= 0 && menuList[idxMenu].stok > 0) {
            int butuh = menuList[idxMenu].harga / 100;
            if (butuh < 1) butuh = 1;
            if (poinMember >= butuh && kurangiPoinMember(id_pelanggan, butuh)) {
                menuList[idxMenu].stok -= 1;
                simpanMenu(menuList);
                hasil.poin_dipakai = butuh;
                hasil.item_gratis  = menuList[idxMenu].nama_menu;
                cout << "Berhasil! Anda mendapatkan GRATIS: " << hasil.item_gratis
                     << " (" << butuh << " poin dipakai).\n";
            } else {
                cout << "Poin tidak mencukupi untuk menu tersebut.\n";
            }
        } else {
            cout << "ID menu tidak valid atau stok habis.\n";
        }
    }

    return hasil;
}
