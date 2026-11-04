#include <iostream>
#include "doublylist.h"
using namespace std;

int main() {
    List L;
    CreateList(L);
    infotype x;

    // data diisi langsung di kode
    x.nopol = "D001"; x.warna = "hitam";  x.thnBuat = 90;
    insertLast(L, alokasi(x));

    x.nopol = "D003"; x.warna = "putih";  x.thnBuat = 70;
    insertLast(L, alokasi(x));

    x.nopol = "D004"; x.warna = "kuning"; x.thnBuat = 90;
    insertLast(L, alokasi(x));

    // ===== Soal 3: hapus nomor polisi =====
    cout << "Masukkan Nomor Polisi yang akan dihapus   : ";
    cin >> x.nopol;

    address P = findElm(L, x);
    if (P == Nil) {
        cout << "Data tidak ditemukan." << endl;
    } else {
        address hapus;
        if (P == L.First) {
            deleteFirst(L, hapus);
        } else if (P == L.Last) {
            deleteLast(L, hapus);
        } else {
            deleteAfter(P->prev, hapus);
        }
        cout << "Data dengan nomor polisi " << hapus->info.nopol
             << " berhasil dihapus." << endl;
        dealokasi(hapus);
    }

    cout << endl << "DATA LIST 1" << endl << endl;
    address Q = L.Last;
    while (Q != Nil) {
        cout << "Nomor Polisi   : " << Q->info.nopol << endl;
        cout << "Warna          : " << Q->info.warna << endl;
        cout << "Tahun          : " << Q->info.thnBuat << endl;
        Q = Q->prev;
    }

    return 0;
}