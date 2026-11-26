# <h1 align="center">Laporan Praktikum Modul 8 - QUEUE </h1>
<p align="center">Nawwar Ulayya Frodine - 109082500153</p>

## Dasar Teori

### A. Queue
Queue atau antrean merupakan struktur data linear yang menggunakan prinsip FIFO (First In First Out), yaitu elemen yang pertama dimasukkan akan menjadi elemen pertama yang dikeluarkan. Proses penambahan elemen pada queue disebut enqueue, sedangkan proses penghapusan elemen disebut dequeue. Queue memiliki dua penunjuk utama, yaitu head yang menunjukkan elemen paling depan dan tail yang menunjukkan elemen paling belakang. Struktur data queue dapat diimplementasikan menggunakan array maupun linked list. Queue banyak digunakan dalam sistem antrean layanan, penjadwalan proses, serta pengelolaan data yang harus diproses berdasarkan urutan kedatangan.

### B. Queue Linked List
Queue linked list merupakan implementasi struktur data queue menggunakan linked list, yaitu kumpulan elemen yang saling terhubung melalui pointer. Setiap elemen terdiri dari bagian info yang menyimpan data dan next yang menunjuk ke elemen berikutnya. Queue linked list memiliki pointer head sebagai penunjuk elemen pertama dan tail sebagai penunjuk elemen terakhir. Penambahan elemen dilakukan melalui tail, sedangkan penghapusan dilakukan melalui head. Penggunaan linked list memungkinkan queue memiliki ukuran yang dinamis karena alokasi memori dilakukan sesuai kebutuhan selama memori masih tersedia.

### C. Queue Array
Queue array merupakan implementasi queue menggunakan array sebagai tempat penyimpanan elemen. Dalam implementasi ini, posisi elemen ditentukan berdasarkan indeks array yang ditunjuk oleh head dan tail. Queue array memiliki kapasitas maksimum yang ditentukan sejak awal sehingga jumlah elemen yang dapat disimpan terbatas. Queue array dapat dikembangkan menggunakan beberapa alternatif, yaitu head diam dan tail bergerak, head bergerak dan tail bergerak, serta head dan tail berputar atau circular queue. Setiap alternatif memiliki cara kerja dan efisiensi yang berbeda dalam proses penambahan maupun penghapusan elemen.


## Guided 

### 1. Queue

```C++
#include "queue.h"

boolean isEmpty(queue Q) {
    return (Q.head == Nil);
}

void CreateQueue(queue &Q) {
    Q.head = Nil;
    Q.tail = Nil;
}

address alokasi(infotype X) {
    address P = new (nothrow) elmQ;
    if (P != Nil) {
        P->info = X;
        P->next = Nil;
    }
    return P;
}

void dealokasi(address P) {
    delete P;
}

address findElm(queue Q, infotype X) {
    address P = Q.head;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

boolean fFindElm(queue Q, address P) {
    address R = Q.head;
    while (R != Nil) {
        if (R == P) {
            return true;
        }
        R = R->next;
    }
    return false;
}

void insert(queue &Q, address P) { //enqueue
    if (isEmpty(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        (Q.tail)->next = P;
        Q.tail = P;
    }
}

void deleteQueue(queue &Q, address &P) { //dequeue
    P = Q.head;
    if (Q.head == Q.tail) {
        Q.head = Nil;
        Q.tail = Nil;
    } else {
        Q.head = P->next;
    }
    P->next = Nil;
}

void printInfo(queue Q) {
    if (isEmpty(Q)) {
        cout << "Queue kosong" << endl;
    } else {
        address P = Q.head;
        while (P != Nil) {
            cout << P->info << " ";
            P = P->next;
        }
        cout << endl;
    }
}

int nbList(queue Q) {
    int jumlah = 0;
    address P = Q.head;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void delAll(queue &Q) {
    address P;
    while (!isEmpty(Q)) {
        deleteQueue(Q, P);
        dealokasi(P);
    }
}
```
Penjelasan singkat guided queue.cpp:
File ini berisi implementasi operasi Queue linked list, seperti membuat antrean, menambah dan menghapus elemen, mencari data, menghitung jumlah elemen, serta menghapus seluruh antrean.

