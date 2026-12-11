// ==================================================
// NAMA FILE : Member.h
// JENIS     : Header (.h) - Modul BARU (Member & Sistem Poin)
// ==================================================
#ifndef MEMBER_H
#define MEMBER_H

#include <string>
#include <vector>

using namespace std;

// Format member.txt: id_pelanggan|poin
// Aturan: setiap pembelian Rp 1.000 = 1 poin
// Nilai tukar: 1 poin = diskon Rp 100 atau tukar menu gratis (harga / 100 poin)
struct DataMember {
    int id_pelanggan;
    int poin;
};

struct HasilTukarPoin {
    int poin_dipakai;
    int diskon_poin;
    string item_gratis;
};

vector<DataMember> muatMember();
void simpanMember(const vector<DataMember>& daftar);
int cariMember(const vector<DataMember>& daftar, int id_pelanggan);
bool cekApakahMember(int id_pelanggan);
int ambilPoinMember(int id_pelanggan);
void daftarMemberBaru();
void tampilDaftarMember();
void tampilInfoMember();
int hitungPoinBelanja(int total_bayar);
void tambahPoinMember(int id_pelanggan, int tambahan_poin);
bool kurangiPoinMember(int id_pelanggan, int jumlah_poin);
HasilTukarPoin prosesTukarPoin(int id_pelanggan, int subtotal);

#endif
