// uji.cpp - Pengujian awal SiPus (F1, F2, F5, F6)
#include "sipus.h"
#include <iostream>
#include <sstream>

int lulus = 0, gagal = 0;
void cek(bool kondisi, const string& nama) {
    cout << (kondisi ? "[LULUS] " : "[GAGAL] ") << nama << '\n';
    kondisi ? lulus++ : gagal++;
}

void ujiModulBuku() {
    cout << "\n===== F1, F5, F6 - Pengujian silang =====\n";
    DaftarBuku d;
    inisialisasi(d, 2);
    cek(d.data != nullptr && d.n == 0 && d.kapasitas == 2, "F1 - Inisialisasi");
    Buku b1{"BK-001", "Struktur Data", "Budi", 0, 2024, 2, 4};
    Buku b2{"BK-002", "algoritma", "Sari", 0, 2023, 1, 9};
    Buku b3{"BK-003", "Basis Data", "Andi", 1, 2022, 3, 1};
    cek(tambahBuku(d, b2), "F1 - Tambah buku");
    cek(tambahBuku(d, b1), "F1 - Tambah buku kedua");
    cek(!tambahBuku(d, b1), "F1 - Kode duplikat ditolak");
    Buku salah = b3;
    salah.kode = "BK-ABC";
    cek(!tambahBuku(d, salah), "F1 - Format kode salah ditolak");
    salah = b3; salah.stok = -1;
    cek(!tambahBuku(d, salah), "F1 - Stok negatif ditolak");
    salah = b3; salah.kategori = JML_KATEGORI;
    cek(!tambahBuku(d, salah), "F1 - Kategori tidak valid ditolak");
    cek(tambahBuku(d, b3) && d.n == 3 && d.kapasitas >= 3 &&
        cariKode(d, b1.kode) && cariKode(d, b2.kode), "F1 - Array membesar dan data terjaga");
    Buku baru = b1; baru.penulis = "Wati"; baru.totalDipinjam = 0;
    bool ubah = ubahBuku(d, b1.kode, baru);
    Buku* p = cariKode(d, b1.kode);
    cek(ubah && p && p->penulis == "Wati" && p->totalDipinjam == 4, "F1 - Ubah tanpa merusak statistik");
    Transaksi aktif{}; aktif.kodeBuku = b1.kode; aktif.selesai = false;
    DaftarTransaksi t{&aktif, 1, 1}; // fixture sementara, bukan array milik modul transaksi
    cek(!hapusBuku(d, b1.kode, t) && cariKode(d, b1.kode), "F1 - Buku masih dipinjam tidak boleh dihapus");
    cek(!hapusBuku(d, "BK-999", t), "F1 - Hapus kode tidak ada ditolak");
    cek(cariJudul(d, "DATA") == 2, "F5 - Potongan judul tanpa peka kapital");
    cek(cariJudul(d, "tidak ada") == 0, "F5 - Judul tidak ditemukan");
    urutkanJudul(d);
    cek(d.n == 3 && d.data[0].kode == b2.kode && d.data[1].kode == b3.kode && d.data[2].kode == b1.kode, "F6 - Urut judul menaik");
    urutkanDipinjam(d);
    cek(d.n == 3 && d.data[0].kode == b2.kode && d.data[1].kode == b1.kode && d.data[2].kode == b3.kode && d.data[0].stok == 1, "F6 - Urut dipinjam menurun dan record utuh");
    urutkanKode(d);
    cek(d.n == 3 && d.data[0].kode == b1.kode && d.data[1].kode == b2.kode && d.data[2].kode == b3.kode, "F6 - Urut kode menaik");
    cek(binarySearchKode(d.data, 0, d.n - 1, b3.kode) == 2, "F5 - Binary search menemukan kode");
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-999") == -1, "F5 - Binary search kode tidak ada");
    cek(binarySearchKode(d.data, 0, -1, b1.kode) == -1, "F5 - Binary search array kosong");
    aktif.selesai = true;
    cek(hapusBuku(d, b1.kode, t) && d.n == 2 && !cariKode(d, b1.kode), "F1 - Buku selesai dipinjam dapat dihapus");
    bebaskan(d);
    cek(d.data == nullptr && d.n == 0 && d.kapasitas == 0, "F1 - Bebaskan memori");
}

