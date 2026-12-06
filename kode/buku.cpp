// buku.cpp - Modul Buku (Mahasiswa A): F1 kelola buku
#include <iostream>
#include <iomanip>
#include <sstream>
#include "sipus.h"
using namespace std;

const string NAMA_KATEGORI[JML_KATEGORI] =
    {"Pemrograman", "Basis Data", "Jaringan", "Matematika", "Umum"};

//  Memori dinamis 
void inisialisasi(DaftarBuku& d, int kapasitasAwal) {
    if (kapasitasAwal < 1 || kapasitasAwal > 4) kapasitasAwal = 4;
    d.data = new Buku[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarBuku& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

// Menggandakan kapasitas: alokasi baru, salin, bebaskan yang lama.
static void perbesar(DaftarBuku& d) {
    int kapBaru = d.kapasitas * 2;
    Buku* baru = new Buku[kapBaru];
    for (int i = 0; i < d.n; i++) baru[i] = d.data[i];
    delete[] d.data;
    d.data = baru;
    d.kapasitas = kapBaru;
}

// Validasi
// Format awalan + "-" + 3 digit, contoh "BK-001"
bool formatKodeValid(const string& kode, const string& awalan) {
    if (kode.size() != awalan.size() + 4) return false;
    if (kode.compare(0, awalan.size(), awalan) != 0) return false;
    if (kode[awalan.size()] != '-') return false;
    for (size_t i = awalan.size() + 1; i < kode.size(); i++)
        if (kode[i] < '0' || kode[i] > '9') return false;
    return true;
}

static bool bukuValid(const Buku& b) {
    return formatKodeValid(b.kode, "BK") &&
           b.judul.find_first_not_of(" \t\r\n") != string::npos &&
           b.penulis.find_first_not_of(" \t\r\n") != string::npos &&
           b.kategori >= 0 && b.kategori < JML_KATEGORI &&
           b.tahun > 0 && b.stok >= 0;
}

// F1: tambah, cari, ubah, hapus 
Buku* cariKode(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].kode == kode) return &d.data[i];
    return nullptr;
}

// Disisipkan terurut menurut kode agar binary search selalu valid.
bool tambahBuku(DaftarBuku& d, const Buku& b) {
    if (!bukuValid(b)) return false;
    if (cariKode(d, b.kode) != nullptr) return false;   // kode ganda
    if (d.n == d.kapasitas) perbesar(d);
    int i = d.n;
    while (i > 0 && d.data[i - 1].kode > b.kode) {
        d.data[i] = d.data[i - 1];
        i--;
    }
    d.data[i] = b;
    d.n++;
    return true;
}

bool ubahBuku(DaftarBuku& d, const string& kode, const Buku& baru) {
    Buku* p = cariKode(d, kode);
    if (p == nullptr) return false;
    if (baru.kode != kode || !bukuValid(baru)) return false;  // kode tetap
    int dipinjam = p->totalDipinjam;      // statistik tidak diubah manual
    *p = baru;
    p->totalDipinjam = dipinjam;
    return true;
}

static bool hapusBukuInternal(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].kode == kode) {
            for (int j = i; j < d.n - 1; j++) d.data[j] = d.data[j + 1];
            d.n--;
            return true;
        }
    }
    return false;
}

bool hapusBuku(DaftarBuku& d, const string& kode,
               const DaftarTransaksi& t) {
    for (int i = 0; i < t.n; i++)
        if (t.data[i].kodeBuku == kode && !t.data[i].selesai)
            return false; // masih dipinjam
    return hapusBukuInternal(d, kode);
}

// Tampilan
void tampilBuku(const DaftarBuku& d) {
    cout << "\n### F1 - Daftar Buku\n";
    cout << left << setw(8) << "Kode" << setw(26) << "Judul"
         << setw(16) << "Penulis" << setw(13) << "Kategori"
         << setw(6) << "Thn" << setw(6) << "Stok" << "Dipinjam\n";
    cout << string(82, '-') << "\n";
    if (d.n == 0) cout << "(belum ada data buku)\n";
    for (int i = 0; i < d.n; i++) {
        const Buku& b = d.data[i];
        cout << left << setw(8) << b.kode << setw(26) << b.judul.substr(0, 24)
             << setw(16) << b.penulis.substr(0, 14)
             << setw(13) << NAMA_KATEGORI[b.kategori]
             << setw(6) << b.tahun << setw(6) << b.stok
             << b.totalDipinjam << "\n";
    }
}

// Input
static int bacaInt(const string& label, int mn, int mx) {
    string baris;
    while (true) {
        cout << label;
        if (!getline(cin, baris)) return mn;
        istringstream ss(baris);
        int x;
        if (ss >> x && (ss >> ws).eof() && x >= mn && x <= mx) return x;
        cout << "Masukan tidak valid (" << mn << ".." << mx << ").\n";
    }
}

