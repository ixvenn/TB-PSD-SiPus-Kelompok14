// uji.cpp - Pengujian awal SiPus (F1, F2, F5, F6)
#include "sipus.h"
#include <iostream>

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

int main() {
    ujiModulBuku();
    ujiModulAnggota();
    ujiPeminjaman();
    cout << "\n===== HASIL PENGUJIAN =====\n"
         << "Lulus : " << lulus << '\n'
         << "Gagal : " << gagal << '\n'
         << "Total : " << lulus + gagal << '\n';
    return gagal == 0 ? 0 : 1;
}