```C++
#ifndef QUEUE_H_INCLUDE
#define QUEUE_H_INCLUDE

#include <iostream>
using namespace std;

#define Nil NULL

typedef bool boolean;
typedef int infotype;
typedef struct elmQ *address;

struct elmQ{
   infotype info;
   address next;
};

struct queue {
   address head, tail;
};

boolean isEmpty(queue Q);
void CreateQueue(queue &Q);
address alokasi(infotype X);
void dealokasi(address P);
address findElm(queue Q, infotype X);
boolean fFindElm(queue Q, address P);
void insert(queue &Q, address P);
void deleteQueue(queue &Q, address &P);
void printInfo(queue Q);
int nbList(queue Q);
void delAll(queue &Q);

#endif
```
Penjelasan singkat queue.h:
File ini berisi deklarasi struktur data Queue, tipe data, pointer, serta prototipe fungsi yang digunakan dalam program.

```C++
#include <iostream>
#include "queue-array.h"
using namespace std;

int main() {
    queue Q;
    address P; 

    CreateQueue(Q);
    cout << "isEmpty : " << isEmpty(Q) << endl;
    printInfo(Q);

    insert(Q, alokasi(5));
    insert(Q, alokasi(2));
    insert(Q, alokasi(7));
    cout << "Setelah insert 5, 2, 7" << endl;
    printInfo(Q);
    cout << "nbList  : " << nbList(Q) << endl;

    P = findElm(Q, 2);
    if (P != Nil) {
        cout << "findElm(2) ketemu, info = " << P->info << endl;
        cout << "fFindElm : " << fFindElm(Q, P) << endl;
    }
    if (findElm(Q, 9) == Nil) {
        cout << "findElm(9) tidak ketemu" << endl;
    }

    deleteQueue(Q, P);
    cout << "Setelah delete, elemen yang keluar = " << P->info << endl;
    dealokasi(P);
    printInfo(Q);

    delAll(Q);
    cout << "Setelah delAll" << endl;
    printInfo(Q);
    cout << "isEmpty : " << isEmpty(Q) << endl;

    return 0;
}
```
Penjelasan singkat main.cpp:
File ini merupakan program utama untuk menguji operasi Queue, mulai dari membuat antrean, memasukkan data, mencari elemen, menghapus elemen, hingga mengosongkan antrean.


### 2. Array

