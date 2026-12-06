// main.cpp - Program utama SiPus: Sistem Peminjaman Perpustakaan Mini
#include <iostream>
#include <sstream>
#include "sipus.h"
using namespace std;

static const string NAMA_KAT[JML_KATEGORI] =
    {"Pemrograman", "Basis Data", "Jaringan", "Matematika", "Umum"};

// Input aman (satu baris penuh per masukan)
static int bacaInt(const string& label, int mn, int mx) {
    string baris;
    while (true) {
        cout << label;
        if (!getline(cin, baris)) return mn;          // EOF: hindari loop tak berhingga
        istringstream ss(baris);
        int x;
        if (ss >> x && (ss >> ws).eof() && x >= mn && x <= mx) return x;
        cout << "  Masukan tidak valid (" << mn << ".." << mx << ").\n";
    }
}

static string bacaTeks(const string& label) {
    string s;
    while (true) {
        cout << label;
        if (!getline(cin, s)) return "";
        if (s.find_first_not_of(" \t\r\n") != string::npos) return s;
        cout << "  Tidak boleh kosong.\n";
    }
}

// Format: hari bulan tahun, contoh "3 11 2026"
static bool bacaTanggal(Tanggal& tgl) {
    string baris;
    while (true) {
        cout << "Tanggal    : ";
        if (!getline(cin, baris)) return false;
        istringstream ss(baris);
        if (ss >> tgl.hari >> tgl.bulan >> tgl.tahun && (ss >> ws).eof() &&
            tanggalValid(tgl))
            return true;
        cout << "  Tanggal tidak valid. Format: hari bulan tahun (contoh 3 11 2026).\n";
    }
}

static Tanggal tambahHari(Tanggal t, int hari) {
    for (int i = 0; i < hari; i++) {
        t.hari++;
        if (!tanggalValid(t)) {
            t.hari = 1;
            t.bulan++;
            if (t.bulan > 12) { t.bulan = 1; t.tahun++; }
        }
    }
    return t;
}

// F3 - Peminjaman Buku
static void menuPinjam(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t) {
    cout << "\n### F3 - Peminjaman Buku\n";
    string idAg = bacaTeks("ID anggota : ");
    string kode = bacaTeks("Kode buku  : ");
    Tanggal tgl;
    if (idAg.empty() || kode.empty() || !bacaTanggal(tgl)) return;

    Anggota* ag = cariAnggota(a, idAg);
    Buku* bk = cariKode(b, kode);
    if (ag == nullptr) { cout << ">> Ditolak: anggota tidak ditemukan.\n"; return; }
    if (bk == nullptr) { cout << ">> Ditolak: buku tidak ditemukan.\n"; return; }
    if (bk->stok <= 0) { cout << ">> Ditolak: stok buku habis.\n"; return; }
    if (ag->sedangPinjam >= MAKS_PINJAM) {
        cout << ">> Ditolak: batas " << MAKS_PINJAM << " buku sudah tercapai.\n";
        return;
    }
    if (!pinjamBuku(t, b, a, idAg, kode, tgl)) {
        cout << ">> Gagal memproses peminjaman.\n";
        return;
    }
    Tanggal batas = tambahHari(tgl, 7);
    cout << ">> Berhasil. Nomor transaksi: " << t.data[t.n - 1].nomor << "\n"
         << ">> Batas kembali: " << batas.hari << "/" << batas.bulan << "/"
         << batas.tahun << " (7 hari)\n";
}

