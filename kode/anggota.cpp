// anggota.cpp - Modul Anggota (Mahasiswa B)
#include "sipus.h"
#include <iostream>
#include <iomanip>

// Inisialisasi array dinamis anggota
void inisialisasi(DaftarAnggota& d, int kapasitasAwal) {
    if (kapasitasAwal < 1 || kapasitasAwal > 4) {
        kapasitasAwal = 4;
    }

    d.n = 0;
    d.kapasitas = kapasitasAwal;
    d.data = new Anggota[d.kapasitas];
}

// Membebaskan memori array anggota
void bebaskan(DaftarAnggota& d) {
    delete[] d.data;

    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

// Memperbesar kapasitas array ketika penuh
static void perbesarKapasitas(DaftarAnggota& d) {
    int kapasitasBaru = d.kapasitas * 2;

    if (kapasitasBaru == 0) {
        kapasitasBaru = 1;
    }

    Anggota* dataBaru = new Anggota[kapasitasBaru];

    for (int i = 0; i < d.n; i++) {
        dataBaru[i] = d.data[i];
    }

    delete[] d.data;

    d.data = dataBaru;
    d.kapasitas = kapasitasBaru;
}

// Mencari anggota yang datanya dapat diubah
Anggota* cariAnggota(DaftarAnggota& d, const string& id) {
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].id == id) {
            return &d.data[i];
        }
    }

    return nullptr;
}

// Mencari anggota untuk keperluan baca saja
const Anggota* cariAnggota(const DaftarAnggota& d,
                           const string& id) {
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].id == id) {
            return &d.data[i];
        }
    }

    return nullptr;
}

// Menambahkan anggota baru
bool tambahAnggota(DaftarAnggota& d, const Anggota& a) {
    // Validasi format ID
    if (!formatKodeValid(a.id, "AG-")) {
        return false;
    }

    // Validasi data anggota
    if (a.nama.find_first_not_of(" \t\r\n") == string::npos ||
        a.prodi.find_first_not_of(" \t\r\n") == string::npos ||
        a.sedangPinjam != 0) {
        return false;
    }

    // Menolak ID yang sudah terdaftar
    if (cariAnggota(d, a.id) != nullptr) {
        return false;
    }

    // Memperbesar kapasitas jika array penuh
    if (d.n >= d.kapasitas) {
        perbesarKapasitas(d);
    }

    d.data[d.n] = a;
    d.n++;

    return true;
}

// Mengubah nama dan program studi anggota
bool ubahAnggota(DaftarAnggota& d, const string& id,
                 const Anggota& baru) {
    Anggota* a = cariAnggota(d, id);

    if (a == nullptr) {
        return false;
    }

    if (baru.nama.find_first_not_of(" \t\r\n") == string::npos ||
        baru.prodi.find_first_not_of(" \t\r\n") == string::npos) {
        return false;
    }

    a->nama = baru.nama;
    a->prodi = baru.prodi;

    return true;
}

// Menampilkan seluruh data anggota
void tampilAnggota(const DaftarAnggota& d) {
    if (d.n == 0) {
        cout << "\nBelum ada data anggota.\n";
        return;
    }

    cout << "\n===== DAFTAR ANGGOTA =====\n";
    cout << string(80, '-') << '\n';

    cout << left
         << setw(5)  << "No"
         << setw(12) << "ID"
         << setw(30) << "Nama"
         << setw(20) << "Prodi"
         << setw(13) << "Pinjaman"
         << '\n';

    cout << string(80, '-') << '\n';

    for (int i = 0; i < d.n; i++) {
        const Anggota& a = d.data[i];

        cout << left
             << setw(5)  << i + 1
             << setw(12) << a.id
             << setw(30) << a.nama
             << setw(20) << a.prodi
             << setw(13) << a.sedangPinjam
             << '\n';
    }

    cout << string(80, '-') << '\n';
    cout << "Total anggota: " << d.n << '\n';
}

// Submenu pengelolaan anggota
void menuAnggota(DaftarAnggota& d) {
    string pilihan;

    while (true) {
        cout << "\n===== KELOLA ANGGOTA =====\n"
             << "1. Tambah anggota\n"
             << "2. Ubah anggota\n"
             << "3. Tampilkan anggota\n"
             << "0. Kembali\n"
             << "Pilihan: ";

        if (!getline(cin, pilihan)) {
            return;
        }

        if (pilihan == "1") {
            Anggota a{};

            cout << "ID anggota (AG-xxx): ";
            if (!getline(cin, a.id)) return;

            cout << "Nama  : ";
            if (!getline(cin, a.nama)) return;

            cout << "Prodi : ";
            if (!getline(cin, a.prodi)) return;

            a.sedangPinjam = 0;

            if (tambahAnggota(d, a)) {
                cout << ">> Anggota berhasil ditambahkan.\n";
            } else {
                cout << ">> Gagal. Periksa ID dan data anggota.\n";
            }

        } else if (pilihan == "2") {
            string id;
            Anggota baru{};

            cout << "ID anggota: ";
            if (!getline(cin, id)) return;

            if (cariAnggota(d, id) == nullptr) {
                cout << ">> Anggota tidak ditemukan.\n";
                continue;
            }

            cout << "Nama baru  : ";
            if (!getline(cin, baru.nama)) return;

            cout << "Prodi baru : ";
            if (!getline(cin, baru.prodi)) return;

            if (ubahAnggota(d, id, baru)) {
                cout << ">> Data berhasil diubah.\n";
            } else {
                cout << ">> Data gagal diubah.\n";
            }

        } else if (pilihan == "3") {
            tampilAnggota(d);

        } else if (pilihan == "0") {
            return;

        } else {
            cout << ">> Pilihan tidak valid.\n";
        }
    }
}