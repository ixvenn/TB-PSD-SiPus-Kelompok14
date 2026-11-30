// main sementara M2: hanya menu buku (menu lain menyusul)
#include <iostream>
#include "sipus.h"
using namespace std;
int main() {
    DaftarBuku buku; DaftarTransaksi tr;
    inisialisasi(buku, 4);
    tr.data = new Transaksi[4]; tr.n = 0; tr.kapasitas = 4;
    menuBuku(buku, tr);
    bebaskan(buku); delete[] tr.data;
    return 0;
}