// ==================================================
// NAMA FILE : Struk.cpp
// JENIS     : Implementasi (.cpp) - Modul BARU (Cetak Struk Belanjaan Web / HTML)
// ==================================================
#include "Struk.h"
#include "Pelanggan.h"
#include "Member.h"
#include "Meja.h"
#include "Util.h"

#include <iostream>
#include <fstream>
#include <cstdlib>

using namespace std;

void bukaBrowser(const string& namaFile) {
#ifdef _WIN32
    string perintah = "start \"\" \"" + namaFile + "\"";
#elif defined(__APPLE__)
    string perintah = "open \"" + namaFile + "\"";
#else
    string perintah = "xdg-open \"" + namaFile + "\" >/dev/null 2>&1 &";
#endif
    system(perintah.c_str());
}

void cetakStrukWeb(const DataTransaksi& t) {
    DataStruk s;
    s.transaksi = t;

    if (!muatPesanan(t.id_pesanan, s.pesanan)) {
        cout << "Data pesanan untuk struk tidak ditemukan.\n";
        return;
    }

    vector<DataPelanggan> pel = muatPelanggan();
    int idx = cariPelanggan(pel, s.pesanan.id_pelanggan);
    s.nama_pelanggan = (idx >= 0) ? pel[idx].nama_pelanggan : "-";
    s.no_wa          = (idx >= 0) ? pel[idx].no_wa : "-";
    s.is_member      = cekApakahMember(s.pesanan.id_pelanggan);
    s.saldo_poin     = ambilPoinMember(s.pesanan.id_pelanggan);

    string infoLayanan = formatLayananMeja(s.pesanan.layanan);
    string namaFile = "struk_" + intKeStr(t.id_transaksi) + ".html";
    ofstream out(namaFile.c_str());

    out << "<!DOCTYPE html>\n<html lang=\"id\">\n<head>\n<meta charset=\"UTF-8\">\n";
    out << "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n";
    out << "<title>Struk Belanjaan #STRUK-" << t.id_transaksi << " - THE BONE</title>\n";
    out << "<style>\n";
    out << "*{box-sizing:border-box;}\n";
    out << "body{font-family:'Segoe UI',Arial,sans-serif;background:#eef1f5;margin:0;padding:24px;color:#222;}\n";
    out << ".struk{max-width:480px;margin:0 auto;background:#fff;padding:28px 30px;border-radius:12px;"
        << "box-shadow:0 6px 20px rgba(0,0,0,.1);border-top:6px solid #d35400;}\n";
    out << ".header{text-align:center;border-bottom:2px dashed #ccc;padding-bottom:14px;margin-bottom:16px;}\n";
    out << ".header h1{margin:0;font-size:26px;letter-spacing:2px;color:#d35400;}\n";
    out << ".header p{margin:4px 0 0;color:#666;font-size:13px;}\n";
    out << ".badge{display:inline-block;padding:3px 10px;border-radius:12px;font-size:11px;font-weight:bold;margin-top:6px;}\n";
    out << ".badge-dinein{background:#fdebd0;color:#b94a00;}\n";
    out << ".badge-takeaway{background:#d6eaf8;color:#1b4f72;}\n";
    out << ".badge-member{background:#d4efdf;color:#1e8449;margin-left:6px;}\n";
    out << ".meta{width:100%;font-size:13px;margin-bottom:14px;}\n";
    out << ".meta td{padding:3px 0;vertical-align:top;}\n";
    out << ".meta td:first-child{color:#666;width:38%;}\n";
    out << ".meta td:last-child{font-weight:600;text-align:right;}\n";
    out << "table.item{width:100%;border-collapse:collapse;font-size:13px;margin-top:8px;}\n";
    out << "table.item th{border-top:2px solid #333;border-bottom:1px solid #333;padding:8px 4px;text-align:left;}\n";
    out << "table.item td{padding:7px 4px;border-bottom:1px dashed #e0e0e0;}\n";
    out << ".kanan{text-align:right;}\n";
    out << ".gratis-row{background:#f0fbf4;color:#1e8449;font-weight:600;}\n";
    out << ".ringkasan{width:100%;font-size:14px;margin-top:12px;border-top:2px solid #333;padding-top:8px;}\n";
    out << ".ringkasan td{padding:4px 2px;}\n";
    out << ".ringkasan .grand td{font-size:17px;font-weight:bold;color:#d35400;padding-top:8px;}\n";
    out << ".poin-box{margin-top:16px;padding:12px 14px;background:#fef9e7;border:1px solid #f7dc6f;border-radius:8px;font-size:13px;}\n";
    out << ".poin-box b{color:#b7950b;}\n";
    out << ".footer{text-align:center;margin-top:20px;border-top:2px dashed #ccc;padding-top:14px;}\n";
    out << ".lunas{display:inline-block;padding:5px 18px;border:2px solid #27ae60;color:#27ae60;"
        << "font-weight:bold;border-radius:6px;letter-spacing:2px;font-size:14px;}\n";
    out << ".terima-kasih{color:#666;font-size:12px;margin-top:10px;}\n";
    out << ".aksi{text-align:center;margin-top:18px;}\n";
    out << ".btn-print{background:#d35400;color:#fff;border:none;padding:10px 22px;border-radius:6px;"
        << "font-size:14px;font-weight:bold;cursor:pointer;}\n";
    out << ".btn-print:hover{background:#ba4a00;}\n";
    out << "@media print{body{background:#fff;padding:0;}.struk{box-shadow:none;border-top:none;max-width:100%;}.aksi{display:none;}}\n";
    out << "</style>\n</head>\n<body>\n";

    out << "<div class=\"struk\">\n";
    out << "  <div class=\"header\">\n";
    out << "    <h1>THE BONE</h1>\n";
    out << "    <p>Struk Belanjaan &amp; Bukti Pembayaran</p>\n";
    if (s.pesanan.layanan.tipe_pesanan == "Makan di Sini") {
        out << "    <span class=\"badge badge-dinein\">" << escapeHtml(infoLayanan) << "</span>\n";
    } else {
        out << "    <span class=\"badge badge-takeaway\">" << escapeHtml(infoLayanan) << "</span>\n";
    }
    if (s.is_member) {
        out << "    <span class=\"badge badge-member\">MEMBER</span>\n";
    }
    out << "  </div>\n";

    out << "  <table class=\"meta\">\n";
    out << "    <tr><td>No. Struk</td><td>#STRUK-" << t.id_transaksi << "</td></tr>\n";
    out << "    <tr><td>Tanggal</td><td>" << escapeHtml(t.tanggal) << "</td></tr>\n";
    out << "    <tr><td>ID Pesanan</td><td>#" << t.id_pesanan << "</td></tr>\n";
    out << "    <tr><td>Pelanggan</td><td>" << escapeHtml(s.nama_pelanggan) << "</td></tr>\n";
    out << "    <tr><td>No. WA</td><td>" << escapeHtml(s.no_wa) << "</td></tr>\n";
    out << "    <tr><td>Layanan</td><td>" << escapeHtml(infoLayanan) << "</td></tr>\n";
    out << "    <tr><td>Metode Bayar</td><td>" << escapeHtml(t.metode) << "</td></tr>\n";
    out << "  </table>\n";

    out << "  <table class=\"item\">\n";
    out << "    <tr><th>Menu</th><th class=\"kanan\">Qty</th><th class=\"kanan\">Harga</th><th class=\"kanan\">Subtotal</th></tr>\n";
    for (size_t i = 0; i < s.pesanan.item.size(); i++) {
        out << "    <tr><td>" << escapeHtml(s.pesanan.item[i].nama_menu) << "</td>"
            << "<td class=\"kanan\">" << s.pesanan.item[i].jumlah << "</td>"
            << "<td class=\"kanan\">" << rupiah(s.pesanan.item[i].harga) << "</td>"
            << "<td class=\"kanan\">" << rupiah(s.pesanan.item[i].harga * s.pesanan.item[i].jumlah) << "</td></tr>\n";
    }
    if (!t.item_gratis.empty() && t.item_gratis != "-") {
        out << "    <tr class=\"gratis-row\"><td>" << escapeHtml(t.item_gratis)
            << " (Tukar Poin)</td><td class=\"kanan\">1</td>"
            << "<td class=\"kanan\">GRATIS</td><td class=\"kanan\">Rp 0</td></tr>\n";
    }
    out << "  </table>\n";

    out << "  <table class=\"ringkasan\">\n";
    out << "    <tr><td>Subtotal</td><td class=\"kanan\">" << rupiah(t.subtotal) << "</td></tr>\n";
    if (t.diskon_poin > 0) {
        out << "    <tr><td>Diskon Poin (" << t.poin_dipakai << " pts)</td><td class=\"kanan\">-"
            << rupiah(t.diskon_poin) << "</td></tr>\n";
    }
    out << "    <tr class=\"grand\"><td>TOTAL BAYAR</td><td class=\"kanan\">" << rupiah(t.total) << "</td></tr>\n";
    out << "    <tr><td>Bayar (" << escapeHtml(t.metode) << ")</td><td class=\"kanan\">" << rupiah(t.bayar) << "</td></tr>\n";
    out << "    <tr><td>Kembalian</td><td class=\"kanan\">" << rupiah(t.kembali) << "</td></tr>\n";
    out << "  </table>\n";

    if (s.is_member) {
        out << "  <div class=\"poin-box\">\n";
        out << "    <b>INFO POIN MEMBER</b><br>\n";
        out << "    Poin Dipakai : " << t.poin_dipakai << " poin<br>\n";
        out << "    Poin Didapat : +" << t.poin_didapat << " poin (Rp 1.000 = 1 poin)<br>\n";
        out << "    Saldo Poin Sekarang : <b>" << s.saldo_poin << " poin</b>\n";
        out << "  </div>\n";
    }

    out << "  <div class=\"footer\">\n";
    out << "    <div class=\"lunas\">LUNAS</div>\n";
    out << "    <p class=\"terima-kasih\">Terima kasih sudah memesan di THE BONE!<br>"
        << "Simpan struk ini sebagai bukti pembayaran.</p>\n";
    out << "  </div>\n";

    out << "  <div class=\"aksi\">\n";
    out << "    <button class=\"btn-print\" onclick=\"window.print()\">Cetak / Print Struk</button>\n";
    out << "  </div>\n";
    out << "</div>\n</body>\n</html>\n";
    out.close();

    cout << "Struk web dibuat: " << namaFile << " (membuka browser...)\n";
    bukaBrowser(namaFile);
}

void cetakUlangStrukWeb() {
    tampilRiwayat();
    vector<DataTransaksi> daftar = muatTransaksi();
    if (daftar.empty()) return;

    int id = bacaInt("ID transaksi untuk cetak struk web (0 = batal): ", 0, 1000000);
    if (id == 0) return;

    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].id_transaksi == id) {
            cetakStrukWeb(daftar[i]);
            return;
        }
    }
    cout << "ID transaksi tidak ditemukan.\n";
}