static string bacaTeks(const string& label) {
    string s;
    while (true) {
        cout << label;
        if (!getline(cin, s)) return "";
        if (s.find_first_not_of(" \t\r\n") != string::npos) return s;
        cout << "Tidak boleh kosong.\n";
    }
}

static string bacaKode() {
    string k;
    while (true) {
        k = bacaTeks("Kode (BK-xxx): ");
        if (formatKodeValid(k, "BK") || cin.fail()) return k;
        cout << "  Format harus BK-xxx, contoh BK-001.\n";
    }
}

static Buku bacaBukuBaru(const string& kode) {
    Buku b;
    b.kode = kode;
    b.judul = bacaTeks("Judul: ");
    b.penulis = bacaTeks("Penulis: ");
    cout << "Kategori: ";
    for (int i = 0; i < JML_KATEGORI; i++)
        cout << i << "=" << NAMA_KATEGORI[i] << (i + 1 < JML_KATEGORI ? ", " : "\n");
    b.kategori = bacaInt("Pilih kategori: ", 0, JML_KATEGORI - 1);
    b.tahun = bacaInt("Tahun terbit: ", 1, 2100);
    b.stok = bacaInt("Stok: ", 0, 1000);
    b.totalDipinjam = 0;
    return b;
}

void menuBuku(DaftarBuku& d, const DaftarTransaksi& t) {
    int p;
    do {
        cout << "\n### F1 - Kelola Buku\n1. Tambah\n2. Ubah\n3. Hapus\n"
             << "4. Tampilkan\n0. Kembali\n";
        p = bacaInt("Pilihan: ", 0, 4);
        if (p == 1) {
            Buku b = bacaBukuBaru(bacaKode());
            if (cin.fail()) return;
            cout << (tambahBuku(d, b) ? ">> Buku ditambahkan.\n"
                                      : ">> Gagal: data tidak valid atau kode sudah dipakai.\n");
        } else if (p == 2) {
            string k = bacaKode();
            if (cin.fail()) return;
            if (cariKode(d, k) == nullptr) cout << ">> Buku tidak ditemukan.\n";
            else {
                Buku baru = bacaBukuBaru(k);
                if (cin.fail()) return;
                cout << (ubahBuku(d, k, baru)
                              ? ">> Data diubah.\n" : ">> Gagal mengubah.\n");
            }
        } else if (p == 3) {
            string k = bacaKode();
            if (cin.fail()) return;
            if (cariKode(d, k) == nullptr) cout << ">> Buku tidak ditemukan.\n";
            else cout << (hapusBuku(d, k, t) ? ">> Buku dihapus.\n"
                              : ">> Ditolak: buku masih dipinjam.\n");
        } else if (p == 4) {
            tampilBuku(d);
        }
    } while (p != 0 && !cin.fail());
}

// fungsi bantu
static string kecil(const string& s) {          // ubah ke huruf kecil
    string h = s;
    for (size_t i = 0; i < h.size(); i++)
        if (h[i] >= 'A' && h[i] <= 'Z') h[i] = char(h[i] - 'A' + 'a');
    return h;
}

static void tukar(Buku& a, Buku& b) {           // menukar record utuh
    Buku tmp = a;
    a = b;
    b = tmp;
}

// pencarian
// Mengembalikan jumlah buku yang cocok (tidak peka huruf besar/kecil).
int cariJudul(const DaftarBuku& d, const string& kata) {
    string cari = kecil(kata);
    int ditemukan = 0;
    for (int i = 0; i < d.n; i++) {
        if (kecil(d.data[i].judul).find(cari) != string::npos) {
            const Buku& b = d.data[i];
            cout << b.kode << " | " << b.judul << " | " << b.penulis
                 << " | stok " << b.stok << "\n";
            ditemukan++;
        }
    }
    return ditemukan;
}

// Binary search rekursif. Syarat: arr terurut menaik menurut kode.
// Mengembalikan indeks, atau -1 jika tidak ditemukan.
int binarySearchKode(const Buku arr[], int kiri, int kanan,
                     const string& kode) {
    if (kiri > kanan) return -1;                 // basis: ruang kosong
    int tengah = kiri + (kanan - kiri) / 2;
    if (arr[tengah].kode == kode) return tengah; // basis: ketemu
    if (kode < arr[tengah].kode)
        return binarySearchKode(arr, kiri, tengah - 1, kode);
    return binarySearchKode(arr, tengah + 1, kanan, kode);
}

// pengurutan manual (tanpa std::sort)
// Insertion sort menurut kode (menaik).
void urutkanKode(DaftarBuku& d) {
    for (int i = 1; i < d.n; i++) {
        Buku kunci = d.data[i];
        int j = i - 1;
        while (j >= 0 && d.data[j].kode > kunci.kode) {
            d.data[j + 1] = d.data[j];
            j--;
        }
        d.data[j + 1] = kunci;
    }
}

