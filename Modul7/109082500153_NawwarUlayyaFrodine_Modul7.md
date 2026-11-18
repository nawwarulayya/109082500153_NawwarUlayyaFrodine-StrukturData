# <h1 align="center">Laporan Praktikum Modul 7 - STACK </h1>
<p align="center">Nawwar Ulayya Frodine - 109082500153</p>

## Dasar Teori

### A. Stack
Stack adalah struktur data yang prinsip operasinya seperti tumpukan, yaitu LIFO (Last In First Out). Elemen yang terakhir dimasukkan menjadi elemen pertama yang diambil. Akses pada stack hanya dilakukan pada satu ujung, yaitu elemen paling atas yang ditunjuk oleh Top. Pada representasi pointer, komponen stack sama dengan singly linked list, hanya saja penambahan dan pengambilan elemen selalu dilakukan di awal list.

Operasi utama pada stack ada dua. Push adalah operasi menyisipkan elemen ke puncak tumpukan, setara dengan insert first pada list. Pop adalah operasi mengambil elemen di puncak tumpukan, setara dengan delete first pada list. Primitif lain yang umum digunakan adalah createStack, isEmpty, alokasi, dealokasi, dan fungsi pencarian atau penampilan data.

### B. Stack Representasi Tabel
Stack juga dapat dibuat dengan array berindeks sehingga jumlah tumpukan terbatas. Pada representasi ini Top berupa indeks elemen paling atas. Push dilakukan dengan menaikkan Top lalu mengisi data pada indeks tersebut, sedangkan Pop dilakukan dengan mengambil data pada indeks Top lalu menurunkan Top. Karena memakai array, representasi tabel tidak memerlukan manajemen memori (alokasi dan dealokasi).

Dalam bahasa C++, stack dikelola sebagai Abstract Data Type (ADT). ADT dipisah menjadi file header (.h) yang berisi deklarasi tipe data dan fungsi, file implementasi (.cpp) yang berisi isi fungsi, serta main.cpp sebagai program utama untuk menguji ADT tersebut.


## Guided 

### 1. Stack

```C++
#include "stack.h"

int isEmpty(Stack S) {
    if (S.Top == 0) {
        return 0;
    } else {
        return 1;
    }
}

void createStack(Stack &S) {
    S.Top = 0;
}

void push(Stack &S, infotype X) {
    if (S.Top < 10) {
        S.Top = S.Top + 1;
        S.info[S.Top - 1] = X;
    } else {
        cout << "Stack penuh, data tidak daapt ditambahkan" << endl;
    }
}

void pop(Stack &S, infotype &X) {
    if (isEmpty(S) != 0) {
        X = S.info[S.Top - 1];
        S.Top = S.Top - 1;
    } else {
        cout << "Stack kosong, tidak ada data yang bisa diambil" << endl;
    }
}

void viewStack(Stack S) {
    if (isEmpty(S) == 0) {
        cout << "Stack kosong" << endl;
    } else {
        cout << "Isi stack (dari TOP): " << endl;
        for (int i = S.Top; i >= 1; i--) {
            cout << i << "." << S.info[i - 1].nim << " - "
                 << S.info[i - 1].nama << endl;
        }
    }
}
```
Penjelasan singkat guided stack.cpp:
Implementasi operasi stack representasi tabel. createStack mengisi Top dengan 0 (stack kosong), isEmpty mengembalikan 0 jika kosong, push menaikkan Top lalu menyimpan data, dan pop mengambil data pada Top lalu menurunkan Top. viewStack menampilkan isi stack dari Top ke bawah. Push dan pop mengecek kondisi penuh dan kosong terlebih dahulu.

```C++
/* file : stack.h
contoh ADT stack dengan representasi tabel */
#ifndef STACK_H_INCLUDED
#define STACK_H_INCLUDED

#include <iostream>
using namespace std;

struct infotype {
    char nim[20];
    char nama[20];
};
struct Stack {
    infotype info[10];
    int Top;
};
/* prototype */
/******** pengecekan apakah Stack kosong *********/
int isEmpty(Stack S);
/* mengembalikan nilai 0 jika stack kosong */
/******** pembuatan Stack ********/
void createStack(Stack &S);
/* I.S. sembarang
    F.S. terbentuk stack dengan Top=0 */
/******** penambahan elemen pada Stack ********/
void push(Stack &S, infotype X);
/* I.S. Stack mungkin kosong
    F.S. menambahkan elemen pada stack dengan nilai X, TOP=TOP+1 */
/******** penghapusan elemen pada list ********/
void pop(Stack &S, infotype &X);
/* I.S. stack tidak kosong
    F.S. nilai info pada indeks TOP disimpan pada X, kemudian TOP=TOP-1 */
/******** proses semua elemen list *********/
void viewStack(Stack S);
/* I.S. stack mungkin kosong
    F.S. jika stack tidak kosong menampilkan semua info yang ada pada stack
*/
#endif // STACK_H_INCLUDED
```
Penjelasan singkat stack.h:
Berisi struct infotype (nim dan nama), struct Stack (array info berukuran 10 dan Top), serta deklarasi fungsi isEmpty, createStack, push, pop, dan viewStack. Guard #ifndef mencegah header terbaca dua kali.

