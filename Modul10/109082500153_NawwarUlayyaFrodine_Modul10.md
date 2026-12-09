# <h1 align="center">Laporan Praktikum Modul 10 - TREE (BAGIAN PERTAMA) </h1>
<p align="center">Nawwar Ulayya Frodine - 109082500153</p>

## Dasar Teori

### A. Rekursif
Rekursif adalah proses pengulangan dengan cara sebuah fungsi memanggil dirinya sendiri selama kondisi pemanggilan terpenuhi. Fungsi rekursif harus punya dua bagian, yaitu kondisi berhenti (special condition) dan pemanggilan diri sendiri dengan parameter yang sesuai. Rekursif membuat program lebih singkat dan mudah dibaca, tetapi memakai memori dan waktu lebih banyak karena harus menyimpan activation record. Contohnya adalah perhitungan pangkat dan faktorial.

### B. Tree
Tree adalah struktur data non-linear, berbeda dengan list, stack, dan queue yang linear. Tree berbentuk graph tak berarah, terhubung, dan tidak mengandung sirkuit. Tree punya satu node tanpa pendahulu yang disebut akar (root), sedangkan node lainnya hanya punya satu parent. Node yang punya anak disebut internal node, dan node yang tidak punya anak disebut daun (leaf).

### C. Binary Tree
Binary tree adalah tree yang setiap node-nya punya paling banyak dua anak, yaitu anak kiri (left child) dan anak kanan (right child). Pada pemrograman, tiap node biasanya berisi data (info) dan dua pointer, yaitu left dan right.

### D. Binary Search Tree (BST)
BST adalah binary tree yang terurut. Semua anak kiri bernilai lebih kecil dari parent-nya, dan semua anak kanan bernilai lebih besar. Aturan ini mempercepat pencarian karena pencarian cukup mengikuti satu cabang. Operasi dasarnya adalah insert, search, dan delete. Pada insert, node baru masuk ke subtree kiri jika nilainya lebih kecil, atau ke subtree kanan jika lebih besar. Pada search, pencarian dimulai dari root lalu berpindah ke kiri atau kanan sampai nilai ketemu atau menemui NULL. Pada delete, node daun langsung dihapus, node dengan satu anak digantikan oleh anaknya, dan node dengan dua anak digantikan oleh node terbesar di subtree kiri atau node terkecil di subtree kanan.

### E. Traversal
Traversal adalah proses mengunjungi semua node pada tree dan umumnya dibuat secara rekursif. Pada pre-order, urutannya akar, kiri, lalu kanan. Pada in-order, urutannya kiri, akar, lalu kanan, dan pada BST hasilnya terurut dari kecil ke besar. Pada post-order, urutannya kiri, kanan, lalu akar.


## Guided 

### 1. Rekursif

```C++
#include "rekursif.h"

int pangkat_2(int x) {
    if (x == 0) {
        return 1;
    } else {
        return 2 * pangkat_2(x -1);
    }
}
```
Penjelasan singkat guided rekursif.cpp:
File ini berisi implementasi fungsi pangkat_2 yang menghitung 2 pangkat x secara rekursif. Jika x bernilai 0, fungsi mengembalikan 1 sebagai kondisi berhenti. Jika tidak, fungsi mengembalikan 2 dikali pangkat_2(x - 1), sehingga fungsi terus memanggil dirinya dengan nilai x yang makin kecil sampai mencapai 0. Setelah itu hasilnya dikalikan kembali satu per satu sampai diperoleh nilai akhir.

