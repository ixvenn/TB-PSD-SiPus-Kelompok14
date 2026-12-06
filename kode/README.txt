## SiPus - Sistem Peminjaman Perpustakaan Mini
Nomor Kelompok : 14
Anggota 1      : Putu Dodik Putra Wijaya (260530911025)
Anggota 2      : Fabian Tirta Architama (260530911093)
Kelas          : Pemrograman dan Struktur Data (B)
Repositori Git : https://github.com/ixvenn/TB-PSD-SiPus-Kelompok14.git

### Pembagian Peran
- Anggota 1 sebagai Mahasiswa A (Modul Data): Kelola Buku (F1), Pencarian Buku & Binary Search Rekursif (F5), Pengurutan Manual (F6), Memori Dinamis DaftarBuku
- Anggota 2 sebagai Mahasiswa B (Modul Transaksi & Laporan): Kelola Anggota (F2), Peminjaman (F3), Pengembalian (F4), Laporan 2D (F7), Rekursi Denda & Riwayat (F8), Memori Dinamis DaftarAnggota & DaftarTransaksi

### Persyaratan
- Kompilator GCC/MinGW dengan dukungan C++17.
- Jalankan perintah berikut dari folder kode.

### Kompilasi Program
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp buku.cpp anggota.cpp transaksi.cpp -o sipus.exe

### Menjalankan Program (PowerShell)
.\sipus.exe

### Kompilasi dan Pengujian Fungsional
g++ -std=c++17 -Wall -Wextra -pedantic uji.cpp buku.cpp anggota.cpp transaksi.cpp -o uji.exe
.\uji.exe

### Pengujian Memori (Linux/WSL)
g++ -std=c++17 -Wall -g -fsanitize=address -fno-omit-frame-pointer uji.cpp buku.cpp anggota.cpp transaksi.cpp -o uji_asan
ASAN_OPTIONS=detect_leaks=1 ./uji_asan
g++ -std=c++17 -Wall -g -fsanitize=address -fno-omit-frame-pointer main.cpp buku.cpp anggota.cpp transaksi.cpp -o sipus_asan
ASAN_OPTIONS=detect_leaks=1 ./sipus_asan
Jalankan seluruh menu F1-F8 sebelum keluar dari program utama.

### Fitur Tambahan
Merge sort rekursif berdasarkan judul buku, dengan perbandingan jumlah operasi perbandingan terhadap selection sort melalui menu Urutkan Buku.

### Catatan
Data disimpan dalam memori selama program berjalan. Data tidak dipertahankan setelah program ditutup.
