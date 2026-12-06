#include "sipus.h"
#include <limits>
#include <iostream>
#include <iomanip>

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
        0,
        buku->kategori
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


// ---- F7: Laporan Rekap Peminjaman Bulanan ----

// Mengisi array rekap berdasarkan kategori dan bulan
// Tahun 0 berarti menghitung seluruh tahun
void isiRekap(const DaftarTransaksi& t,
              const DaftarBuku& b,
              int rekap[][JML_BULAN], int tahun) {

    // Reset seluruh elemen array 2D
    for (int i = 0; i < JML_KATEGORI; i++) {
        for (int j = 0; j < JML_BULAN; j++) {
            rekap[i][j] = 0;
        }
    }

    // Membaca seluruh transaksi
    for (int i = 0; i < t.n; i++) {
        const Transaksi& tr = t.data[i];

        // Melewati tanggal yang tidak valid
        if (!tanggalValid(tr.tglPinjam)) {
            continue;
        }

        // Filter berdasarkan tahun
        if (tahun != 0 && tr.tglPinjam.tahun != tahun) {
            continue;
        }

        int kategori = tr.kategoriSaatPinjam;

        // Kompatibilitas dengan transaksi lama
        // yang belum menyimpan kategori
        if (kategori == -1) {
            for (int j = 0; j < b.n; j++) {
                if (b.data[j].kode == tr.kodeBuku) {
                    kategori = b.data[j].kategori;
                    break;
                }
            }
        }

        // Memasukkan transaksi ke array 2D
        if (kategori >= 0 && kategori < JML_KATEGORI) {
            rekap[kategori][tr.tglPinjam.bulan - 1]++;
        }
    }
}

// Mempertahankan prototipe wajib dari dosen
void isiRekap(const DaftarTransaksi& t,
              const DaftarBuku& b,
              int rekap[][JML_BULAN]) {
    isiRekap(t, b, rekap, 0);
}

// Menampilkan laporan rekap peminjaman
void tampilRekap(const int rekap[][JML_BULAN],
                 const string namaKategori[]) {

    const string bulan[JML_BULAN] = {
        "Jan", "Feb", "Mar", "Apr", "Mei", "Jun",
        "Jul", "Agu", "Sep", "Okt", "Nov", "Des"
    };

    long long totalKolom[JML_BULAN]{};
    long long totalBaris[JML_KATEGORI]{};

    long long total = 0;
    long long terbesar = 0;

    // Menampilkan header tabel
    cout << left << setw(17) << "Kategori" << right;

    for (int j = 0; j < JML_BULAN; j++) {
        cout << setw(6) << bulan[j];
    }

    cout << setw(9) << "Total" << '\n';

    // Menampilkan isi tabel
    // sekaligus menghitung total baris dan kolom
    for (int i = 0; i < JML_KATEGORI; i++) {
        cout << left << setw(17)
             << namaKategori[i] << right;

        for (int j = 0; j < JML_BULAN; j++) {
            cout << setw(6) << rekap[i][j];

            totalBaris[i] += rekap[i][j];
            totalKolom[j] += rekap[i][j];
        }

        cout << setw(9) << totalBaris[i] << '\n';

        total += totalBaris[i];

        if (totalBaris[i] > terbesar) {
            terbesar = totalBaris[i];
        }
    }

    // Menampilkan total seluruh kolom
    cout << left << setw(17) << "Total" << right;

    for (int j = 0; j < JML_BULAN; j++) {
        cout << setw(6) << totalKolom[j];
    }

    cout << setw(9) << total << '\n';

    // Menentukan kategori terpopuler
    cout << "Kategori terpopuler: ";

    if (terbesar == 0) {
        cout << "Belum ada peminjaman";
    } else {
        bool pertama = true;

        for (int i = 0; i < JML_KATEGORI; i++) {
            if (totalBaris[i] == terbesar) {
                if (!pertama) {
                    cout << ", ";
                }

                cout << namaKategori[i];
                pertama = false;
            }
        }
    }

    cout << '\n';
}


// F8: Total Denda dan Riwayat Transaksi

// Menghitung total denda secara rekursif
int totalDendaRekursif(const Transaksi arr[], int n) {
    // Base case
    if (n <= 0) {
        return 0;
    }

    // Recursive case
    int subtotal = totalDendaRekursif(arr, n - 1);
    int denda = arr[n - 1].denda;

    // Mencegah integer overflow
    if (denda > std::numeric_limits<int>::max() - subtotal) {
        return std::numeric_limits<int>::max();
    }

    return subtotal + denda;
}

// Menampilkan tanggal
static void tampilTanggal(const Tanggal& tgl) {
    cout << tgl.hari << '/'
         << tgl.bulan << '/'
         << tgl.tahun;
}

// Menampilkan detail satu transaksi
static void tampilDetailTransaksi(const Transaksi& tr) {
    cout << "\nNomor transaksi : " << tr.nomor
         << "\nID anggota      : " << tr.idAnggota
         << "\nKode buku       : " << tr.kodeBuku
         << "\nTanggal pinjam  : ";

    tampilTanggal(tr.tglPinjam);

    cout << "\nTanggal kembali : ";

    if (tr.selesai) {
        tampilTanggal(tr.tglKembali);
    } else {
        cout << "-";
    }

    cout << "\nStatus          : "
         << (tr.selesai ? "Selesai" : "Dipinjam")
         << "\nDenda           : Rp" << tr.denda
         << "\n--------------------------------\n";
}

// Fungsi pembantu rekursif untuk riwayat anggota
static int cariRiwayatRekursif(const Transaksi arr[],
                               int n,
                               const string& idAnggota) {
    // Base case
    if (n <= 0) {
        return 0;
    }

    // Recursive case
    int jumlah = cariRiwayatRekursif(
        arr, n - 1, idAnggota
    );

    // Memeriksa transaksi saat ini
    const Transaksi& tr = arr[n - 1];

    if (tr.idAnggota == idAnggota) {
        tampilDetailTransaksi(tr);
        jumlah++;
    }

    return jumlah;
}

// Menampilkan riwayat transaksi seorang anggota
void riwayatTransaksiRekursif(const Transaksi arr[],
                             int n,
                             const string& idAnggota) {

    cout << "\n===== RIWAYAT TRANSAKSI =====\n"
         << "ID anggota: " << idAnggota << '\n';

    int jumlah = cariRiwayatRekursif(
        arr, n, idAnggota
    );

    if (jumlah == 0) {
        cout << "Tidak ada riwayat transaksi.\n";
    }

    cout << "Total transaksi: " << jumlah << '\n';
}

// Menampilkan seluruh transaksi
void tampilTransaksi(const DaftarTransaksi& t) {
    cout << "\n===== DAFTAR TRANSAKSI =====\n";

    if (t.n == 0) {
        cout << "Belum ada transaksi.\n";
        return;
    }

    for (int i = 0; i < t.n; i++) {
        tampilDetailTransaksi(t.data[i]);
    }

    cout << "Total transaksi : " << t.n << '\n';

    cout << "Total denda     : Rp"
         << totalDendaRekursif(t.data, t.n)
         << '\n';
}