```C++
#include "queue-array.h"
#include <iostream>

using namespace std;

// NOTE : 
// Implementasi 1 = head diam, tail bergerak (Queue Linear Statis, kerana head nya tetap diam)
// Implementasi 2 = head bergerak, tail bergerak (Queue Linear Dinamis, karena head & tail nya sama-sama bergerak)
// Implementasi 3 = head dan tail berputar (Queue Circular, karena jika udh mentok tapi masih ada space, diputar sehingga tail bisa ada didepan head)

bool isEmpty(queue Q){
    if(Q.head == -1 && Q.tail == -1){
        return true;
    } else {
        return false;
    }
}

//isFull implmenetasi 1
bool isFull(queue Q){
    if(Q.tail == MAKSIMAL - 1){
        return true;
    } else {
        return false;
    }
}

// //isFull implementasi 2
// bool isFull(queue Q){
//     if(Q.head == 0 && Q.tail == MAKSIMAL - 1){
//         return true;
//     } else {
//         return false;
//     }
// }

// //isFull implementasi 3
// bool isFull(queue Q){
//     if((Q.tail + 1) % MAKSIMAL == Q.head){
//         return true;
//     } else {
//         return false;
//     }
// }

void CreateQueue(queue &Q){ //terbentuk queue dengan head = -1 dan tail = -1 
    Q.head = -1;
    Q.tail = -1;
}
 

//enqueue implementasi 1
void enQueue(queue &Q, string nama){
    if(isFull(Q) == true){
        cout << "Queue sudah penuh!" << endl;
    } else {
        if(isEmpty(Q) == true){
            Q.head = Q.tail = 0;
        } else {
            Q.tail++;
        }
        Q.nama[Q.tail] = nama;
        cout << "nama " << nama << " berhasil ditambahkan kedalam queue!" << endl;
    }
}

// //enQueue implementasi 2
// void enQueue(queue &Q, string nama){
//     if(isFull(Q) == true){
//         cout << "Queue sudah penuh!" << endl;
//     } else {
//         if(isEmpty(Q) == true){
//             Q.head = Q.tail = 0;
//         } else {
//             if(Q.tail == MAKSIMAL - 1){ // penuh semu, geser elemen ke kiri
//                 int selisih = Q.head;
//                 for(int i = Q.head; i <= Q.tail; i++){
//                     Q.nama[i - selisih] = Q.nama[i];
//                 }
//                 Q.tail = Q.tail - selisih;
//                 Q.head = 0;
//             }
//             Q.tail++;
//         }
//         Q.nama[Q.tail] = nama;
//         cout << "nama " << nama << " berhasil ditambahkan kedalam queue!" << endl;
//     }
// }

// //enQueue implementasi 3
// void enQueue(queue &Q, string nama){
//     if(isFull(Q) == true){
//         cout << "Queue sudah penuh!" << endl;
//     } else {
//         if(isEmpty(Q) == true){
//             Q.head = Q.tail = 0;
//         } else {
//             Q.tail = (Q.tail + 1) % MAKSIMAL; // bergerak melingkar
//         }
//         Q.nama[Q.tail] = nama;
//         cout << "nama " << nama << " berhasil ditambahkan kedalam queue!" << endl;
//     }
// }

//dequeue implementasi 1
void deQueue(queue &Q){
    if(isEmpty(Q) == true){
        cout << "Queue kosong!" << endl;
    } else {
        cout << "Mengahapus data " << Q.nama[Q.head] << "..." << endl;
        for(int i = 0; i < Q.tail; i++){
            Q.nama[i] =  Q.nama[i+1];
        }
        Q.tail--;
        if(Q.tail < 0){ //kalo semua isi queue nya udh dikeluarin, set head & tail ke -1
            Q.head = -1;
            Q.tail = -1;
        }
    }
}

// //dequeue implementasi 2
// void deQueue(queue &Q){
//     if(isEmpty(Q) == true){
//         cout << "Queue kosong!" << endl;
//     } else {
//         cout << "Mengahapus data " << Q.nama[Q.head] << "..." << endl;
//         Q.head++;
//         if(Q.head > Q.tail){ //kalo elemennya udh abis (head akan lebih 1 dari tail), maka reset ulang head & tail ke -1
//             Q.head = -1;
//             Q.tail = -1;
//         }
//     }
// }

// //deQueue implementasi 3
// void deQueue(queue &Q){
//     if(isEmpty(Q) == true){
//         cout << "Queue kosong!" << endl;
//     } else {
//         cout << "Mengahapus data " << Q.nama[Q.head] << "..." << endl;
//         if(Q.head == Q.tail){ //kalo elemennya tinggal 1, langsungkan saja head & tail nya reset ke -1
//             Q.head = -1;
//             Q.tail = -1;
//         } else {
//             Q.head = (Q.head + 1) % MAKSIMAL; // bergerak melingkar
//         }
//     }
// }

//viewQueue implementasi 1 & 2
void viewQueue(queue Q){
    if(isEmpty(Q) == true){
        cout << "Queue kosong!" << endl;
    } else {
        for(int i = Q.head; i <= Q.tail; i++){
            cout << i -  Q.head + 1 << ". " << Q.nama[i] << endl;
        }
    }
    cout << endl;
}

// //viewQueue implementasi 3
// void viewQueue(queue Q){
//     if(isEmpty(Q) == true){
//         cout << "Queue kosong!" << endl;
//     } else {
//         int i = Q.head;
//         int count = 1;
//         while(true){
//             cout << count << ". " << Q.nama[i] << endl;
//             if(i == Q.tail){
//                 break;
//             }
//             i = (i + 1) % MAKSIMAL;
//             count++;
//         }   
//     }
// }
```
Penjelasan singkat guided array.cpp:
File ini berisi implementasi operasi Queue berbasis array untuk data nama (string). Ketiga alternatif ada dalam satu file: Implementasi 1 (head diam, tail bergerak) yang aktif, sedangkan Implementasi 2 (head dan tail bergerak) dan 3 (head dan tail berputar) berupa komentar. Fungsi CreateQueue membuat antrean kosong (head dan tail bernilai -1), isEmpty dan isFull mengecek kondisi kosong dan penuh, enQueue menambah nama di belakang antrean, deQueue menghapus nama di depan antrean, dan viewQueue menampilkan isi antrean. Perbedaan ketiga implementasi ada di isFull, enQueue, deQueue, dan viewQueue, yaitu pada cara head dan tail bergerak: digeser, maju biasa, atau berputar dengan modulo.