```C++
#ifndef REKURSIF_H
#define REKURSIF_H

int pangkat_2(int x);

#endif
```
Penjelasan singkat rekursif.h:
File header ini berisi deklarasi (prototype) fungsi pangkat_2 agar bisa dipakai oleh file lain. Di dalamnya ada include guard (#ifndef, #define, #endif) supaya header tidak terbaca dua kali saat proses kompilasi. Dengan pemisahan ini, program terbagi menjadi modul yang rapi, yaitu deklarasi di header dan isi fungsi di file .cpp.

```C++
#include <iostream>
#include "rekursif.h"

using namespace std;

int main() {
    int x;

    cout << "Menghitung pangkat 2 secara rekursif" << endl;
    cout << "Masukkan nilai x: ";
    cin >> x;

    if (x < 0) {
        cout << "Nilai x harus lebih besar atau sama dengan 0." << endl;
    } else {
        cout << "2^" << x << " = " << pangkat_2(x) << endl;
    }
    return 0;
}
```
Penjelasan singkat main.cpp:
Program utama meminta pengguna memasukkan nilai x, lalu memeriksa apakah nilainya negatif. Jika x kurang dari 0, program menampilkan pesan bahwa nilai harus lebih besar atau sama dengan 0. Jika valid, program memanggil pangkat_2(x) dan menampilkan hasilnya. Misalnya untuk x = 4, hasilnya 2^4 = 16.


### 2. Bst

```C++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
    cout << endl;
}
```
Penjelasan singkat guided bst.cpp:
File ini berisi implementasi seluruh operasi dasar BST, dengan setiap node menyimpan angka, left, dan right. Fungsi createTree, isEmpty, alokasi, dan dealokasi menangani pembuatan tree serta pengelolaan memori node. insertNode menaruh node baru secara rekursif ke kiri jika nilainya lebih kecil atau ke kanan jika lebih besar. searchByData mencari data dari root dan menampilkan parent, sibling, serta child kiri dan kanan dari node yang ditemukan. preOrder, inOrder, dan postOrder menampilkan isi tree dengan tiga urutan traversal. deleteNode menangani empat kasus penghapusan (node daun, satu anak kanan, satu anak kiri, dan dua anak), dan untuk dua anak node digantikan oleh mostLeft dari subtree kanan. Fungsi lainnya adalah mostLeft, mostRight, deleteTree, size untuk jumlah node, dan height untuk tinggi tree.

```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{a
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif

```
Penjelasan singkat bst.h:
File header ini mendefinisikan Nil sebagai NULL, tipe node sebagai pointer ke struct BST, serta BinTree sebagai alias dari node. Struct BST berisi data angka dan dua pointer, yaitu left dan right. Selain itu, header berisi deklarasi semua fungsi yang diimplementasikan di bst.cpp.

```C++
#include <iostream>
#include "bstree.h"
using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    printInorder(root);
    return 0;
}
```
Penjelasan singkat main.cpp:
Program utama membuat tree kosong, lalu memasukkan angka 1, 2, 6, 4, 5, 3, 6, dan 7 dengan insertNode. Angka 6 yang kedua diabaikan karena nilainya sudah ada. Setelah itu tree ditampilkan dengan printInorder, sehingga hasilnya terurut menaik, yaitu 1 - 2 - 3 - 4 - 5 - 6 - 7 -.


## Unguided 

### 1. Bstree

```C++
#ifndef BSTREE_H
#define BSTREE_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

#endif
```
Penjelasan singkat 1.bstree.h:
Header ini mendefinisikan ADT Binary Search Tree dengan linked list. infotype adalah integer, address adalah pointer ke Node, dan Node berisi info, left, serta right. Header juga mendeklarasikan fungsi alokasi, insertNode, findNode, dan printInorder.

```C++
#include "bstree.h"

address alokasi(infotype x) {
    address p = new Node;
    p->info = x;
    p->left = Nil;
    p->right = Nil;
    return p;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}
```
Penjelasan singkat 1.bstree.cpp: 
Fungsi alokasi membuat node baru dengan anak kiri dan kanan bernilai Nil. insertNode memasukkan data secara rekursif ke subtree kiri atau kanan sesuai perbandingan nilai, dan data kembar tidak dimasukkan. findNode mencari data secara rekursif dan mengembalikan alamat node yang ditemukan, atau Nil jika tidak ada. printInorder menampilkan tree dengan urutan kiri, akar, kanan sehingga hasilnya terurut dari kecil ke besar.

```C++
#include <iostream>
#include "bstree.h"
using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    printInorder(root);
    return 0;
}
```
Penjelasan singkat 1.main.cpp:
Program utama memasukkan delapan angka ke dalam tree, lalu menampilkannya dengan printInorder. Angka 6 yang dimasukkan dua kali hanya tersimpan sekali. Output yang dihasilkan adalah 1 - 2 - 3 - 4 - 5 - 6 - 7 -.

### Output Unguided 1 :

##### Output
![Screenshot Output Unguided 1](https://github.com/nawwarulayya/109082500153_NawwarUlayyaFrodine-StrukturData/blob/main/Modul10/UNGUIDED/Output%201.png)


### 2. 

```C++
#ifndef BSTREE_H
#define BSTREE_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

#endif
```
Penjelasan singkat 2.bstree.h:
Isinya sama dengan versi sebelumnya, ditambah deklarasi tiga fungsi baru, yaitu hitungJumlahNode, hitungTotalInfo, dan hitungKedalaman.

```C++
#include "bstree.h"

address alokasi(infotype x) {
    address p = new Node;
    p->info = x;
    p->left = Nil;
    p->right = Nil;
    return p;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }
    return start + root->info
           + hitungTotalInfo(root->left, 0)
           + hitungTotalInfo(root->right, 0);
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri  = hitungKedalaman(root->left,  start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    return (kiri > kanan) ? kiri : kanan;
}
```
Penjelasan singkat 2.bstree.cpp: 
Fungsi dari no 1 tetap dipakai, dan ditambah tiga fungsi rekursif. hitungJumlahNode mengembalikan 0 jika tree kosong, jika tidak hasilnya 1 ditambah jumlah node di subtree kiri dan kanan. hitungTotalInfo menjumlahkan nilai info seluruh node, dengan parameter start sebagai nilai awal penjumlahan. hitungKedalaman menambah nilai start setiap turun satu level, lalu mengembalikan nilai terbesar antara cabang kiri dan kanan.

```C++
#include <iostream>
#include "bstree.h"
using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    printInorder(root);

    printInorder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotalInfo(root, 0) << endl;

    return 0;
}
```
Penjelasan singkat 2.main.cpp:
Program utama memasukkan data yang sama seperti no 1, lalu memanggil ketiga fungsi baru. Hasilnya kedalaman 5, jumlah node 7, dan total 28. Kedalaman bernilai 5 karena data dimasukkan hampir berurutan, sehingga tree condong ke kanan.

### Output Unguided 2 :

##### Output
![Screenshot Output Unguided 2](https://github.com/nawwarulayya/109082500153_NawwarUlayyaFrodine-StrukturData/blob/main/Modul10/UNGUIDED/Output%202.png)


### 3. 

```C++
#ifndef BSTREE_H
#define BSTREE_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

void printPreorder(address root);
void printPostorder(address root);

#endif
```
Penjelasan singkat 3.bstree.h:
Header ini menambahkan deklarasi printPreorder dan printPostorder pada header sebelumnya, sehingga ADT kini mendukung tiga jenis traversal.

```C++
#include "bstree.h"

address alokasi(infotype x) {
    address p = new Node;
    p->info = x;
    p->left = Nil;
    p->right = Nil;
    return p;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }
    return start + root->info
           + hitungTotalInfo(root->left, 0)
           + hitungTotalInfo(root->right, 0);
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri  = hitungKedalaman(root->left,  start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    return (kiri > kanan) ? kiri : kanan;
}

void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}
```
Penjelasan singkat 3.bstree.cpp: 
Dua fungsi baru yang ditambahkan adalah printPreorder dan printPostorder. printPreorder menampilkan akar lebih dulu, lalu subtree kiri, lalu subtree kanan. printPostorder menampilkan subtree kiri, subtree kanan, lalu akar terakhir. Keduanya dibuat secara rekursif.

```C++
#include <iostream>
#include "bstree.h"
using namespace std;

int main() {
    address root = Nil;
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);

    cout << "PreOrder  : ";
    printPreorder(root);
    cout << "\nPostOrder : ";
    printPostorder(root);
    cout << endl;
    return 0;
}
```
Penjelasan singkat 3.main.cpp:
Program utama membentuk tree sesuai Gambar 10-18 dengan memasukkan angka 6, 4, 7, 2, 5, 1, dan 3 secara berurutan. Hasil pre-order adalah 6 - 4 - 2 - 1 - 3 - 5 - 7 -, dan hasil post-order adalah 1 - 3 - 2 - 5 - 4 - 7 - 6 -.

### Output Unguided 3 :

##### Output
![Screenshot Output Unguided 3](https://github.com/nawwarulayya/109082500153_NawwarUlayyaFrodine-StrukturData/blob/main/Modul10/UNGUIDED/Output%203.png)


## Kesimpulan
Dari praktikum ini dapat disimpulkan bahwa fungsi rekursif cocok digunakan pada struktur data tree, karena tree tersusun dari subtree yang bentuknya sama dengan tree induknya. Binary Search Tree berhasil diimplementasikan dalam C++ sebagai ADT menggunakan linked list, lengkap dengan operasi insert, search, penghitungan jumlah node, total nilai, dan kedalaman, serta traversal pre-order, in-order, dan post-order. Hasil program sesuai dengan teori: traversal in-order menghasilkan data terurut menaik, dan hasil perhitungan sesuai dengan output pada modul. Namun, rekursif memakai memori lebih banyak, dan bentuk tree sangat bergantung pada urutan data yang dimasukkan.


## Referensi
Laboratorium Informatika, Fakultas Informatika, Telkom University. Modul 10 Tree (Bagian Pertama), Modul Praktikum Struktur Data.
