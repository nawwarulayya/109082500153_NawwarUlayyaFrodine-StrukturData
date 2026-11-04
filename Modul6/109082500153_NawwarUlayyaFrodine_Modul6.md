# <h1 align="center">Laporan Praktikum Modul 6 - DOUBLY LINKED LIST (BAGIAN PERTAMA) </h1>
<p align="center">Nawwar Ulayya Frodine - 109082500153</p>

## Dasar Teori

### A. Doubly Linked List
Doubly Linked List adalah linked list yang setiap elemennya memiliki dua pointer, yaitu prev yang menunjuk ke elemen sebelumnya dan next yang menunjuk ke elemen sesudahnya. List ini memiliki dua pointer utama, yaitu First yang menunjuk elemen pertama dan Last yang menunjuk elemen terakhir. Berbeda dengan singly linked list, penelusuran pada doubly linked list dapat dilakukan dua arah, yaitu maju maupun mundur. List dikatakan kosong apabila First bernilai Nil.

Operasi dasar pada doubly linked list meliputi penambahan elemen (insert first, insert last, insert after, dan insert before) serta penghapusan elemen (delete first, delete last, delete after, dan delete before). Pada setiap operasi, pointer next dan prev harus diperbarui dengan benar agar hubungan antarelemen tetap terjaga. Selain itu terdapat operasi pencarian (searching), pembaruan (update), dan penampilan data (view) yang prosesnya sama dengan singly linked list, hanya saja akses elemen menjadi lebih mudah karena dapat dilakukan dari depan maupun belakang.

Dalam bahasa C++, struktur ini diimplementasikan menggunakan pointer dan dikelola sebagai Abstract Data Type (ADT). ADT dipisah menjadi file header (.h) yang berisi deklarasi tipe data dan fungsi, file implementasi (.cpp) yang berisi isi fungsi, serta main.cpp sebagai program utama untuk menguji ADT tersebut.


## Guided 

### 1. Doublylist

```C++
#include <iostream>
#include <iomanip>
#include "doublylist.h"
using namespace std;

void CreateList(list &L) { L.first = nullptr; L.last = nullptr; }

address alokasi(const infotype &x) {
    address P = new elmlist;
    P->info = x;
    P->prev = nullptr; P->next = nullptr;
    return P;
}

void dealokasi(address &P) {
    if (P != nullptr) { delete P; P = nullptr; }
}

void insertFirst(list &L, address P) {
    if (!P) return;
    P->prev = nullptr; P->next = L.first;
    if (L.first) L.first->prev = P;
    else L.last = P;
    L.first = P;
}

void insertLast(list &L, address P) {
    if (!P) return;
    P->next = nullptr; P->prev = L.last;
    if (L.last) L.last->next = P;
    else L.first = P;
    L.last = P;
}

// Menyisipkan P tepat setelah R
void insertAfter(list &L, address R, address P) {
    if (!R || !P) return;
    P->prev = R;
    P->next = R->next;
    if (R->next) R->next->prev = P;
    else L.last = P;
    R->next = P;
}

// Menyisipkan P tepat sebelum R
void insertBefore(list &L, address R, address P) {
    if (!R || !P) return;
    P->next = R;
    P->prev = R->prev;
    if (R->prev) R->prev->next = P;
    else L.first = P;
    R->prev = P;
}

void printInfo(const list &L) {
    address P = L.first;
    if (!P) {
        cout << "List kosong.\n";
        return;
    }

    cout << "+--------+------------+--------+\n";
    cout << "|  Kode  |    Nama    | Tahun  |\n";
    cout << "+--------+------------+--------+\n";
    while (P) {
        cout << "| " << left << setw(6) << P->info.kode
             << " | " << setw(10) << P->info.nama
             << " | " << setw(5) << P->info.tahun << " |\n";
        P = P->next;
    }
    cout << "+--------+------------+--------+\n";
}

address findElm(const list &L, const string &kode) {
    address P = L.first;
    while (P) {
        if (P->info.kode == kode) return P;
        P = P->next;
    }
    return nullptr;
}

void deleteFirst(list &L, address &P) {
    if (!L.first) { P = nullptr; return; }
    P= L.first; L.first - P->next;
    if (L.first) L.first->prev = nullptr;
    else L.last = nullptr;
    P->prev = P->next = nullptr;
}

void deleteLast(list &L, address &P) {
    if (!L.last) { P = nullptr; return; }
    P = L.last; L.last = P->prev;
    if (L.last) L.last->next = nullptr;
    else L.first = nullptr;
    P->prev = P->next = nullptr;
}

// Menghapus node tepat setelah prec
void deleteAfter(list &L, address prec, address &P) {
    P = nullptr;
    if (!prec || !prec->next) return;
    P = prec->next; prec->next = P->next;
    if (P->next) P->next->prev = prec;
    else L.last = prec;
    P->prev = P->next = nullptr;
}

// Menghapus node tepat sebelum succ
void deleteBefore(list &L, address succ, address &P) {
    P = nullptr;
    if (!succ || !succ->next) return;
    P = succ->next; succ->next = P->next;
    if (P->prev) P->next->prev = succ;
    else L.last = succ;
    P->prev = P->next = nullptr;
}
```
Penjelasan singkat guided doublylist.cpp:
Implementasi semua operasi doubly linked list. CreateList, alokasi, dan dealokasi membuat list kosong, membuat node baru, dan membebaskan node. Operasi insert terdiri dari insertFirst, insertLast, insertAfter, dan insertBefore, sedangkan operasi delete terdiri dari deleteFirst, deleteLast, deleteAfter, dan deleteBefore. Setiap fungsi memperbarui pointer prev dan next, serta first atau last bila node yang diproses berada di ujung list. printInfo menampilkan data dalam bentuk tabel, dan findElm mencari node berdasarkan kode dengan menelusuri list dari first.

