// ==================================================
// NAMA FILE : main.cpp
// JENIS     : Program Utama (Main / .cpp)
// ==================================================
#include <iostream>

#include "Util.h"
#include "Menu.h"
#include "Pelanggan.h"
#include "Meja.h"
#include "Member.h"
#include "Pesanan.h"
#include "Transaksi.h"
#include "Struk.h"

using namespace std;

int main() {
    int pilihan;

    do {
        cout << "\n=====================================\n";
        cout << "     APLIKASI PEMESANAN MAKANAN\n";
        cout << "=====================================\n";
        cout << "1. Buat Pesanan (Makan di Sini / Bawa Pulang)\n";
        cout << "2. Lihat Menu\n";
        cout << "3. Tambah Menu\n";
        cout << "4. Daftar Pelanggan Baru\n";
        cout << "5. Lihat Pelanggan\n";
        cout << "6. Daftar Member Baru\n";
        cout << "7. Lihat Member & Poin\n";
        cout << "8. Info Program Poin & Menu Gratis\n";
        cout << "9. Riwayat Transaksi\n";
        cout << "10. Cetak Struk Belanjaan (Web Browser)\n";
        cout << "0. Keluar\n";
        pilihan = bacaInt("Pilih menu: ", 0, 10);

        switch (pilihan) {
            case 1: {
                Pesanan p = buatPesanan();
                if (p.id_pesanan != 0) prosesPembayaran(p);
                break;
            }
            case 2: tampilMenu(); break;
            case 3: tambahMenu(); break;
            case 4: daftarPelangganBaru(); break;
            case 5: tampilPelanggan(); break;
            case 6: daftarMemberBaru(); break;
            case 7: tampilDaftarMember(); break;
            case 8: tampilInfoMember(); break;
            case 9: tampilRiwayat(); break;
            case 10: cetakUlangStrukWeb(); break;
            case 0: cout << "Terima kasih!\n"; break;
        }
    } while (pilihan != 0);

    return 0;
}
