// uji.cpp - Pengujian fungsional SiPus
#include "sipus.h"
#include <iostream>
#include <sstream>

int lulus = 0, gagal = 0;
void cek(bool kondisi, const string& nama) {
    cout << (kondisi ? "[LULUS] " : "[GAGAL] ") << nama << '\n';
    kondisi ? lulus++ : gagal++;
}

void ujiModulBuku() {
    cout << "\n### F1 - Kelola Buku\n";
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
    salah = b3; salah.judul = "";
    cek(!tambahBuku(d, salah), "F1 - Judul kosong ditolak");
    salah = b3; salah.judul = "   ";
    cek(!tambahBuku(d, salah), "F1 - Judul hanya spasi ditolak");
    salah = b3; salah.penulis = "";
    cek(!tambahBuku(d, salah), "F1 - Penulis kosong ditolak");
    salah = b3; salah.penulis = "   ";
    cek(!tambahBuku(d, salah), "F1 - Penulis hanya spasi ditolak");
    salah = b3; salah.tahun = 0;
    cek(!tambahBuku(d, salah), "F1 - Tahun tidak valid ditolak");
    cek(tambahBuku(d, b3) && d.n == 3 && d.kapasitas >= 3 &&
        cariKode(d, b1.kode) && cariKode(d, b2.kode), "F1 - Array membesar dan data terjaga");
    Buku baru = b1; baru.penulis = "Wati"; baru.totalDipinjam = 0;
    bool ubah = ubahBuku(d, b1.kode, baru);
    Buku* p = cariKode(d, b1.kode);
    cek(ubah && p && p->penulis == "Wati" && p->totalDipinjam == 4, "F1 - Ubah tanpa merusak statistik");
    Buku tidakValid = baru;
    tidakValid.judul = "   ";
    cek(!ubahBuku(d, b1.kode, tidakValid) &&
        p && p->judul == b1.judul && p->penulis == "Wati",
        "F1 - Perubahan data tidak valid ditolak");
    Transaksi aktif{}; aktif.kodeBuku = b1.kode; aktif.selesai = false;
    DaftarTransaksi t{&aktif, 1, 1};
    cek(!hapusBuku(d, b1.kode, t) && cariKode(d, b1.kode), "F1 - Buku masih dipinjam tidak boleh dihapus");
    cek(!hapusBuku(d, "BK-999", t), "F1 - Hapus kode tidak ada ditolak");
    aktif.selesai = true;
    cek(hapusBuku(d, b1.kode, t) && d.n == 2 && !cariKode(d, b1.kode), "F1 - Buku selesai dipinjam dapat dihapus");
    bebaskan(d);
    cek(d.data == nullptr && d.n == 0 && d.kapasitas == 0, "F1 - Bebaskan memori");
}

void ujiPencarian() {
    cout << "\n### F5 - Pencarian Buku\n";
    DaftarBuku d;
    inisialisasi(d, 2);
    bool siap = tambahBuku(d, {"BK-002", "algoritma", "Sari", 0, 2023, 1, 9});
    siap = tambahBuku(d, {"BK-001", "Struktur Data", "Wati", 0, 2024, 2, 4}) && siap;
    siap = tambahBuku(d, {"BK-003", "Basis Data", "Andi", 1, 2022, 3, 1}) && siap;
    cek(siap && d.n == 3, "F5 - Persiapan data buku");
    if (!siap) { bebaskan(d); return; }

    ostringstream hasilCari;
    streambuf* coutAsli = cout.rdbuf(hasilCari.rdbuf());
    int ditemukan = cariJudul(d, "DATA");
    cout.rdbuf(coutAsli);
    cek(ditemukan == 2 &&
        hasilCari.str().find("BK-001 | Struktur Data | Wati | stok 2") != string::npos &&
        hasilCari.str().find("BK-003 | Basis Data | Andi | stok 3") != string::npos &&
        hasilCari.str().find("BK-002") == string::npos,
        "F5 - Potongan judul tanpa peka kapital");

    hasilCari.str("");
    hasilCari.clear();
    cout.rdbuf(hasilCari.rdbuf());
    ditemukan = cariJudul(d, "tidak ada");
    cout.rdbuf(coutAsli);
    cek(ditemukan == 0 && hasilCari.str().empty(), "F5 - Judul tidak ditemukan");

    urutkanKode(d);
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-003") == 2, "F5 - Binary search menemukan kode");
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-999") == -1, "F5 - Binary search kode tidak ada");
    cek(binarySearchKode(nullptr, 0, -1, "BK-001") == -1, "F5 - Binary search array kosong");
    bebaskan(d);
}