```C++
#ifndef DOUBLYLIST_H
#define DOUBLYLIST_H
#include <string>
using namespace std;

struct barang {
    string kode;
    string nama;
    int tahun;
};

using infotype = barang;
struct elmlist;
using address = elmlist*;
struct elmlist { infotype info; address prev; address next; };
struct list { address first; address last; };

void CreateList(list &L);
address alokasi(const infotype &x);
void dealokasi(address &P);
void insertFirst(list &L, address P);
void insertLast(list &L, address P);
void insertAfter(list &L,address R, address P);
void insertBefore(list &L, address R, address P);
void printInfo(const list &L);
address findElm(const list &L, const string &kode);
void deleteFirst(list &L, address &P);
void deleteLast(list &L, address &P);
void deleteAfter(list &L, address prec, address &P);
void deleteBefore(list &L, address succ, address &P);

#endif
```
Penjelasan singkat doublylist.h:
File header yang berisi struct barang (kode, nama, tahun) sebagai infotype, struct elmlist sebagai node dengan pointer prev dan next, serta struct list dengan pointer first dan last. File ini juga memuat deklarasi semua fungsi yang diimplementasikan di doublylist.cpp. Guard #ifndef mencegah header terbaca dua kali saat compile.

```C++
#include <iostream>
#include "doublylist.h"
using namespace std;

void tampilkanJudul(const string &judul) {
    cout << "\n========================================\n";
    cout << judul << '\n';
    cout << "========================================\n";
}

int main() {
    list L;
    CreateList(L);

    infotype barang1 = {"B001", "Laptop", 2020};
    infotype barang2 = {"B002", "Monitor", 2022};
    infotype barang3 = {"B003", "Keyboard", 2023};
    infotype barang4 = {"B004", "Mouse", 2024};

    address P = nullptr;
    address posisi = nullptr;

    cout << "DEMONSTRASI OPERASI DOUBLY LIINKED LIST\n";
    cout << "Data yang digunakan: B001, B002, B003, dan B004\n";

    tampilkanJudul("[1] INSERT FIRST");
    cout << "Menambahkan B002 di awal list.\n";
    insertFirst(L, alokasi(barang2));
    printInfo(L);

    tampilkanJudul("[2] INSERT LAST");
    cout << "Menambahkan B003 setelah B002.\n";
    posisi = findElm(L, "B002");
    if (posisi != nullptr) {
        insertAfter(L, posisi, alokasi(barang3));
    }
    printInfo(L);

    tampilkanJudul("[3] INSERT AFTER");
    cout << "Menambahkan B003 setelah B002.\n";
    posisi = findElm(L, "B002");
    if (posisi != nullptr) {
        insertAfter(L, posisi, alokasi(barang3));
    }
    printInfo(L);

    tampilkanJudul("[4] INSERT BEFORE");
    cout << "Menambhakan B001 sebelum B002.\n";
    posisi = findElm(L, "B002");
    if (posisi != nullptr) {
        insertBefore(L, posisi, alokasi(barang1));
    }
    printInfo(L);

    tampilkanJudul("[5] FIND ELEMENT");
    cout << "Mencari barang dengan kode B003.\n";
    posisi = findElm(L, "B003");
    if (posisi != nullptr) {
        cout << "Data ditemukan:\n";
        cout << " Kode  : " << posisi->info.kode << '\n';
        cout << " Nama  : " << posisi->info.nama << '\n';
        cout << " Tahun : " << posisi->info.tahun << '\n';
    } else {
        cout << "Data tidak ditemukan.\n";
    }

    tampilkanJudul("[6] DELETE AFTER");
    cout << "Menghapus node setelah B002 (B003).\n";
    posisi = findElm(L, "B002");
    deleteAfter(L, posisi, P);
    if (P != nullptr) {
        cout << "Node yang dihapus: " << P->info.kode << '\n';
        dealokasi(P);
    } else {
        cout << "Tidak ada node yang dapat dihapus.\n";
    }
    printInfo(L);

    tampilkanJudul("[7] DELETE BEFORE");
    cout << "Menghapus node sebelum B004 (B002).\n";
    posisi = findElm(L, "B004");
    deleteBefore(L, posisi, P);
    if (P != nullptr) {
        cout << "Node yang dihapus: " << P->info.kode << '\n';
        dealokasi(P);
    } else {
        cout << "Tidak ada node yang dapat dihapus.\n";
    }
    printInfo(L);

    tampilkanJudul("[8] DELETE FIRST");
    cout << "Menghapus node pertama.\n";
    deleteFirst(L, P);
    if (P != nullptr) {
        cout << "Node yang dihapus: " << P->info.kode << '\n';
        dealokasi(P);
    } else {
        cout << "List kosong, tidak ada node yang dapat dihapus.\n";
    }
    printInfo(L);

    tampilkanJudul("SELESAI");
    cout << "Kondisi list: "
         << (L.first == nullptr && L.last == nullptr ? "kosong.\n" : "masih berisi data.\n");

    return 0;
}
```
Penjelasan singkat main.cpp:
Program utama yang mendemonstrasikan operasi secara berurutan, mulai dari insert first, insert last, insert after, insert before, pencarian, delete after, delete before, sampai delete first. Setiap tahap diberi judul oleh fungsi tampilkanJudul, lalu isi list ditampilkan dengan printInfo supaya perubahannya terlihat. Di akhir, program memeriksa apakah list sudah kosong.


