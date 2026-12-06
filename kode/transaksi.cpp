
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


// F4: Pengembalian Buku dan Denda 

// Mengubah tanggal menjadi jumlah hari sejak 1 Januari tahun 1
static int tanggalKeHari(const Tanggal& tgl) {
    const int hariPerBulan[12] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    int tahun = tgl.tahun - 1;

    // Jumlah hari dari tahun-tahun sebelumnya
    int total = tahun * 365
              + tahun / 4
              - tahun / 100
              + tahun / 400;

    // Jumlah hari dari bulan-bulan sebelumnya
    for (int i = 1; i < tgl.bulan; i++) {
        total += hariPerBulan[i - 1];

        if (i == 2 && tahunKabisat(tgl.tahun)) {
            total++;
        }
    }

    return total + tgl.hari - 1;
}

// Menghitung selisih dua tanggal
int selisihHari(const Tanggal& awal,
                const Tanggal& akhir) {
    if (!tanggalValid(awal) || !tanggalValid(akhir)) {
        return -1;
    }

    return tanggalKeHari(akhir) - tanggalKeHari(awal);
}

// Menghitung keterlambatan dan denda
// Menggunakan reference sebagai parameter keluaran
static bool hitungDenda(const Tanggal& awal,
                        const Tanggal& akhir,
                        int& terlambat,
                        int& denda) {
    const int lamaPinjam = selisihHari(awal, akhir);

    if (lamaPinjam < 0) {
        return false;
    }

    int hariTerlambat = lamaPinjam > 7
                       ? lamaPinjam - 7 : 0;

    // Mencegah integer overflow
    if (hariTerlambat >
        std::numeric_limits<int>::max() / DENDA_HARIAN) {
        return false;
    }

    terlambat = hariTerlambat;
    denda = terlambat * DENDA_HARIAN;

    return true;
}

// F4 - Pengembalian buku
bool kembalikanBuku(DaftarTransaksi& t,
                    DaftarBuku& b,
                    DaftarAnggota& a,
                    int nomor,
                    const Tanggal& tgl) {

    // Validasi tanggal pengembalian
    if (!tanggalValid(tgl)) {
        return false;
    }

    // Mencari transaksi berdasarkan nomor
    Transaksi* transaksi = nullptr;

    for (int i = 0; i < t.n; i++) {
        if (t.data[i].nomor == nomor) {
            transaksi = &t.data[i];
            break;
        }
    }

    // Menolak transaksi yang tidak ditemukan
    // atau sudah selesai
    if (transaksi == nullptr || transaksi->selesai) {
        return false;
    }

    // Menghitung keterlambatan dan denda
    int terlambat = 0;
    int denda = 0;

    if (!hitungDenda(transaksi->tglPinjam, tgl,
                     terlambat, denda)) {
        return false;
    }

    // Mencari buku dan anggota terkait
    Buku* buku = cariKode(b, transaksi->kodeBuku);
    Anggota* anggota = cariAnggota(a, transaksi->idAnggota);

    if (buku == nullptr || anggota == nullptr) {
        return false;
    }

    // Validasi konsistensi data
    if (anggota->sedangPinjam <= 0 ||
        buku->stok == std::numeric_limits<int>::max()) {
        return false;
    }

    // Memperbarui data transaksi
    transaksi->tglKembali = tgl;
    transaksi->selesai = true;
    transaksi->denda = denda;

    // Mengembalikan stok buku
    buku->stok++;

    // Mengurangi jumlah pinjaman aktif
    anggota->sedangPinjam--;

    return true;
}