// Selection sort menurut judul (menaik, tidak peka huruf besar/kecil).
// Mengembalikan jumlah perbandingan (untuk dibandingkan dengan merge sort).
long long urutkanJudulSederhana(DaftarBuku& d) {
    long long banding = 0;
    for (int i = 0; i < d.n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < d.n; j++) {
            banding++;
            if (kecil(d.data[j].judul) < kecil(d.data[min].judul)) min = j;
        }
        if (min != i) tukar(d.data[i], d.data[min]);
    }
    return banding;
}

void urutkanJudul(DaftarBuku& d) {
    urutkanJudulSederhana(d);
}

// Fitur tambahan: merge sort rekursif (menurut judul)
static void gabung(Buku arr[], Buku tmp[], int kiri, int tengah,
                   int kanan, long long& banding) {
    int i = kiri, j = tengah + 1, k = kiri;
    while (i <= tengah && j <= kanan) {
        banding++;
        if (kecil(arr[i].judul) <= kecil(arr[j].judul)) tmp[k++] = arr[i++];
        else tmp[k++] = arr[j++];
    }
    while (i <= tengah) tmp[k++] = arr[i++];
    while (j <= kanan) tmp[k++] = arr[j++];
    for (int x = kiri; x <= kanan; x++) arr[x] = tmp[x];
}

static void mergeSortRekursif(Buku arr[], Buku tmp[], int kiri, int kanan,
                              long long& banding) {
    if (kiri >= kanan) return;                       // basis: 0/1 elemen
    int tengah = kiri + (kanan - kiri) / 2;
    mergeSortRekursif(arr, tmp, kiri, tengah, banding);
    mergeSortRekursif(arr, tmp, tengah + 1, kanan, banding);
    gabung(arr, tmp, kiri, tengah, kanan, banding);
}

// Mengembalikan jumlah perbandingan.
long long urutkanJudulMerge(DaftarBuku& d) {
    long long banding = 0;
    if (d.n < 2) return 0;
    Buku* tmp = new Buku[d.n];
    mergeSortRekursif(d.data, tmp, 0, d.n - 1, banding);
    delete[] tmp;
    return banding;
}

// Selection sort menurut totalDipinjam (menurun: terpopuler di atas).
void urutkanDipinjam(DaftarBuku& d) {
    for (int i = 0; i < d.n - 1; i++) {
        int maks = i;
        for (int j = i + 1; j < d.n; j++)
            if (d.data[j].totalDipinjam > d.data[maks].totalDipinjam) maks = j;
        if (maks != i) tukar(d.data[i], d.data[maks]);
    }
}

// menu
void menuCari(DaftarBuku& d) {
    int p;
    do {
        cout << "\n### F5 - Pencarian Buku\n1. Berdasarkan potongan judul\n"
             << "2. Berdasarkan kode\n0. Kembali\n";
        p = bacaInt("Pilihan: ", 0, 2);
        if (p == 1) {
            string kata = bacaTeks("Kata kunci judul: ");
            if (cin.fail()) return;
            if (cariJudul(d, kata) == 0)
                cout << ">> Tidak ada judul yang cocok.\n";
        } else if (p == 2) {
            string kode = bacaKode();
            if (cin.fail()) return;
            urutkanKode(d);              // binary search butuh data terurut
            int pos = binarySearchKode(d.data, 0, d.n - 1, kode);
            if (pos < 0) cout << ">> Kode tidak ditemukan.\n";
            else cout << ">> " << d.data[pos].kode << " | "
                      << d.data[pos].judul << " | stok " << d.data[pos].stok << "\n";
        }
    } while (p != 0 && !cin.fail());
}

void menuUrut(DaftarBuku& d) {
    cout << "\n### F6 - Pengurutan Buku\n1. Kode\n2. Judul\n"
         << "3. Jumlah dipinjam (terbanyak)\n"
         << "4. Judul (bandingkan Merge Sort vs Selection Sort)\n0. Batal\n";
    int p = bacaInt("Pilihan: ", 0, 4);
    if (p == 0) return;
    if (p == 1) urutkanKode(d);
    else if (p == 2) urutkanJudul(d);
    else if (p == 3) urutkanDipinjam(d);
    else {
        if (d.n < 2) { cout << ">> Data kurang dari 2 buku.\n"; return; }
        DaftarBuku salinan;                          // salinan untuk pembanding
        salinan.data = new Buku[d.n];
        salinan.n = salinan.kapasitas = d.n;
        for (int i = 0; i < d.n; i++) salinan.data[i] = d.data[i];
        long long sederhana = urutkanJudulSederhana(salinan);
        long long merge = urutkanJudulMerge(d);
        delete[] salinan.data;
        cout << ">> Perbandingan Selection Sort: " << sederhana
             << "\n>> Perbandingan Merge Sort    : " << merge << "\n";
    }
    tampilBuku(d);
    urutkanKode(d);   // kembalikan urutan kode agar tambahBuku & binary search tetap valid
}