## Unguided 

### 1. Buatlah ADT Doubly Linked list sebagai berikut di dalam file “Doublylist.h”. Buatlah implementasi ADT Doubly Linked list pada file “Doublylist.cpp” dan coba hasil implementasi ADT pada file “main.cpp”.

```C++
#ifndef DOUBLYLIST_H
#define DOUBLYLIST_H

#include <string>
using namespace std;

#define Nil nullptr

struct kendaraan {
    string nopol;
    string warna;
    int thnBuat;
};

typedef kendaraan infotype;
typedef struct ElmList *address;

struct ElmList {
    infotype info;
    address next;
    address prev;
};

struct List {
    address First;
    address Last;
};

void CreateList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);
void printInfo(List L);
void insertLast(List &L, address P);

#endif
```
Penjelasan singkat 1.doublylist.h:
File header ini berisi definisi struktur data untuk doubly linked list. Struct kendaraan menyimpan data nomor polisi, warna, dan tahun buat sebagai infotype. Struct ElmList adalah elemen list yang punya pointer next dan prev, sedangkan struct List punya pointer First dan Last yang menunjuk elemen pertama dan terakhir. File ini juga mendeklarasikan fungsi CreateList, alokasi, dealokasi, printInfo, dan insertLast. Guard #ifndef mencegah header terbaca dua kali saat compile.