```C++
#include <iostream>
#include <cstring>
#include "stack.h"
using namespace std;

int main() {
    Stack S;
    infotype data, hasil;

    createStack(S);
    cout << "Stack baru dibuat, Top = " << S.Top << endl;
    viewStack(S);

    cout << endl << "--- Push 3 data ---" << endl;
    strcpy(data.nim, "103112400001");
    strcpy(data.nama, "Andi");
    push(S, data);

    strcpy(data.nim, "103112400002");
    strcpy(data.nama, "Budi");
    push(S, data);

    // --- Lanjutan untuk data ke-3 dan operasi stack berikutnya ---
    strcpy(data.nim, "103112400003");
    strcpy(data.nama, "Citra");
    push(S, data);

    viewStack(S);

    cout << endl << "--- Pop 1 data ---" << endl;
    pop(S, hasil);
    cout << "Data yang di-pop: " << hasil.nim << " - " << hasil.nama << endl;
    viewStack(S);

    return 0;
}
```
Penjelasan singkat main.cpp:
Program membuat stack kosong, melakukan push tiga data mahasiswa (Andi, Budi, Citra), lalu menampilkannya. Setelah itu dilakukan satu kali pop sehingga Citra keluar lebih dulu, sesuai prinsip LIFO.


## Unguided 

### 1. Buatlah ADT Stack menggunakan ARRAY sebagai berikut di dalam file “stack.h”. Buatlah implementasi ADT Stack menggunakan Array pada file “stack.cpp” dan “main.cpp”.

```C++
#ifndef STACK_H
#define STACK_H

typedef int infotype;

struct Stack {
    infotype info[20];
    int top;
};

void createStack(Stack &S);
void push(Stack &S, infotype x);
infotype pop(Stack &S);
void printInfo(Stack S);
void balikStack(Stack &S);

#endif
```
Penjelasan singkat 1.stack.h:
Berisi infotype bertipe integer, struct Stack yang terdiri dari array info berukuran 20 dan top, serta deklarasi createStack, push, pop (function yang mengembalikan infotype), printInfo, dan balikStack.

```C++
#include <iostream>
#include "stack.h"
using namespace std;

void createStack(Stack &S) {
    S.top = -1;
}

void push(Stack &S, infotype x) {
    if (S.top == 19) {
        cout << "Stack penuh!" << endl;
        return; 
    }
    S.top++;
    S.info[S.top] = x;
}

infotype pop(Stack &S) {
    if (S.top == -1) {
        cout << "Stack koosng!" << endl;
        return -1;
    }
    infotype x = S.info[S.top];
    S.top--;
    return x;
}

void printInfo(Stack S) {
    cout << "[TOP] ";
    if (S.top == -1) {
        cout << "(kosong)";
    }
    for (int i = S.top; i >= 0; i--) {
        cout << S.info[i] << " ";
    }
    cout << endl;
}

void balikStack(Stack &S) {
    int kiri = 0;
    int kanan = S.top;
    while (kiri < kanan) {
        infotype temp = S.info[kiri];
        S.info[kiri] = S.info[kanan];
        S.info[kanan] = temp;
        kiri++;
        kanan--;
    }
}
```
Penjelasan singkat 1.stack.cpp: 
createStack mengisi top dengan -1 (stack kosong). push menaikkan top lalu menyimpan x, sedangkan pop mengembalikan info pada indeks top lalu menurunkan top. Keduanya mengecek kondisi penuh atau kosong terlebih dahulu. printInfo menampilkan isi stack dari top ke bawah, dan balikStack membalik isi array dengan menukar elemen dari ujung kiri dan kanan hingga bertemu di tengah.

```C++
#include <iostream>
#include "stack.h"
using namespace std;

int main() { 
    cout << "Hello world!" << endl;
    Stack S;
    createStack(S);
    push(S, 3);
    push(S, 4);
    push(S, 8);
    pop(S);
    push(S, 2);
    push(S, 3);
    pop(S);
    push(S, 9);
    printInfo(S);
    cout << "balik stack" << endl;
    balikStack(S);
    printInfo(S);

    return 0;
}
```
Penjelasan singkat 1.main.cpp:
Program melakukan push 3, 4, 8, lalu pop (8 keluar), push 2 dan 3, pop (3 keluar), dan push 9. Isi stack dari bawah ke atas menjadi 3, 4, 2, 9 sehingga printInfo menampilkan 9 2 4 3, dan setelah balikStack menjadi 3 4 2 9.