void ujiPengurutan() {
    cout << "\n### F6 - Pengurutan Buku\n";
    DaftarBuku d;
    inisialisasi(d, 2);
    Buku b1{"BK-001", "Struktur Data", "Wati", 0, 2024, 2, 4};
    Buku b2{"BK-002", "algoritma", "Sari", 0, 2023, 1, 9};
    Buku b3{"BK-003", "Basis Data", "Andi", 1, 2022, 3, 1};
    bool siap = tambahBuku(d, b2);
    siap = tambahBuku(d, b1) && siap;
    siap = tambahBuku(d, b3) && siap;
    cek(siap && d.n == 3, "F6 - Persiapan data buku");
    if (!siap) { bebaskan(d); return; }

    urutkanJudul(d);
    cek(d.n == 3 && d.data[0].kode == b2.kode && d.data[1].kode == b3.kode && d.data[2].kode == b1.kode, "F6 - Urut judul menaik");
    urutkanDipinjam(d);
    cek(d.n == 3 && d.data[0].kode == b2.kode && d.data[1].kode == b1.kode && d.data[2].kode == b3.kode && d.data[0].stok == 1, "F6 - Urut dipinjam menurun dan record utuh");
    urutkanKode(d);
    cek(d.n == 3 && d.data[0].kode == b1.kode && d.data[1].kode == b2.kode && d.data[2].kode == b3.kode, "F6 - Urut kode menaik");
    bebaskan(d);
}