```C++
#include <iostream>
#include "doublylist.h"
using namespace std;

void CreateList(List &L) {
    L.First = Nil;
    L.Last = Nil;
}

address alokasi(infotype x) {
    address P = new ElmList;
    P->info = x;
    P->next = Nil;
    P->prev = Nil;
    return P;
}

void dealokasi(address &P) {
    delete P;
    P = Nil;
}

void insertLast(List &L, address P) {
    if (L.First == Nil) {
        L.First = P;
        L.Last = P;
    } else {
        P->prev = L.Last;
        L.Last->next = P;
        L.Last = P;
    }
}

void printInfo(List L) {
    address P = L.Last;
    while (P != Nil) {
        cout << "no polisi : " << P->info.nopol << endl;
        cout << "warna     : " << P->info.warna << endl;
        cout << "tahun     : " << P->info.thnBuat << endl;
        P = P->prev;
    }
}
```
Penjelasan singkat 1.doublylist.cpp: 
File ini berisi implementasi dari kelima fungsi yang dideklarasikan di header. CreateList membuat list kosong dengan mengisi First dan Last dengan Nil. alokasi membuat elemen baru dan mengisinya dengan data, sedangkan dealokasi membebaskan memori elemen. insertLast menambah elemen di akhir list, dengan menangani list kosong lebih dulu, lalu menyambungkan pointer prev dan next dan memindahkan Last. printInfo menampilkan data dari elemen terakhir ke pertama sesuai contoh output pada modul.

```C++
#include <iostream>
#include "doublylist.h"
using namespace std;

int main() {
    List L;
    CreateList(L);
    infotype x;

    for (int i = 0; i < 4; i++) {
        cout << "masukkan nomor polisi: ";
        cin >> x.nopol;
        cout << "masukkan warna kendaraan: ";
        cin >> x.warna;
        cout << ":masukkan tahun kendaraan: ";
        cin >> x.thnBuat;
        
        bool kembar = false;
        address Q = L.First;
        while (Q != Nil) {
            if (Q->info.nopol == x.nopol) kembar = true;
            Q = Q->next;
        }

        if (kembar) {
            cout << "nomor polisi sudah terdaftar" << endl << endl;
        } else {
            insertLast(L, alokasi(x));
            cout << endl;
        }
    }

    cout << "DATA LIST 1" << endl << endl;
    printInfo(L);
    return 0;
}
```
Penjelasan singkat 1.main.cpp:
File ini adalah program utama untuk menguji ADT. Program membuat list kosong, lalu menerima input empat data kendaraan (nomor polisi, warna, dan tahun). Setiap nomor polisi dicek lebih dulu dengan menelusuri list. Jika sudah ada, program menampilkan “nomor polisi sudah terdaftar” dan data tidak dimasukkan, tetapi jika belum ada, data dialokasikan dan ditambahkan dengan insertLast. Setelah semua input selesai, seluruh isi list ditampilkan dengan printInfo.

### Output Unguided 1 :