### Output Unguided 1 :

##### Output
![Screenshot Output Unguided 1](https://github.com/nawwarulayya/109082500153_NawwarUlayyaFrodine-StrukturData/blob/main/Modul7/UNGUIDED/Output%201.png)


### 2. Tambahkan prosedur pushAscending( in/out S : Stack, in x : integer).

```C++
#ifndef STACK_H
#define STACK_H

typedef int infotype;

struct Stack {
    infotype info[20];
    int top;
};

void createStack(Stack &S);
void push(Stack &S, infotype x);
infotype pop(Stack &S);
void printInfo(Stack S);
void balikStack(Stack &S);
void pushAscending(Stack &S, infotype x);

#endif
```
Penjelasan singkat 2.stack.h:
File header berisi infotype bertipe integer, struct Stack yang terdiri dari array info berukuran 20 dan top, serta deklarasi createStack, push, pop, printInfo, balikStack, dan pushAscending.

```C++
#include <iostream>
#include "stack.h"
using namespace std;

void createStack(Stack &S) {
    S.top = -1;
}

void push(Stack &S, infotype x) {
    if (S.top == 19) {
        cout << "Stack penuh!" << endl;
        return; 
    }
    S.top++;
    S.info[S.top] = x;
}

infotype pop(Stack &S) {
    if (S.top == -1) {
        cout << "Stack koosng!" << endl;
        return -1;
    }
    infotype x = S.info[S.top];
    S.top--;
    return x;
}

void printInfo(Stack S) {
    cout << "[TOP] ";
    if (S.top == -1) {
        cout << "(kosong)";
    }
    for (int i = S.top; i >= 0; i--) {
        cout << S.info[i] << " ";
    }
    cout << endl;
}

void balikStack(Stack &S) {
    int kiri = 0;
    int kanan = S.top;
    while (kiri < kanan) {
        infotype temp = S.info[kiri];
        S.info[kiri] = S.info[kanan];
        S.info[kanan] = temp;
        kiri++;
        kanan--;
    }
}

void pushAscending(Stack &S, infotype x) {
    if (S.top == 19) {
        cout << "Stack penuh!" << endl;
        return;
    }
    int pos = S.top + 1;
    while (pos > 0 && S.info[pos - 1] > x) {
        S.info[pos] = S.info[pos - 1];
        pos--;
    }
    S.info[pos] = x;
    S.top++;
}
```
Penjelasan singkat 2.stack.cpp: 
Implementasi semua fungsi stack. createStack mengisi top dengan -1 (stack kosong), push menaikkan top lalu menyimpan data, dan pop mengambil data pada top lalu menurunkan top. printInfo menampilkan isi stack dari top ke bawah, dan balikStack membalik isi array dengan menukar elemen kiri dan kanan. pushAscending menggeser elemen yang lebih besar dari x satu indeks ke atas, lalu menyimpan x pada posisi yang kosong, sehingga isi stack selalu terurut naik dari bawah ke atas.

```C++
#include <iostream>
#include "stack.h"
using namespace std;

int main() { 
    cout << "Hello world!" << endl;
    Stack S;
    createStack(S);
    pushAscending(S, 3);
    pushAscending(S, 4);
    pushAscending(S, 8);
    pushAscending(S, 2);
    pushAscending(S, 3);
    pushAscending(S, 9);
    printInfo(S);
    cout << "balik stack" << endl;
    balikStack(S);
    printInfo(S);

    return 0;
}
```
Penjelasan singkat 2.main.cpp:
Program memanggil pushAscending untuk data 3, 4, 8, 2, 3, dan 9. Stack tetap terurut setiap kali data masuk, sehingga printInfo menampilkan 9 8 4 3 3 2, dan setelah balikStack menjadi 2 3 3 4 8 9.

### Output Unguided 2 :

##### Output
![Screenshot Output Unguided 2](https://github.com/nawwarulayya/109082500153_NawwarUlayyaFrodine-StrukturData/blob/main/Modul7/UNGUIDED/Output%202.png)


### 3. Tambahkan prosedur getInputStream( in/out S : Stack ). Prosedur akan terus membaca dan menerima input user dan memasukkan setiap input ke dalam stack hingga user menekan tombol enter. Contoh: gunakan cin.get() untuk mendapatkan inputan user.

```C++
#ifndef STACK_H
#define STACK_H

typedef int infotype;

struct Stack {
    infotype info[20];
    int top;
};

void createStack(Stack &S);
void push(Stack &S, infotype x);
infotype pop(Stack &S);
void printInfo(Stack S);
void balikStack(Stack &S);
void pushAscending(Stack &S, infotype x);
void getInputStream(Stack &S);

#endif
```
Penjelasan singkat 3.stack.h:
File header berisi infotype bertipe integer, struct Stack yang terdiri dari array info berukuran 20 dan top, serta deklarasi createStack, push, pop, printInfo, balikStack, pushAscending, dan getInputStream.

```C++
#include <iostream>
#include "stack.h"
using namespace std;

void createStack(Stack &S) {
    S.top = -1;
}

void push(Stack &S, infotype x) {
    if (S.top == 19) {
        cout << "Stack penuh!" << endl;
        return; 
    }
    S.top++;
    S.info[S.top] = x;
}

infotype pop(Stack &S) {
    if (S.top == -1) {
        cout << "Stack koosng!" << endl;
        return -1;
    }
    infotype x = S.info[S.top];
    S.top--;
    return x;
}

void printInfo(Stack S) {
    cout << "[TOP] ";
    if (S.top == -1) {
        cout << "(kosong)";
    }
    for (int i = S.top; i >= 0; i--) {
        cout << S.info[i] << " ";
    }
    cout << endl;
}

void balikStack(Stack &S) {
    int kiri = 0;
    int kanan = S.top;
    while (kiri < kanan) {
        infotype temp = S.info[kiri];
        S.info[kiri] = S.info[kanan];
        S.info[kanan] = temp;
        kiri++;
        kanan--;
    }
}

void pushAscending(Stack &S, infotype x) {
    if (S.top == 19) {
        cout << "Stack penuh!" << endl;
        return;
    }
    int pos = S.top + 1;
    while (pos > 0 && S.info[pos - 1] > x) {
        S.info[pos] = S.info[pos - 1];
        pos--;
    }
    S.info[pos] = x;
    S.top++;
}

void getInputStream(Stack &S) {
    char c = cin.get();
    while (c != '\n') {
        if (c >= '0' && c <= '9') {
            push(S, c - '0');
        }
        c = cin.get();
    }
}
```
Penjelasan singkat 3.stack.cpp: 
Implementasi semua fungsi stack. createStack mengisi top dengan -1 (stack kosong), push menaikkan top lalu menyimpan data, dan pop mengambil data pada top lalu menurunkan top. printInfo menampilkan isi stack dari top ke bawah, balikStack membalik isi array dengan menukar elemen kiri dan kanan, dan pushAscending menyisipkan data agar isi stack terurut naik. getInputStream membaca input satu karakter demi satu dengan cin.get() sampai user menekan enter. Setiap karakter angka diubah menjadi integer dengan c - '0' lalu dimasukkan ke stack dengan push, sedangkan karakter selain angka diabaikan.

```C++
#include <iostream>
#include "stack.h"
using namespace std;

int main() { 
    cout << "Hello world!" << endl;
    Stack S;
    createStack(S);
    getInputStream(S);
    printInfo(S);
    cout << "balik stack" << endl;
    balikStack(S);
    printInfo(S);

    return 0;
}
```
Penjelasan singkat 3.main.cpp:
Program memanggil getInputStream untuk mengisi stack dari input user. Dengan input 4729601, angka terakhir berada di top sehingga printInfo menampilkan 1 0 6 9 2 7 4, dan setelah balikStack menjadi 4 7 2 9 6 0 1.

### Output Unguided 3 :

##### Output
![Screenshot Output Unguided 3](https://github.com/nawwarulayya/109082500153_NawwarUlayyaFrodine-StrukturData/blob/main/Modul7/UNGUIDED/Output%203.png)


## Kesimpulan
Stack adalah struktur data dengan prinsip LIFO, yaitu elemen yang terakhir masuk menjadi elemen pertama yang keluar. Pada Guided, stack diimplementasikan dengan representasi tabel (array) lengkap dengan operasi push, pop, dan penampilan data. Pada Unguided, konsep yang sama diterapkan pada stack bilangan bulat untuk membuat operasi push, pop, balikStack, pushAscending, dan getInputStream.

Dapat disimpulkan bahwa seluruh operasi stack hanya dilakukan pada satu ujung, yaitu top, sehingga prosesnya sederhana dan cepat. Pada representasi tabel, kapasitas stack terbatas sehingga kondisi penuh dan kosong harus selalu dicek sebelum push dan pop. Pemisahan program menjadi file header (.h), implementasi (.cpp), dan program utama (main.cpp) membuat kode lebih rapi, mudah diuji, dan dapat dipakai ulang.


## Referensi
Modul 7: Stack. Praktikum Struktur Data. Fakultas Informatika, Telkom University.