void ujiModulAnggota() {
    cout << "\n===== F2 - Pengujian awal anggota =====\n";
    DaftarAnggota d;
    inisialisasi(d, 2);
    cek(d.data && d.n == 0 && d.kapasitas == 2, "F2 - Inisialisasi");
    Anggota a{"AG-001", "Budi", "Informatika", 0};
    cek(tambahAnggota(d, a), "F2 - Tambah anggota valid");
    cek(!tambahAnggota(d, a), "F2 - ID duplikat ditolak");
    cek(!tambahAnggota(d, {"XX-002", "Sari", "Informatika", 0}), "F2 - ID salah ditolak");
    cek(!tambahAnggota(d, {"AG-002", "", "Informatika", 0}), "F2 - Nama kosong ditolak");
    cek(!tambahAnggota(d, {"AG-002", "Sari", "", 0}), "F2 - Prodi kosong ditolak");
    bool kedua = tambahAnggota(d, {"AG-002", "Sari", "Informatika", 0});
    bool ketiga = tambahAnggota(d, {"AG-003", "Andi", "Informatika", 0});
    cek(kedua && ketiga && d.n == 3 && d.kapasitas == 4 && d.data[0].id == a.id, "F2 - Array membesar dan data terjaga");
    const DaftarAnggota& baca = d;
    const Anggota* p = cariAnggota(baca, a.id);
    cek(p && p->nama == "Budi", "F2 - Cari anggota (const)");
    cek(!cariAnggota(d, "AG-999"), "F2 - Anggota tidak ditemukan");
    Anggota baru{"AG-999", "Budi Wijaya", "Sistem Informasi", 3};
    bool ubah = ubahAnggota(d, a.id, baru);
    p = cariAnggota(baca, a.id);
    cek(ubah && p && p->nama == baru.nama && p->prodi == baru.prodi && p->sedangPinjam == 0 && p->id == a.id, "F2 - Ubah tanpa mengubah ID dan pinjaman");
    cek(!ubahAnggota(d, "AG-999", baru), "F2 - Ubah ID tidak ada ditolak");
    bebaskan(d);
    cek(!d.data && d.n == 0 && d.kapasitas == 0, "F2 - Bebaskan memori");
}

void ujiPeminjaman() {
    cout << "\n===== F3 - Peminjaman =====\n";
    DaftarBuku b; DaftarAnggota a; DaftarTransaksi t;
    inisialisasi(b, 2); inisialisasi(a, 2); inisialisasi(t, 2);
    bool siap = tambahBuku(b, {"BK-001", "Algoritma", "Budi", 0, 2024, 5, 0});
    siap = tambahBuku(b, {"BK-002", "Basis Data", "Sari", 1, 2024, 0, 0}) && siap;
    siap = tambahAnggota(a, {"AG-001", "Andi", "Informatika", 0}) && siap;
    siap = tambahAnggota(a, {"AG-002", "Sari", "Informatika", 0}) && siap;
    cek(siap && t.n == 0 && t.kapasitas == 2 && t.data, "F3 - Inisialisasi dan data awal");
    if (!siap) { bebaskan(t); bebaskan(a); bebaskan(b); return; }
    const Tanggal tanggal{3, 11, 2026};
    cek(!pinjamBuku(t,b,a,"AG-999","BK-001",tanggal), "F3 - Anggota tidak ada");
    cek(!pinjamBuku(t,b,a,"AG-001","BK-999",tanggal), "F3 - Buku tidak ada");
    cek(!pinjamBuku(t,b,a,"AG-001","BK-002",tanggal), "F3 - Stok kosong");
    cek(!pinjamBuku(t,b,a,"AG-001","BK-001",{31,2,2026}), "F3 - Tanggal tidak valid");
    cek(tanggalValid({29,2,2024}) && !tanggalValid({29,2,2026}), "F3 - Tahun kabisat");
    cek(t.n == 0 && b.data[0].stok == 5 && a.data[0].sedangPinjam == 0, "F3 - Penolakan tidak mengubah data");
    bool pertama = pinjamBuku(t,b,a,"AG-001","BK-001",tanggal);
    cek(pertama && t.n == 1 && t.data[0].nomor == 1 && !t.data[0].selesai && t.data[0].denda == 0 && t.data[0].tglKembali.hari == 0 && t.data[0].tglPinjam.hari == 3, "F3 - Transaksi baru");
    cek(b.data[0].stok == 4 && b.data[0].totalDipinjam == 1 && a.data[0].sedangPinjam == 1, "F3 - Stok dan penghitung diperbarui");
    bool kedua = pinjamBuku(t,b,a,"AG-001","BK-001",tanggal);
    bool ketiga = pinjamBuku(t,b,a,"AG-001","BK-001",tanggal);
    cek(kedua && ketiga && t.n == 3 && t.kapasitas == 4 && t.data[0].nomor == 1 && t.data[2].nomor == 3, "F3 - Array transaksi membesar");
    cek(!pinjamBuku(t,b,a,"AG-001","BK-001",tanggal) && t.n == 3 && a.data[0].sedangPinjam == 3 && b.data[0].stok == 2, "F3 - Pinjaman keempat ditolak");
    cek(pinjamBuku(t,b,a,"AG-002","BK-001",tanggal) && t.n == 4 && a.data[1].sedangPinjam == 1, "F3 - Anggota lain dapat meminjam");
    cek(!hapusBuku(b,"BK-001",t), "F3 - Buku aktif tidak dapat dihapus");
    bebaskan(t); bebaskan(a); bebaskan(b);
    cek(!t.data && t.n == 0 && t.kapasitas == 0, "F3 - Bebaskan memori");
}