##### Output
![Screenshot Output Unguided 1](https://github.com/nawwarulayya/109082500153_NawwarUlayyaFrodine-StrukturData/blob/main/Modul6/UNGUIDED/doublylist/Output1.png)


### 2. Carilah elemen dengan nomor polisi D001 dengan membuat fungsi baru. fungsi findElm( L : List, x : infotype ) : address

```C++
#ifndef DOUBLYLIST_H
#define DOUBLYLIST_H

#include <string>
using namespace std;

#define Nil nullptr

struct kendaraan {
    string nopol;
    string warna;
    int thnBuat;
};

typedef kendaraan infotype;
typedef struct ElmList *address;

struct ElmList {
    infotype info;
    address next;
    address prev;
};

struct List {
    address First;
    address Last;
};

void CreateList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);
void printInfo(List L);
void insertLast(List &L, address P);

address findElm(List L, infotype x);

#endif
```
Penjelasan singkat 2.doublylist.h:
File header ini masih berisi struktur data yang sama dengan soal 1, yaitu struct kendaraan sebagai infotype, struct ElmList dengan pointer next dan prev, serta struct List dengan pointer First dan Last. Tambahan di soal 2 adalah deklarasi fungsi baru findElm(List L, infotype x) yang mengembalikan address. Fungsi ini dipakai untuk mencari elemen berdasarkan nomor polisi.

```C++
#include <iostream>
#include "doublylist.h"
using namespace std;

void CreateList(List &L) {
    L.First = Nil;
    L.Last = Nil;
}

address alokasi(infotype x) {
    address P = new ElmList;
    P->info = x;
    P->next = Nil;
    P->prev = Nil;
    return P;
}

void dealokasi(address &P) {
    delete P;
    P = Nil;
}

void insertLast(List &L, address P) {
    if (L.First == Nil) {
        L.First = P;
        L.Last = P;
    } else {
        P->prev = L.Last;
        L.Last->next = P;
        L.Last = P;
    }
}

void printInfo(List L) {
    address P = L.Last;
    while (P != Nil) {
        cout << "no polisi : " << P->info.nopol << endl;
        cout << "warna     : " << P->info.warna << endl;
        cout << "tahun     : " << P->info.thnBuat << endl;
        P = P->prev;
    }
}

address findElm(List L, infotype x) {
    address P = L.First;
    while (P != Nil) {
        if (P->info.nopol == x.nopol) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}
```
Penjelasan singkat 2.doublylist.cpp: 
File ini berisi implementasi fungsi dari soal 1 (CreateList, alokasi, dealokasi, insertLast, dan printInfo) ditambah implementasi findElm. Fungsi findElm menelusuri list mulai dari First melalui pointer next dan membandingkan nopol tiap elemen dengan nomor polisi yang dicari. Jika cocok, fungsi langsung mengembalikan alamat elemen tersebut. Jika sampai akhir list tidak ada yang cocok, fungsi mengembalikan Nil.

```C++
#include <iostream>
#include "doublylist.h"
using namespace std;

int main() {
    List L;
    CreateList(L);
    infotype x;

    x.nopol = "D001"; x.warna = "hitam";  x.thnBuat = 90;
    insertLast(L, alokasi(x));

    x.nopol = "D003"; x.warna = "putih";  x.thnBuat = 70;
    insertLast(L, alokasi(x));

    x.nopol = "D004"; x.warna = "kuning"; x.thnBuat = 90;
    insertLast(L, alokasi(x));

    cout << "Masukkan Nomor Polisi yang dicari   : ";
    cin >> x.nopol;

    address P = findElm(L, x);
    if (P != Nil) {
        cout << endl;
        cout << "Nomor Polisi  : " << P->info.nopol << endl;
        cout << "Warna         : " << P->info.warna << endl;
        cout << "Tahun         : " << P->info.thnBuat << endl;
    } else {
        cout << "Data tidak ditemukan." << endl;
    }

    return 0;
}
```
Penjelasan singkat 2.main.cpp:
Program utama membuat list kosong lalu mengisinya langsung di kode dengan tiga data kendaraan (D001, D003, dan D004) menggunakan alokasi dan insertLast. Program kemudian meminta pengguna mengetik nomor polisi yang dicari dan memanggil findElm. Jika hasilnya bukan Nil, program menampilkan nomor polisi, warna, dan tahun dari elemen yang ditemukan.

### Output Unguided 2 :

##### Output
![Screenshot Output Unguided 2](https://github.com/nawwarulayya/109082500153_NawwarUlayyaFrodine-StrukturData/blob/main/Modul6/UNGUIDED/doublylist/Output2.png)


### 3. Hapus elemen dengan nomor polisi D003 dengan procedure delete.

```C++
#ifndef DOUBLYLIST_H
#define DOUBLYLIST_H

#include <string>
using namespace std;

#define Nil nullptr

struct kendaraan {
    string nopol;
    string warna;
    int thnBuat;
};

typedef kendaraan infotype;
typedef struct ElmList *address;

struct ElmList {
    infotype info;
    address next;
    address prev;
};

struct List {
    address First;
    address Last;
};

void CreateList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);
void printInfo(List L);
void insertLast(List &L, address P);

address findElm(List L, infotype x);

void deleteFirst(List &L, address &P);
void deleteLast(List &L, address &P);
void deleteAfter(address Prec, address &P);

#endif
```
Penjelasan singkat 3.doublylist.h:
File header ini berisi struktur data yang sama dengan soal 1 dan 2, yaitu struct kendaraan sebagai infotype, struct ElmList dengan pointer next dan prev, serta struct List dengan pointer First dan Last. Deklarasi fungsi dari soal sebelumnya (CreateList, alokasi, dealokasi, printInfo, insertLast, dan findElm) tetap ada. Tambahan di soal 3 adalah tiga prosedur penghapusan, yaitu deleteFirst, deleteLast, dan deleteAfter.

```C++
#include <iostream>
#include "doublylist.h"
using namespace std;

void CreateList(List &L) {
    L.First = Nil;
    L.Last = Nil;
}

address alokasi(infotype x) {
    address P = new ElmList;
    P->info = x;
    P->next = Nil;
    P->prev = Nil;
    return P;
}

void dealokasi(address &P) {
    delete P;
    P = Nil;
}

void insertLast(List &L, address P) {
    if (L.First == Nil) {
        L.First = P;
        L.Last = P;
    } else {
        P->prev = L.Last;
        L.Last->next = P;
        L.Last = P;
    }
}

void printInfo(List L) {
    address P = L.Last;
    while (P != Nil) {
        cout << "no polisi : " << P->info.nopol << endl;
        cout << "warna     : " << P->info.warna << endl;
        cout << "tahun     : " << P->info.thnBuat << endl;
        P = P->prev;
    }
}

address findElm(List L, infotype x) {
    address P = L.First;
    while (P != Nil) {
        if (P->info.nopol == x.nopol) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

void deleteFirst(List &L, address &P) {
    P = L.First;
    if (P == Nil) return;
    if (L.First == L.Last) {
        L.First = Nil;
        L.Last = Nil;
    } else {
        L.First = P->next;
        L.First->prev = Nil;
        P->next = Nil;
    }
}

void deleteLast(List &L, address &P) {
    P = L.Last;
    if (P == Nil) return;
    if (L.First == L.Last) {
        L.First = Nil;
        L.Last = Nil;
    } else {
        L.Last = P->prev;
        L.Last->next = Nil;
        P->prev = Nil;
    }
}

void deleteAfter(address Prec, address &P) {
    P = Prec->next;
    Prec->next = P->next;
    P->next->prev = Prec;
    P->prev = Nil;
    P->next = Nil;
}
```
Penjelasan singkat 3.doublylist.cpp: 
File ini berisi implementasi semua fungsi dari soal sebelumnya ditambah ketiga prosedur delete. deleteFirst melepas elemen pertama dengan memindahkan First ke elemen berikutnya, sedangkan deleteLast melepas elemen terakhir dengan memindahkan Last ke elemen sebelumnya. Keduanya juga menangani kasus list yang hanya berisi satu elemen, sehingga First dan Last menjadi Nil. deleteAfter melepas elemen tepat setelah Prec dengan menyambungkan next milik Prec ke elemen berikutnya dan prev elemen tersebut kembali ke Prec. Ketiganya menyimpan elemen yang dilepas di parameter P dan memutus pointer next dan prev-nya, sehingga elemen bisa dibebaskan dengan dealokasi.

```C++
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
```
Penjelasan singkat 3.main.cpp:
Program utama mengisi list langsung di kode dengan tiga data kendaraan (D001, D003, dan D004), lalu meminta nomor polisi yang akan dihapus. Elemen dicari dengan findElm, dan jika tidak ditemukan program menampilkan “Data tidak ditemukan.” Jika ditemukan, prosedur delete dipilih sesuai posisinya: deleteFirst jika elemen berada di awal, deleteLast jika di akhir, dan deleteAfter jika di tengah. Setelah itu program menampilkan pesan berhasil dihapus, membebaskan elemen dengan dealokasi, lalu menampilkan sisa data dari elemen terakhir ke pertama.

### Output Unguided 3 :

##### Output
![Screenshot Output Unguided 3](https://github.com/nawwarulayya/109082500153_NawwarUlayyaFrodine-StrukturData/blob/main/Modul6/UNGUIDED/doublylist/Output3.png)


## Kesimpulan
Doubly linked list adalah linked list yang setiap elemennya memiliki dua pointer, yaitu prev dan next, sehingga elemen dapat ditelusuri maju maupun mundur. Pada Guided, seluruh operasi dasar dipraktikkan, yaitu insert dan delete di awal, di akhir, serta sebelum dan sesudah elemen tertentu. Pada Unguided, konsep yang sama diterapkan pada data kendaraan, mulai dari membuat ADT dan menambah elemen dengan insertLast, mencari elemen dengan findElm, sampai menghapus elemen dengan deleteFirst, deleteLast, dan deleteAfter.

Dari praktikum ini dapat disimpulkan bahwa setiap operasi insert dan delete harus memperbarui pointer next dan prev, serta first atau last bila elemen yang diproses berada di ujung list. Kasus khusus seperti list kosong dan list dengan satu elemen juga harus ditangani agar tidak terjadi kesalahan akses pointer. Pencarian dilakukan dengan menelusuri elemen satu per satu mulai dari first, dan hasilnya dipakai untuk menentukan prosedur delete yang sesuai dengan posisi elemen. Pemisahan program menjadi file header (.h), implementasi (.cpp), dan program utama (main.cpp) membuat kode lebih rapi, mudah diuji, dan dapat dipakai ulang.


## Referensi
[1] Modul 6: Doubly Linked List (Bagian Pertama). Praktikum Struktur Data. Fakultas Informatika, Telkom University.
