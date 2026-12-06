
// transaksi.cpp - Modul Transaksi (Mahasiswa B)
#include "sipus.h"
#include <limits>

// Inisialisasi array dinamis transaksi
void inisialisasi(DaftarTransaksi& d, int kapasitasAwal) {
    if (kapasitasAwal < 1 || kapasitasAwal > 4) {
        kapasitasAwal = 4;
    }

    d.data = new Transaksi[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

// Membebaskan memori transaksi
void bebaskan(DaftarTransaksi& d) {
    delete[] d.data;

    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

// Memperbesar kapasitas array transaksi
static void perbesarKapasitas(DaftarTransaksi& d) {
    int kapasitasBaru = d.kapasitas == 0
                       ? 1 : d.kapasitas * 2;

    Transaksi* dataBaru = new Transaksi[kapasitasBaru];

    for (int i = 0; i < d.n; i++) {
        dataBaru[i] = d.data[i];
    }

    delete[] d.data;

    d.data = dataBaru;
    d.kapasitas = kapasitasBaru;
}

// Memeriksa tahun kabisat
static bool tahunKabisat(int tahun) {
    return tahun % 400 == 0 ||
           (tahun % 4 == 0 && tahun % 100 != 0);
}

// Memvalidasi tanggal berdasarkan kalender Gregorian
bool tanggalValid(const Tanggal& tgl) {
    const int hariPerBulan[12] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (tgl.tahun < 1 || tgl.tahun > 9999 ||
        tgl.bulan < 1 || tgl.bulan > 12) {
        return false;
    }

    int batas = hariPerBulan[tgl.bulan - 1];

    if (tgl.bulan == 2 && tahunKabisat(tgl.tahun)) {
        batas++;
    }

    return tgl.hari >= 1 && tgl.hari <= batas;
}

// F3 - Peminjaman buku
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b,
                DaftarAnggota& a, const string& idAg,
                const string& kodeBk, const Tanggal& tgl) {

    // Validasi tanggal
    if (!tanggalValid(tgl)) {
        return false;
    }

    // Mencari anggota dan buku
    Anggota* anggota = cariAnggota(a, idAg);
    Buku* buku = cariKode(b, kodeBk);

    // Validasi keberadaan anggota dan buku
    if (anggota == nullptr || buku == nullptr) {
        return false;
    }

    // Validasi stok dan batas peminjaman
    if (buku->stok <= 0 ||
        anggota->sedangPinjam >= MAKS_PINJAM) {
        return false;
    }

    // Mencegah integer overflow
    if (buku->totalDipinjam ==
        std::numeric_limits<int>::max()) {
        return false;
    }

    // Membuat nomor transaksi unik
    int nomor = 0;

    for (int i = 0; i < t.n; i++) {
        if (t.data[i].nomor > nomor) {
            nomor = t.data[i].nomor;
        }
    }

    if (nomor == std::numeric_limits<int>::max()) {
        return false;
    }

    // Membuat record transaksi baru
    Transaksi baru{
        nomor + 1,
        idAg,
        kodeBk,
        tgl,
        {0, 0, 0},
        false,
        0
    };

    // Memperbesar array apabila penuh
    if (t.n >= t.kapasitas) {
        perbesarKapasitas(t);
    }

    // Menyimpan transaksi
    t.data[t.n] = baru;
    t.n++;

    // Memperbarui data buku dan anggota
    buku->stok--;
    buku->totalDipinjam++;
    anggota->sedangPinjam++;

    return true;
}
