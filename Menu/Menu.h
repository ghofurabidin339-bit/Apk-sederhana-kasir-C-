// ==================================================
// NAMA FILE : Menu.h
// JENIS     : Header (.h) - Modul Menu Makanan
// ==================================================
#ifndef MENU_H
#define MENU_H

#include <string>
#include <vector>

using namespace std;

// Format menu.txt: id|nama|harga|stok
struct DataMenu {
    int id_menu;
    string nama_menu;
    int harga;
    int stok;
};

vector<DataMenu> muatMenu();
void simpanMenu(const vector<DataMenu>& daftar);
int cariMenu(const vector<DataMenu>& daftar, int id);
void tampilMenu();
void tambahMenu();

#endif
