// sipus.h - definisi tipe data dan prototipe fungsi
#ifndef SIPUS_H
#define SIPUS_H
#include <string>
using namespace std;

const int JML_KATEGORI = 5;      // Ukuran baris rekap
const int JML_BULAN    = 12;     // Ukuran kolom rekap
const int MAKS_PINJAM  = 3;      // Batas buku/anggota
const int DENDA_HARIAN = 1000;   // Rupiah per hari

struct Tanggal {
    int hari, bulan, tahun;
};

struct Buku {
    string kode;          // Format "BK-001"
    string judul;
    string penulis;
    int    kategori;      // 0..JML_KATEGORI-1
    int    tahun;
    int    stok;          // Eksemplar tersedia
    int    totalDipinjam; // Untuk statistik
};

struct Anggota {
    string id;            // Format "AG-001"
    string nama;
    string prodi;
    int    sedangPinjam;  // Maksimum MAKS_PINJAM
};

struct Transaksi {
    int     nomor;
    string  idAnggota;
    string  kodeBuku;
    Tanggal tglPinjam;
    Tanggal tglKembali;   // Diisi saat buku kembali
    bool    selesai;
    int     denda;
    int kategoriSaatPinjam = -1; // Riwayat kategori buku
};

// Pembungkus array dinamis: alamat, isi, kapasitas
struct DaftarBuku {
    Buku* data; int n, kapasitas;
};
struct DaftarAnggota {
    Anggota* data; int n, kapasitas;
};
struct DaftarTransaksi {
    Transaksi* data; int n, kapasitas;
};

// Modul Buku (Mahasiswa A) 
void inisialisasi(DaftarBuku& d, int kapasitasAwal);
void bebaskan(DaftarBuku& d);
bool tambahBuku(DaftarBuku& d, const Buku& b);
bool hapusBuku(DaftarBuku& d, const string& kode);
// Versi lengkap: menolak hapus jika buku masih dipinjam (ada transaksi belum selesai)
bool hapusBuku(DaftarBuku& d, const string& kode,
               const DaftarTransaksi& t);
bool ubahBuku(DaftarBuku& d, const string& kode, const Buku& baru);
Buku* cariKode(DaftarBuku& d, const string& kode);
void tampilBuku(const DaftarBuku& d);
bool formatKodeValid(const string& kode, const string& awalan);
int  cariJudul(const DaftarBuku& d, const string& kata);
void urutkanKode(DaftarBuku& d);
void urutkanJudul(DaftarBuku& d);
void urutkanDipinjam(DaftarBuku& d);
long long urutkanJudulSederhana(DaftarBuku& d);
long long urutkanJudulMerge(DaftarBuku& d);
int  binarySearchKode(const Buku arr[], int kiri,
                      int kanan, const string& kode);
void menuCari(DaftarBuku& d);
void menuUrut(DaftarBuku& d);
void menuBuku(DaftarBuku& d, const DaftarTransaksi& t);

// Modul Anggota (Mahasiswa B)
void inisialisasi(DaftarAnggota& d, int kapasitasAwal);
void bebaskan(DaftarAnggota& d);
bool tambahAnggota(DaftarAnggota& d, const Anggota& a);
bool ubahAnggota(DaftarAnggota& d, const string& id,
                 const Anggota& baru);
Anggota* cariAnggota(DaftarAnggota& d, const string& id);
const Anggota* cariAnggota(const DaftarAnggota& d,
                           const string& id);
void tampilAnggota(const DaftarAnggota& d);
void menuAnggota(DaftarAnggota& d);

// Modul Transaksi (Mahasiswa B)
void inisialisasi(DaftarTransaksi& d, int kapasitasAwal);
void bebaskan(DaftarTransaksi& d);

bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b,
                DaftarAnggota& a, const string& idAg,
                const string& kodeBk, const Tanggal& tgl);

bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b,
                   DaftarAnggota& a, int nomor,
                   const Tanggal& tgl);

bool tanggalValid(const Tanggal& tgl);
int selisihHari(const Tanggal& awal, const Tanggal& akhir);
int totalDendaRekursif(const Transaksi arr[], int n);

void riwayatTransaksiRekursif(const Transaksi arr[], int n,
                            const string& idAnggota);
void tampilTransaksi(const DaftarTransaksi& t);

// Modul Laporan (Mahasiswa B)
void isiRekap(const DaftarTransaksi& t,
              const DaftarBuku& b,
              int rekap[][JML_BULAN]);

void isiRekap(const DaftarTransaksi& t,
              const DaftarBuku& b,
              int rekap[][JML_BULAN], int tahun);

void tampilRekap(const int rekap[][JML_BULAN],
                 const string namaKategori[]);

#endif