```C++
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

const int MAKSIMAL = 5;

struct queue {
    string nama[MAKSIMAL];
    int head;
    int tail;
};

bool isFull(queue Q);
bool isEmpty(queue Q);
void CreateQueue(queue &Q);
void enQueue(queue &Q, string nama);
void deQueue(queue &Q);
void viewQueue(queue Q);

#endif
```
Penjelasan singkat array.h:
File header yang berisi konstanta MAKSIMAL = 5, struct queue (array nama, head, dan tail), serta prototype enam fungsi Queue. Baris #ifndef, #define, dan #endif mencegah header ter-include berulang.

```C++
#include "queue-array.h"
#include <iostream>

using namespace std;

int main(){
    queue Q;

    CreateQueue(Q);
    enQueue(Q, "Dimas");
    enQueue(Q, "Arvin");
    enQueue(Q, "Rizal");
    enQueue(Q, "Hafizh");
    enQueue(Q, "Fathur");
    enQueue(Q, "Daffa");
    cout << endl;

    cout << "--- Isi Queue Setelah enQueue ---" << endl;
    viewQueue(Q);
    cout << endl;

    deQueue(Q);
    deQueue(Q);
    deQueue(Q);
    deQueue(Q);
    // deQueue(Q);
    // deQueue(Q);
    cout << endl;

    cout << "--- Isi Queue Setelah deQueue ---" << endl;
    viewQueue(Q);

    return 0;
}
```
Penjelasan singkat main.cpp:
Program utama membuat antrean kosong lalu menambahkan enam nama. Karena kapasitas hanya 5, nama keenam (Daffa) ditolak dengan pesan "Queue sudah penuh!". Setelah itu deQueue dipanggil empat kali sehingga empat nama pertama keluar sesuai urutan masuk (FIFO), dan viewQueue menampilkan Fathur yang tersisa.


## Unguided 

### 1. Buatlah ADT Queue menggunakan ARRAY sebagai berikut di dalam file “queue.h”. Buatlah implementasi ADT Queue pada file “queue.cpp” dengan menerapkan mekanisme queue Alternatif 1 (head diam, tail bergerak).

```C++
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

typedef int infotype;

const int MAX_QUEUE = 5;

struct Queue {
    infotype info[MAX_QUEUE];
    int head, tail;
};

void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif
```
Penjelasan singkat 1.queue.h:
File ini adalah header yang berisi deklarasi ADT Queue. infotype didefinisikan sebagai int, dan MAX_QUEUE = 5 adalah kapasitas maksimum antrean. Struct Queue terdiri dari array info berukuran 5 untuk menyimpan elemen, serta head (indeks elemen terdepan) dan tail (indeks elemen terakhir). Di bawahnya terdapat prototype enam operasi: createQueue, isEmptyQueue, isFullQueue, enqueue, dequeue, dan printInfo. Baris #ifndef, #define, dan #endif mencegah file ter-include lebih dari sekali. Header <iomanip> dan <string> ditambahkan untuk merapikan tampilan output memakai setw dan to_string.

```C++
#include <iostream>
#include "queue.h"
using namespace std;

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return Q.head == -1 && Q.tail == -1;
}

bool isFullQueue(Queue Q) {
    return Q.tail == MAX_QUEUE - 1;
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "Queue penuh!" << endl;
    } else {
        if (isEmptyQueue(Q)) {

            Q.head = 0;
            Q.tail = 0;
        } else {
            Q.tail++;
        }
        Q.info[Q.tail] = x;
    }
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "Queue kosong!" << endl;
        return -1;
    }
    infotype x = Q.info[Q.head];
    if (Q.head == Q.tail) {
        createQueue(Q);
    } else {
        for (int i = Q.head; i < Q.tail; i++) {
            Q.info[i] = Q.info[i + 1];
        }
        Q.tail--;
    }
    return x;
}

void printInfo(Queue Q) {
    cout << left << setw(10) << (to_string(Q.head) + " - " + to_string(Q.tail)) << "| ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue";
    } else {
        for (int i = Q.head; i <= Q.tail; i++) {
            cout << Q.info[i] << " ";
        }
    }
    cout << endl;
}
```
Penjelasan singkat 1.queue.cpp: 
File ini mengimplementasikan Queue dengan posisi head tetap di indeks 0 dan tail bergerak. Proses dequeue mengharuskan seluruh elemen digeser ke kiri agar head tetap berada di indeks 0.