// Pengujian F4: Pengembalian buku dan denda
void ujiPengembalian() {
    cout << "\n===== F4 - Pengembalian =====\n";
    DaftarBuku b; DaftarAnggota a; DaftarTransaksi t;
    inisialisasi(b, 2); inisialisasi(a, 2); inisialisasi(t, 2);
    bool siap = tambahBuku(b, {"BK-001", "Algoritma", "Budi", 0, 2024, 3, 0});
    siap = tambahAnggota(a, {"AG-001", "Andi", "Informatika", 0}) && siap;
    for (int i = 0; i < 3; i++) siap = pinjamBuku(t,b,a,"AG-001","BK-001",{3,11,2026}) && siap;
    cek(siap, "F4 - Persiapan tiga pinjaman");
    if (!siap) { bebaskan(t); bebaskan(a); bebaskan(b); return; }
    cek(!kembalikanBuku(t,b,a,999,{10,11,2026}), "F4 - Nomor tidak ditemukan");
    cek(!kembalikanBuku(t,b,a,1,{31,11,2026}), "F4 - Tanggal tidak valid");
    cek(!kembalikanBuku(t,b,a,1,{2,11,2026}), "F4 - Kembali sebelum pinjam ditolak");
    cek(!t.data[0].selesai && t.data[0].denda == 0 && b.data[0].stok == 0 && a.data[0].sedangPinjam == 3, "F4 - Penolakan tidak mengubah data");
    cek(kembalikanBuku(t,b,a,1,{8,11,2026}) && t.data[0].denda == 0, "F4 - Kembali lebih awal tanpa denda");
    cek(kembalikanBuku(t,b,a,2,{10,11,2026}) && t.data[1].denda == 0, "F4 - Tepat tujuh hari tanpa denda");
    cek(kembalikanBuku(t,b,a,3,{13,11,2026}) && t.data[2].denda == 3000, "F4 - Terlambat tiga hari");
    cek(t.data[2].selesai && t.data[2].tglKembali.hari == 13 && t.data[2].tglKembali.bulan == 11 && t.data[2].tglKembali.tahun == 2026, "F4 - Status dan tanggal kembali tersimpan");
    cek(b.data[0].stok == 3 && b.data[0].totalDipinjam == 3 && a.data[0].sedangPinjam == 0, "F4 - Stok pulih dan penghitung konsisten");
    cek(!kembalikanBuku(t,b,a,3,{14,11,2026}) && b.data[0].stok == 3 && t.data[2].denda == 3000, "F4 - Pengembalian ganda ditolak");
    cek(selisihHari({30,11,2026},{1,12,2026}) == 1, "F4 - Selisih lintas bulan");
    cek(selisihHari({31,12,2026},{1,1,2027}) == 1, "F4 - Selisih lintas tahun");
    cek(selisihHari({28,2,2024},{1,3,2024}) == 2 && selisihHari({28,2,2026},{1,3,2026}) == 1, "F4 - Tahun kabisat dan biasa");
    cek(selisihHari({3,11,2026},{3,11,2026}) == 0, "F4 - Tanggal sama");
    cek(hapusBuku(b,"BK-001",t), "F4 - Buku boleh dihapus setelah semua kembali");
    bebaskan(t); bebaskan(a); bebaskan(b);
}