// F4 - Pengembalian Buku
static void menuKembali(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t) {
    cout << "\n### F3 - Peminjaman Buku\n";
    int nomor = bacaInt("Nomor transaksi : ", 1, 2000000000);
    Tanggal tgl;
    if (!bacaTanggal(tgl)) return;

    int idx = -1;
    for (int i = 0; i < t.n; i++)
        if (t.data[i].nomor == nomor) idx = i;
    if (idx < 0) { cout << ">> Ditolak: transaksi tidak ditemukan.\n"; return; }
    if (t.data[idx].selesai) { cout << ">> Ditolak: buku sudah dikembalikan.\n"; return; }
    if (selisihHari(t.data[idx].tglPinjam, tgl) < 0) {
        cout << ">> Ditolak: tanggal kembali sebelum tanggal pinjam.\n";
        return;
    }
    if (!kembalikanBuku(t, b, a, nomor, tgl)) {
        cout << ">> Gagal memproses pengembalian.\n";
        return;
    }
    int lama = selisihHari(t.data[idx].tglPinjam, tgl);
    int telat = lama > 7 ? lama - 7 : 0;
    cout << ">> Berhasil dikembalikan. Lama pinjam: " << lama << " hari\n";
    if (telat > 0)
        cout << ">> Terlambat " << telat << " hari. Denda: Rp"
             << t.data[idx].denda << "\n";
    else
        cout << ">> Tepat waktu. Tidak ada denda.\n";
}

// F7 dan F8 - Laporan
static void menuLaporan(const DaftarBuku& b, const DaftarTransaksi& t) {
    int p;
    do {
        cout << "\n### F7 dan F8 - Laporan\n1. Rekap peminjaman kategori x bulan\n"
             << "2. Total denda seluruh transaksi\n"
             << "3. Riwayat transaksi seorang anggota\n"
             << "4. Daftar seluruh transaksi\n0. Kembali\n";
        p = bacaInt("Pilihan: ", 0, 4);
        if (p == 1) {
            int tahun = bacaInt("Tahun (0 = semua tahun): ", 0, 9999);
            int rekap[JML_KATEGORI][JML_BULAN];
            isiRekap(t, b, rekap, tahun);
            if (tahun == 0)
                cout << "\n### F7 - Rekap Peminjaman (Semua Tahun)\n";
            else
                cout << "\n### F7 - Rekap Peminjaman " << tahun << "\n";
            tampilRekap(rekap, NAMA_KAT);
        } else if (p == 2) {
            cout << "\n### F8 - Total Denda\n";
            cout << ">> Total denda: Rp" << totalDendaRekursif(t.data, t.n) << "\n";
        } else if (p == 3) {
            cout << "\n### F8 - Riwayat Transaksi Anggota\n";
            string id = bacaTeks("ID anggota (AG-xxx): ");
            if (!id.empty()) riwayatTransaksiRekursif(t.data, t.n, id);
        } else if (p == 4) {
            tampilTransaksi(t);
        }
    } while (p != 0 && !cin.eof());
}

int main() {
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;
    inisialisasi(buku, 4);        // kapasitas awal kecil agar pembesaran teruji
    inisialisasi(anggota, 4);
    inisialisasi(transaksi, 4);

    int pilihan;
    do {
        cout << "\n## SiPus - Perpustakaan Mini\n"
             << "1. Kelola Buku      5. Kembalikan Buku\n"
             << "2. Kelola Anggota   6. Cari Buku\n"
             << "3. Daftar Buku      7. Laporan Bulanan\n"
             << "4. Pinjam Buku      8. Urutkan Buku\n"
             << "0. Keluar\n";
        pilihan = bacaInt("Pilihan: ", 0, 8);
        switch (pilihan) {
            case 1: menuBuku(buku, transaksi);                   break;
            case 2: menuAnggota(anggota);                        break;
            case 3: tampilBuku(buku);                            break;
            case 4: menuPinjam(buku, anggota, transaksi);        break;
            case 5: menuKembali(buku, anggota, transaksi);       break;
            case 6: menuCari(buku);                              break;
            case 7: menuLaporan(buku, transaksi);                break;
            case 8: menuUrut(buku);                              break;
            default: break;
        }
    } while (pilihan != 0);

    bebaskan(buku);               // wajib: tidak boleh ada kebocoran
    bebaskan(anggota);
    bebaskan(transaksi);
    return 0;
}