void ujiModulAnggota() {
    cout << "\n### F2 - Kelola Anggota\n";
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
    cout << "\n### F3 - Peminjaman Buku\n";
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
    cout << "\n### F4 - Pengembalian Buku\n";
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
    cout << "\n### F7 - Laporan Bulanan\n";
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

// Pengujian F8: Denda dan Riwayat Rekursif
void ujiRekursifTransaksi() {
    cout << "\n### F8 - Denda dan Riwayat Transaksi\n";

    DaftarBuku b;
    DaftarAnggota a;
    DaftarTransaksi t;

    inisialisasi(b, 2);
    inisialisasi(a, 2);
    inisialisasi(t, 2);

    // Uji 1: Base case total denda
    cek(totalDendaRekursif(t.data, t.n) == 0,
        "F8 - Total denda array kosong");

    // Uji 2: Base case array nullptr
    cek(totalDendaRekursif(nullptr, 0) == 0,
        "F8 - Base case nullptr");

    // Persiapan data
    bool siap = tambahBuku(b, {
        "BK-001", "Algoritma", "A", 0, 2024, 5, 0
    });

    siap = tambahBuku(b, {
        "BK-002", "Basis Data", "B", 1, 2024, 5, 0
    }) && siap;

    siap = tambahAnggota(a, {
        "AG-001", "Andi", "Informatika", 0
    }) && siap;

    siap = tambahAnggota(a, {
        "AG-002", "Budi", "Informatika", 0
    }) && siap;

    siap = pinjamBuku(t, b, a,
        "AG-001", "BK-001", {1, 1, 2026}) && siap;

    siap = pinjamBuku(t, b, a,
        "AG-001", "BK-002", {1, 1, 2026}) && siap;

    siap = pinjamBuku(t, b, a,
        "AG-002", "BK-001", {1, 1, 2026}) && siap;

    siap = pinjamBuku(t, b, a,
        "AG-002", "BK-002", {1, 1, 2026}) && siap;

    // Uji 3: Persiapan empat transaksi
    cek(siap && t.n == 4,
        "F8 - Persiapan empat transaksi");

    // Uji 4: Transaksi aktif belum memiliki denda
    cek(totalDendaRekursif(t.data, t.n) == 0,
        "F8 - Transaksi aktif tanpa denda");

    // Pengembalian transaksi pertama
    bool kembali1 = kembalikanBuku(
        t, b, a, 1, {9, 1, 2026}
    );

    // Uji 5: Total satu transaksi
    cek(kembali1 &&
        totalDendaRekursif(t.data, 1) == 1000,
        "F8 - Total satu transaksi Rp1000");

    // Pengembalian transaksi kedua
    bool kembali2 = kembalikanBuku(
        t, b, a, 2, {11, 1, 2026}
    );

    // Uji 6: Total dua transaksi
    cek(kembali2 &&
        totalDendaRekursif(t.data, 2) == 4000,
        "F8 - Total dua transaksi Rp4000");

    // Pengembalian transaksi ketiga tepat waktu
    bool kembali3 = kembalikanBuku(
        t, b, a, 3, {8, 1, 2026}
    );

    // Uji 7: Total seluruh transaksi
    cek(kembali3 &&
        totalDendaRekursif(t.data, t.n) == 4000,
        "F8 - Total seluruh transaksi Rp4000");

    // Uji 8: Riwayat anggota AG-001
    std::ostringstream out;
    auto* lama = cout.rdbuf(out.rdbuf());

    riwayatTransaksiRekursif(
        t.data, t.n, "AG-001"
    );

    cout.rdbuf(lama);

    string hasil = out.str();

    cek(hasil.find("Total transaksi: 2") != string::npos &&
        hasil.find("AG-002") == string::npos,
        "F8 - Riwayat sesuai ID anggota");

    // Uji 9: Urutan riwayat transaksi
    size_t posisi1 = hasil.find("Nomor transaksi : 1");
    size_t posisi2 = hasil.find("Nomor transaksi : 2");

    cek(posisi1 != string::npos &&
        posisi2 != string::npos &&
        posisi1 < posisi2,
        "F8 - Riwayat sesuai urutan transaksi");

    // Uji 10: Anggota tanpa riwayat
    out.str("");
    out.clear();

    lama = cout.rdbuf(out.rdbuf());

    riwayatTransaksiRekursif(
        t.data, t.n, "AG-999"
    );

    cout.rdbuf(lama);

    cek(out.str().find(
        "Tidak ada riwayat transaksi"
    ) != string::npos,
        "F8 - Anggota tanpa riwayat");

    // Uji 11: Riwayat aktif dan selesai
    out.str("");
    out.clear();

    lama = cout.rdbuf(out.rdbuf());

    riwayatTransaksiRekursif(
        t.data, t.n, "AG-002"
    );

    cout.rdbuf(lama);

    hasil = out.str();

    cek(hasil.find("Selesai") != string::npos &&
        hasil.find("Dipinjam") != string::npos &&
        hasil.find("Total transaksi: 2") != string::npos,
        "F8 - Riwayat aktif dan selesai");

    // Uji 12: Tampilan seluruh transaksi
    out.str("");
    out.clear();

    lama = cout.rdbuf(out.rdbuf());

    tampilTransaksi(t);

    cout.rdbuf(lama);

    hasil = out.str();

    cek(hasil.find("Total transaksi : 4") != string::npos &&
        hasil.find("Total denda     : Rp4000") != string::npos,
        "F8 - Tampilan seluruh transaksi dan denda");

    // Membebaskan memori
    bebaskan(t);
    bebaskan(a);
    bebaskan(b);
}

void ujiMergeSort();

int main() {
    cout << "## Pengujian SiPus\n";
    ujiModulBuku();
    ujiModulAnggota();
    ujiPeminjaman();
    ujiPengembalian();
    ujiPencarian();
    ujiPengurutan();
    ujiRekap();
    ujiRekursifTransaksi();
    ujiMergeSort();

    cout << "\n## Hasil Pengujian\n"
         << "Lulus : " << lulus << '\n'
         << "Gagal : " << gagal << '\n'
         << "Total : " << lulus + gagal << '\n';

    return gagal == 0 ? 0 : 1;
}

void ujiMergeSort() {
    cout << "\n### Fitur Tambahan - Merge Sort\n";
    DaftarBuku d, s;
    inisialisasi(d, 2); inisialisasi(s, 2);
    const char* judul[] = {"Zebra", "apel", "Mangga", "buah", "Cabai", "durian"};
    for (int i = 0; i < 6; i++) {
        string k = "BK-00" + to_string(i + 1);
        Buku b{k, judul[i], "X", 0, 2020, 1, 0};
        tambahBuku(d, b); tambahBuku(s, b);
    }
    long long m = urutkanJudulMerge(d);
    long long q = urutkanJudulSederhana(s);
    bool sama = d.n == 6 && s.n == 6;
    for (int i = 0; i < d.n; i++) sama = sama && d.data[i].kode == s.data[i].kode;
    cek(sama && d.data[0].judul == "apel" && d.data[5].judul == "Zebra",
        "Merge sort sama hasilnya dengan selection sort");
    cek(m > 0 && q == 15 && m < q, "Merge sort melakukan lebih sedikit perbandingan");
    DaftarBuku k; inisialisasi(k, 2);
    cek(urutkanJudulMerge(k) == 0, "Merge sort daftar kosong");

    // Pengujian satu buku
    tambahBuku(k, {"BK-001", "Algoritma", "Budi", 0, 2024, 2, 0});
    cek(urutkanJudulMerge(k) == 0 && k.n == 1 &&
        k.data[0].kode == "BK-001",
        "Merge sort satu buku");

    // Pengujian judul duplikat dan jumlah elemen ganjil
    DaftarBuku duplikat;
    inisialisasi(duplikat, 2);
    tambahBuku(duplikat, {"BK-001", "Zebra", "Budi", 0, 2024, 2, 4});
    tambahBuku(duplikat, {"BK-002", "Algoritma", "Sari", 1, 2023, 3, 7});
    tambahBuku(duplikat, {"BK-003", "algoritma", "Andi", 2, 2022, 1, 9});

    urutkanJudulMerge(duplikat);

    cek(duplikat.n == 3 &&
        duplikat.data[0].kode == "BK-002" &&
        duplikat.data[1].kode == "BK-003",
        "Merge sort judul duplikat tanpa peka kapital");

    cek(duplikat.n == 3 &&
        duplikat.data[0].judul == "Algoritma" &&
        duplikat.data[1].judul == "algoritma" &&
        duplikat.data[2].judul == "Zebra",
        "Merge sort jumlah elemen ganjil");

    // Pengujian keutuhan record
    cek(duplikat.n == 3 &&
        duplikat.data[0].kode == "BK-002" &&
        duplikat.data[0].judul == "Algoritma" &&
        duplikat.data[0].penulis == "Sari" &&
        duplikat.data[0].kategori == 1 &&
        duplikat.data[0].tahun == 2023 &&
        duplikat.data[0].stok == 3 &&
        duplikat.data[0].totalDipinjam == 7,
        "Merge sort menjaga keutuhan record");

    // Pengujian data yang sudah terurut
    urutkanJudulMerge(duplikat);
    cek(duplikat.n == 3 &&
        duplikat.data[0].kode == "BK-002" &&
        duplikat.data[1].kode == "BK-003" &&
        duplikat.data[2].kode == "BK-001",
        "Merge sort data sudah terurut");

    bebaskan(duplikat);
    bebaskan(k); bebaskan(s); bebaskan(d);
}