// Pengujian F7: Laporan Rekap Bulanan 
void ujiRekap() {
    DaftarBuku b;
    DaftarAnggota a;
    DaftarTransaksi t;

    inisialisasi(b, 2);
    inisialisasi(a, 2);
    inisialisasi(t, 2);

    int r[JML_KATEGORI][JML_BULAN];

    // Uji 1: Rekap kosong dan reset array
    r[0][0] = 99;
    isiRekap(t, b, r, 2026);

    bool kosong = true;

    for (int i = 0; i < JML_KATEGORI; i++) {
        for (int j = 0; j < JML_BULAN; j++) {
            kosong = kosong && r[i][j] == 0;
        }
    }

    cek(kosong, "F7 - Rekap kosong dan reset");

    // Uji 2: Persiapan transaksi lintas tahun
    bool siap = tambahBuku(b, {
        "BK-001", "Algoritma", "A", 0, 2024, 3, 0
    });

    siap = tambahBuku(b, {
        "BK-002", "Basis Data", "B", 1, 2024, 3, 0
    }) && siap;

    siap = tambahAnggota(a, {
        "AG-001", "Andi", "Informatika", 0
    }) && siap;

    siap = pinjamBuku(t, b, a,
        "AG-001", "BK-001", {1, 1, 2026}) && siap;

    siap = pinjamBuku(t, b, a,
        "AG-001", "BK-001", {1, 12, 2026}) && siap;

    siap = kembalikanBuku(t, b, a,
        1, {2, 1, 2026}) && siap;

    siap = pinjamBuku(t, b, a,
        "AG-001", "BK-002", {1, 12, 2026}) && siap;

    siap = kembalikanBuku(t, b, a,
        2, {2, 12, 2026}) && siap;

    siap = pinjamBuku(t, b, a,
        "AG-001", "BK-002", {1, 1, 2027}) && siap;

    cek(siap, "F7 - Persiapan transaksi lintas tahun");

    // Uji 3: Indeks Januari dan Desember
    isiRekap(t, b, r, 2026);

    cek(r[0][0] == 1 && r[0][11] == 1,
        "F7 - Indeks Januari dan Desember");

    // Uji 4: Filter tahun dan kategori
    cek(r[1][11] == 1 && r[1][0] == 0,
        "F7 - Filter tahun dan kategori");

    // Uji 5: Transaksi selesai tetap dihitung
    cek(r[0][0] + r[0][11] == 2,
        "F7 - Transaksi selesai tetap dihitung");

    // Uji 6: Rekap seluruh tahun
    isiRekap(t, b, r);

    cek(r[1][0] == 1,
        "F7 - Rekap seluruh tahun");

    // Uji 7: Riwayat buku yang sudah dihapus
    bool hapus = hapusBuku(b, "BK-001", t);

    isiRekap(t, b, r, 2026);

    cek(hapus && r[0][0] == 1 && r[0][11] == 1,
        "F7 - Riwayat buku terhapus tetap dihitung");

    // Uji 8: Kategori historis tidak berubah
    b.data[0].kategori = 4;

    isiRekap(t, b, r, 2026);

    cek(r[1][11] == 1 && r[4][11] == 0,
        "F7 - Riwayat kategori tidak berubah");

    const string nama[] = {
        "Pemrograman",
        "Basis Data",
        "Jaringan",
        "Matematika",
        "Umum"
    };

    // Uji 9: Penentuan kategori terpopuler
    std::ostringstream out;

    auto* lama = cout.rdbuf(out.rdbuf());

    tampilRekap(r, nama);

    cout.rdbuf(lama);

    cek(out.str().find(
        "Kategori terpopuler: Pemrograman"
    ) != string::npos,
        "F7 - Kategori terpopuler");

    // Uji 10: Laporan tanpa transaksi
    isiRekap(t, b, r, 2025);

    out.str("");
    out.clear();

    lama = cout.rdbuf(out.rdbuf());

    tampilRekap(r, nama);

    cout.rdbuf(lama);

    cek(out.str().find(
        "Belum ada peminjaman"
    ) != string::npos,
        "F7 - Tidak ada kategori terpopuler saat kosong");

    // Membebaskan seluruh memori
    bebaskan(t);
    bebaskan(a);
    bebaskan(b);
}

int main() {
    ujiModulBuku();
    ujiModulAnggota();
    ujiPeminjaman();
    ujiPengembalian();
    ujiRekap();

    cout << "\n===== HASIL PENGUJIAN =====\n"
         << "Lulus : " << lulus << '\n'
         << "Gagal : " << gagal << '\n'
         << "Total : " << lulus + gagal << '\n';

    return gagal == 0 ? 0 : 1;
}
