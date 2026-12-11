// ==================================================
// NAMA FILE : Menu.cpp
// JENIS     : Implementasi (.cpp) - Modul Menu Makanan
// ==================================================
#include "Menu.h"
#include "Util.h"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>

using namespace std;

vector<DataMenu> muatMenu() {
    vector<DataMenu> daftar;
    ifstream file("menu.txt");
    string baris;

    while (getline(file, baris)) {
        baris = hapusCR(baris);
        if (baris.empty()) continue;
        vector<string> p = pisah(baris);
        if (p.size() < 4) continue;

        DataMenu m;
        m.id_menu   = atoi(p[0].c_str());
        m.nama_menu = p[1];
        m.harga     = atoi(p[2].c_str());
        m.stok      = atoi(p[3].c_str());
        daftar.push_back(m);
    }
    file.close();

    // Kalau file belum ada, isi menu awal
    if (daftar.empty()) {
        const char* nama[] = {"Nasi Goreng", "Mie Ayam", "Ayam Geprek", "Es Teh Manis", "Jus Jeruk"};
        int harga[] = {18000, 15000, 20000, 5000, 10000};
        for (int i = 0; i < 5; i++) {
            DataMenu m;
            m.id_menu   = i + 1;
            m.nama_menu = nama[i];
            m.harga     = harga[i];
            m.stok      = 20;
            daftar.push_back(m);
        }
        simpanMenu(daftar);
    }
    return daftar;
}

void simpanMenu(const vector<DataMenu>& daftar) {
    ofstream file("menu.txt");
    for (size_t i = 0; i < daftar.size(); i++) {
        file << daftar[i].id_menu << "|" << daftar[i].nama_menu << "|"
             << daftar[i].harga << "|" << daftar[i].stok << "\n";
    }
    file.close();
}

int cariMenu(const vector<DataMenu>& daftar, int id) {
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].id_menu == id) return (int)i;
    }
    return -1;
}

void tampilMenu() {
    vector<DataMenu> daftar = muatMenu();
    cout << "\n=========== DAFTAR MENU ===========\n";
    cout << left << setw(5) << "ID" << setw(20) << "Nama"
         << setw(14) << "Harga" << "Stok\n";
    cout << "-----------------------------------------\n";
    for (size_t i = 0; i < daftar.size(); i++) {
        cout << left << setw(5) << daftar[i].id_menu
             << setw(20) << daftar[i].nama_menu
             << setw(14) << rupiah(daftar[i].harga)
             << daftar[i].stok << "\n";
    }
    cout << "-----------------------------------------\n";
}

void tambahMenu() {
    vector<DataMenu> daftar = muatMenu();

    DataMenu m;
    m.id_menu = 1;
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].id_menu >= m.id_menu) m.id_menu = daftar[i].id_menu + 1;
    }

    m.nama_menu = bacaString("Nama menu : ");
    m.harga     = bacaInt("Harga     : ", 1000, 10000000);
    m.stok      = bacaInt("Stok      : ", 0, 100000);

    daftar.push_back(m);
    simpanMenu(daftar);
    cout << "Menu berhasil ditambahkan (ID " << m.id_menu << ").\n";
}