```C++
#include <iostream>
#include "queue.h"
using namespace std;

int main() {
    cout << "Hello World" << endl;
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << left << setw(10) << " H - T" << "| Queue info" << endl;
    cout << "----------------------" << endl;
    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    dequeue(Q);    printInfo(Q);

    return 0;
}
```
Penjelasan singkat 1.main.cpp:
File ini adalah program utama untuk menguji ADT Queue. Program membuat queue kosong, mencetak header tabel, lalu menjalankan urutan operasi: enqueue 5, 2, 7, kemudian dequeue, enqueue 4, dan dequeue dua kali, dengan printInfo dipanggil setelah setiap operasi. Dari output terlihat bahwa nilai head selalu 0 karena elemen digeser setiap kali dequeue, sedangkan tail naik saat enqueue dan turun saat dequeue.

### Output Unguided 1 :

##### Output
![Screenshot Output Unguided 1](https://github.com/nawwarulayya/109082500153_NawwarUlayyaFrodine-StrukturData/blob/main/Modul8/UNGUIDED/Output%201.png)


### 2. Buatlah implementasi ADT Queue pada file “queue.cpp” dengan menerapkan mekanisme queue Alternatif 2 (head bergerak, tail bergerak).

```C++
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

typedef int infotype;

const int MAX_QUEUE = 5;

struct Queue {
    infotype info[MAX_QUEUE];
    int head, tail;
};

void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif
```
Penjelasan singkat 2.queue.h:
Isi header sama dengan soal 1, karena struktur data dan daftar operasinya tidak berubah. Yang berbeda hanya cara kerja operasinya, yang ada di queue.cpp. Header ini mendefinisikan infotype, kapasitas MAX_QUEUE = 5, struct Queue (array info, head, tail), dan prototype enam operasi antrean.

```C++
#include "queue.h"

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return Q.head == -1 && Q.tail == -1;
}

bool isFullQueue(Queue Q) {
    return Q.head == 0 && Q.tail == MAX_QUEUE - 1;
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "Queue penuh!" << endl;
    } else {
        if (isEmptyQueue(Q)) {
            Q.head = 0;
            Q.tail = 0;
        } else {
            if (Q.tail == MAX_QUEUE - 1) {
                int n = Q.tail - Q.head + 1;
                for (int i = 0; i < n; i++) {
                    Q.info[i] = Q.info[Q.head + i];
                }
                Q.head = 0;
                Q.tail = n - 1;
            }
            Q.tail++;
        }
        Q.info[Q.tail] = x;
    }
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "Queue kosong!" << endl;
        return -1;
    }
    infotype x = Q.info[Q.head];
    if (Q.head == Q.tail) {
        createQueue(Q);
    } else {
        Q.head++;
    }
    return x;
}

void printInfo(Queue Q) {
    cout << left << setw(10) << (to_string(Q.head) + " - " + to_string(Q.tail)) << "| ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue";
    } else {
        for (int i = Q.head; i <= Q.tail; i++) {
            cout << Q.info[i] << " ";
        }
    }
    cout << endl;
}
```
Penjelasan singkat 2.queue.cpp: 
File ini mengimplementasikan Queue dengan head dan tail yang bergerak. Dequeue dilakukan dengan memajukan head, sedangkan enqueue dapat memerlukan pergeseran elemen jika tail mencapai indeks terakhir.

```C++
#include <iostream>
#include "queue.h"
using namespace std;

int main() {
    cout << "Hello World" << endl;
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << left << setw(10) << " H - T" << "| Queue info" << endl;
    cout << "----------------------" << endl;
    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    dequeue(Q);    printInfo(Q);

    return 0;
}
```
Penjelasan singkat 2.main.cpp:
Program utama ini sama dengan soal 1: membuat queue, mencetak header, lalu menjalankan urutan enqueue dan dequeue yang sama sambil memanggil printInfo setiap kali. Bedanya terlihat pada outputnya, yaitu head ikut maju setiap dequeue (0, 1, 2, 3) dan tidak selalu 0. Isi antrean tetap sama dengan soal 1. Karena jumlah elemen maksimal hanya 3, tail tidak pernah mencapai indeks terakhir sehingga proses pergeseran elemen belum terpakai pada pengujian ini.

### Output Unguided 2 :

##### Output
![Screenshot Output Unguided 2](https://github.com/nawwarulayya/109082500153_NawwarUlayyaFrodine-StrukturData/blob/main/Modul8/UNGUIDED/Output%202.png)


### 3. Buatlah implementasi ADT Queue pada file “queue.cpp” dengan menerapkan mekanisme queue Alternatif 3 (head dan tail berputar).

```C++
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

typedef int infotype;

const int MAX_QUEUE = 5;

struct Queue {
    infotype info[MAX_QUEUE];
    int head, tail;
};

void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif
```
Penjelasan singkat 3.queue.h:
Header ini juga sama dengan soal sebelumnya. Struct Queue tetap berupa array info berukuran MAX_QUEUE dengan head dan tail. Pada Alternatif 3, array ini diperlakukan sebagai circular buffer, yaitu indeks setelah elemen terakhir kembali ke indeks 0. Perilaku melingkar tersebut diatur di queue.cpp, bukan di header.

```C++
#include "queue.h"

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return Q.head == -1 && Q.tail == -1;
}

bool isFullQueue(Queue Q) {
    return !isEmptyQueue(Q) && (Q.tail + 1) % MAX_QUEUE == Q.head;
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "Queue penuh!" << endl;
    } else {
        if (isEmptyQueue(Q)) {
            Q.head = 0;
            Q.tail = 0;
        } else {
            Q.tail = (Q.tail + 1) % MAX_QUEUE;
        }
        Q.info[Q.tail] = x;
    }
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "Queue kosong!" << endl;
        return -1;
    }
    infotype x = Q.info[Q.head];
    if (Q.head == Q.tail) {
        createQueue(Q);
    } else {
        Q.head = (Q.head + 1) % MAX_QUEUE;
    }
    return x;
}

void printInfo(Queue Q) {
    cout << left << setw(10) << (to_string(Q.head) + " - " + to_string(Q.tail)) << "| ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue";
    } else {
        int i = Q.head;
        while (true) {
            cout << Q.info[i] << " ";
            if (i == Q.tail) break;
            i = (i + 1) % MAX_QUEUE;
        }
    }
    cout << endl;
}
```
Penjelasan singkat 3.queue.cpp: 
File ini mengimplementasikan Queue dengan indeks head dan tail yang bergerak melingkar menggunakan operasi modulo (%). Alternatif ini tidak memerlukan pergeseran elemen sehingga penggunaan ruang array lebih efisien.

```C++
#include <iostream>
#include "queue.h"
using namespace std;

int main() {
    cout << "Hello World" << endl;
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << left << setw(10) << " H - T" << "| Queue info" << endl;
    cout << "----------------------" << endl;
    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    dequeue(Q);    printInfo(Q);

    return 0;
}
```
Penjelasan singkat 3.main.cpp:
Program utama ini sama dengan dua soal sebelumnya dan menjalankan urutan operasi yang sama. Outputnya identik dengan soal 2 karena tail tidak pernah mencapai indeks terakhir pada pengujian ini, sehingga mekanisme berputar belum terpakai. Perbedaan dengan soal 2 baru terlihat jika elemen ditambahkan hingga melewati indeks 4, di mana tail pada soal 3 kembali ke indeks 0 sementara pada soal 2 elemen harus digeser.

### Output Unguided 3 :

##### Output
![Screenshot Output Unguided 3](https://github.com/nawwarulayya/109082500153_NawwarUlayyaFrodine-StrukturData/blob/main/Modul8/UNGUIDED/Output%203.png)


## Kesimpulan
Queue merupakan struktur data linear yang menggunakan prinsip FIFO (First In First Out), yaitu elemen yang pertama masuk akan menjadi elemen pertama yang keluar. Queue dapat diimplementasikan menggunakan linked list maupun array dengan operasi utama berupa enqueue untuk menambahkan elemen dan dequeue untuk menghapus elemen. Pada implementasi Queue Array terdapat tiga alternatif, yaitu head diam dan tail bergerak, head dan tail bergerak, serta circular queue. Ketiganya memiliki mekanisme yang berbeda dalam mengatur posisi elemen dan penggunaan ruang penyimpanan. Dengan memahami ketiga alternatif tersebut, dapat diketahui bahwa circular queue lebih efisien dalam memanfaatkan ruang array karena tidak memerlukan pergeseran elemen saat proses dequeue maupun enqueue.


## Referensi
Modul 8 Queue, Struktur Data. Fakultas Informatika, Telkom University (Informatics Lab).
