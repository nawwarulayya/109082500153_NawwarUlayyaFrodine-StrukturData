# <h1 align="center">Laporan Praktikum Modul 14 - GRAPH </h1>
<p align="center">Nawwar Ulayya Frodine - 109082500153</p>

## Dasar Teori

### A. Graph
Graph adalah struktur data non-linear yang terdiri dari himpunan tidak kosong simpul (node atau vertex) dan sisi (edge) yang menghubungkan antarsimpul. Berbeda dengan linked list yang elemennya tersusun berurutan, setiap simpul pada graph dapat terhubung dengan banyak simpul lain. Pada graph berarah (directed graph) setiap sisi memiliki arah, sehingga simpul A yang terhubung ke B belum tentu terhubung dari B ke A. Pada graph tidak berarah (undirected graph) hubungan tersebut berlaku dua arah. Sisi juga dapat diberi bobot, misalnya jarak atau biaya. Dua simpul yang dihubungkan langsung oleh sebuah sisi disebut bertetangga.

### B. Representasi Graph
Graph dapat direpresentasikan menggunakan matriks ketetanggaan (adjacency matrix) atau multi linked list. Matriks ketetanggaan menggunakan array dua dimensi berukuran n x n, dengan n sebagai jumlah simpul. Pada multi linked list, list induk menyimpan seluruh simpul, sedangkan setiap list anak menyimpan sisi yang menunjuk ke simpul tetangga. Representasi ini bersifat dinamis, sehingga simpul dan sisi dapat ditambahkan sesuai kebutuhan. Operasi dasarnya meliputi pembuatan graph, penambahan simpul, penghubungan antarsimpul, pencarian simpul, dan pencetakan isi graph. Pada graph tidak berarah, setiap penghubungan dua simpul menambahkan sisi pada list milik keduanya.

### C. Penelusuran Graph
Penelusuran graph adalah proses mengunjungi simpul-simpul yang dapat dicapai dari suatu simpul awal. Depth First Search (DFS) menelusuri satu jalur sedalam mungkin, lalu kembali untuk mencoba jalur lain, dengan menggunakan rekursi atau stack. Breadth First Search (BFS) mengunjungi semua tetangga terlebih dahulu sebelum berlanjut ke tingkat berikutnya, dengan menggunakan queue. Keduanya menandai simpul yang sudah dikunjungi (visited) agar tidak diproses berulang kali.


## Guided 

### 1. Graph

```C++
#include "graph.h"
#include <iostream>
#include <queue> //library queue untuk BFS
#include <stack> //library stack untuk DFS

using namespace std;

// prosedur untuk mengeset first dari graph sebagai NULL
void CreateGraph(Graph &G)
{
    G.First = NULL;
}

// alokasi Node baru
adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0; // isinya 0/1
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

// alokasi Edge baru
adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return edgeBaru;
}

// Menambahkan Node ke dalam Graph
void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        // konsepnya insert last
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

// function untuk mencari alamat Node berdasarkan infonya
adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

// prosedur untuk menghubungkan dua Node (Undirected Graph)
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);

    if (node1 != NULL && node2 != NULL)
    {
        // Hubungkan node1 ke node2
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->Next = node1->firstEdge; // Insert First pada list edge
        node1->firstEdge = Edge1;

        // Hubungkan node2 ke node1 (Karena Undirected/Bolak-balik)
        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->Next = node2->firstEdge;
        node2->firstEdge = Edge2;
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}

// prosedur untuk memutuskan hubungan dua node
void DisconnectNode(adrNode node1, adrNode node2)
{
    if (node1 != NULL && node2 != NULL)
    {
        adrEdge edgeBantu = node1->firstEdge;
        adrEdge PrevE = NULL;

        // Cari edge yang mengarah ke node2 di dalam list milik node1
        while (edgeBantu != NULL && edgeBantu->Node != node2)
        {
            PrevE = edgeBantu;
            edgeBantu = edgeBantu->Next;
        }

        if (edgeBantu != NULL)
        { // jika Edge ditemukan
            if (PrevE == NULL)
            {
                // Hapus edge pertama
                node1->firstEdge = edgeBantu->Next;
            }
            else
            {
                // Hapus edge di tengah/akhir
                PrevE->Next = edgeBantu->Next;
            }
            delete edgeBantu;
        }
    }
}

// prosedur untuk menghapus Node X beserta semua edge yang berhubungan dengannya
void DeleteNode(Graph &G, infoGraph X)
{
    // 1. Cari Node yang akan dihapus (nodeHapus)
    adrNode nodeHapus = FindNode(G, X);
    if (nodeHapus == NULL)
    {
        cout << "Node tidak ditemukan." << endl;
        return;
    }

    // 2. Hapus semua Edge yang MENGARAH ke nodeHapus (Incoming Edges)
    // cek setiap node di graph, apakah punya edge ke nodeHapus
    adrNode nodeLainnya = G.First;
    while (nodeLainnya != NULL)
    {
        DisconnectNode(nodeLainnya, nodeHapus); // putus hubungan nodeLainnya ke nodeHapus
        nodeLainnya = nodeLainnya->Next;
    }

    // 3. Hapus semua Edge yang KELUAR dari nodeHapus (Outgoing Edges)
    // Deallokasi list edge milik nodeHapus
    adrEdge edgeBantu = nodeHapus->firstEdge;
    while (edgeBantu != NULL)
    {
        adrEdge tempE = edgeBantu;
        edgeBantu = edgeBantu->Next;
        delete tempE;
    }
    nodeHapus->firstEdge = NULL;

    // 4. Hapus nodeHapus dari List Utama Graph
    if (G.First == nodeHapus)
    {
        // jika nodeHapus di awal
        G.First = nodeHapus->Next;
    }
    else
    {
        // jika nodeHapus di tengah/akhir
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != nodeHapus)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeHapus->Next;
    }

    // 5. delete nodeHapus
    delete nodeHapus;
}

// Menampilkan isi Graph (Adjacency List)
void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " "; // Akses info dari node tujuan
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

// Reset status visited sebelum traversal
void ResetVisited(Graph &G)
{
    adrNode nodeReset = G.First;
    while (nodeReset != NULL)
    {
        nodeReset->visited = 0;
        nodeReset = nodeReset->Next;
    }
}

// traversal Breadth First Search / BFS (Menggunakan Queue)
void PrintBFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    queue<adrNode> Qyu;

    // Enqueue start
    Qyu.push(StartNode);
    StartNode->visited = 1;

    cout << "BFS Traversal: ";
    while (!Qyu.empty())
    {
        adrNode nodeBantu = Qyu.front();
        Qyu.pop();
        cout << nodeBantu->info << " - ";

        // Cek semua tetangga atau edge nya
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Qyu.push(edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout << endl;
}

// Traversal Depth First Search / DFS (Menggunakan Stack)
void PrintDFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    stack<adrNode> Stak;

    Stak.push(StartNode);

    cout << "DFS Traversal: ";
    while (!Stak.empty())
    {
        adrNode nodeBantu = Stak.top();
        Stak.pop();

        if (nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";

            // masukkan tetangga ke stack
            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Stak.push(edgeBantu->Node);
                }
                edgeBantu = edgeBantu->Next;
            }
        }
    }
    cout << endl;
}
```
Penjelasan singkat guided graph.cpp:
File ini berisi implementasi ADT Graph tidak berarah, meliputi pembuatan graph, alokasi dan penambahan simpul, pencarian, penghubungan, pemutusan, penghapusan, serta pencetakan isi graph. Sisi baru ditambahkan dengan metode insert first pada kedua simpul. Penelusuran BFS menggunakan queue, sedangkan DFS menggunakan stack.

```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void DisconnectNode(adrNode Node1, adrNode Node2);
void DeleteNode(Graph &G, infoGraph X);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph StartInfo);
void PrintDFS(Graph G, infoGraph StartInfo);

#endif
```
Penjelasan singkat graph.h:
File ini mendefinisikan tipe data dan struktur graph, yaitu ElmNode untuk simpul, ElmEdge untuk sisi, dan Graph sebagai penunjuk simpul pertama. Di dalamnya juga terdapat deklarasi seluruh fungsi dan prosedur yang diimplementasikan pada graph.cpp.

```C++
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    // Hubungkan antar node
    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C');
    ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'B', 'E');
    ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ==" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout << "=== HAPUS NODE E ===" << endl;
    DeleteNode(G, 'E');
    if (FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus" << endl;
    }
    else
    {
        cout << "Node E tidak berhasil terhapus" << endl;
    }
    cout << endl;

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}
```
Penjelasan singkat main.cpp:
Program utama membuat graph dengan simpul A sampai F, menghubungkannya, lalu menampilkan adjacency list serta hasil BFS dan DFS. Setelah itu simpul E dihapus dan isi graph ditampilkan kembali untuk melihat perubahannya.

## Unguided 

### 1. Buatlah ADT Graph tidak berarah file “graph.h”. Buatlah implementasi ADT Graph pada file “graph.cpp” dan cobalah hasil implementasi ADT pada file “main.cpp”.

```C++
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include <iostream>
using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};
 
void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
 
adrNode FindNode(Graph G, infoGraph X);

#endif
```
Penjelasan singkat graph.h:
File ini berisi struktur data graph tidak berarah bertipe char dan deklarasi prosedur dasarnya, yaitu CreateGraph, InsertNode, ConnectNode, PrintInfoGraph, dan FindNode.

```C++
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = NULL;
}
 
void InsertNode(Graph &G, infoGraph X) {
    if (FindNode(G, X) != NULL) return;    

    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;

    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) Q = Q->Next;
        Q->Next = P;
    }
} 

static void InsertEdge(adrNode from, adrNode to) {
    adrEdge last = NULL;
    for (adrEdge E = from->firstEdge; E != NULL; E = E->Next) {
        if (E->Node == to) return;     
        last = E;
    }

    adrEdge P = new ElmEdge;
    P->Node = to;
    P->Next = NULL;

    if (last == NULL) from->firstEdge = P;
    else last->Next = P;
}
 
void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == NULL || N2 == NULL) return;
    InsertEdge(N1, N2);
    InsertEdge(N2, N1);
}

void PrintInfoGraph(Graph G) {
    for (adrNode P = G.first; P != NULL; P = P->Next) {
        cout << P->info << " : ";
        for (adrEdge E = P->firstEdge; E != NULL; E = E->Next) {
            cout << E->Node->info << " ";
        }
        cout << endl;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != NULL && P->info != X) P = P->Next;
    return P;
}
```
Penjelasan singkat graph.cpp: 
Simpul baru ditambahkan di akhir list dan simpul ganda dicegah. ConnectNode memanggil InsertEdge dua kali agar hubungan antarsimpul berlaku dua arah.

```C++
#include "graph.h"

void PrintBentukGraph() {
    cout << "              A" << endl;
    cout << "            /   \\" << endl;
    cout << "          B       C" << endl;
    cout << "         / \\     / \\" << endl;
    cout << "        D   E   F   G" << endl;
    cout << "        |   |   |   |" << endl;
    cout << "        +---+-+-+---+" << endl;
    cout << "              |" << endl;
    cout << "              H" << endl;
}

int main() {
    Graph G;
    CreateGraph(G);

    for (char c = 'A'; c <= 'H'; c++) InsertNode(G, c);

    const char *edge[] = {"AB", "AC", "BD", "BE", "CF",
                          "CG", "DH", "EH", "FH", "GH"};
    for (int i = 0; i < 10; i++) {
        ConnectNode(FindNode(G, edge[i][0]), FindNode(G, edge[i][1]));
    }

    cout << "=== Isi Graph (node : tetangga) ===" << endl;
    PrintInfoGraph(G);

    cout << "\n=== Bentuk Graph ===" << endl;
    PrintBentukGraph();

    return 0;
}
```
Penjelasan singkat main.cpp:
Program membuat simpul A sampai H dan menghubungkannya sesuai ilustrasi pada modul. Hasilnya ditampilkan dalam bentuk daftar tetangga dan sketsa graph.

### Output Unguided 1 :

##### Output
![Screenshot Output Unguided 1](https://github.com/nawwarulayya/109082500153_NawwarUlayyaFrodine-StrukturData/blob/main/Modul14/Output%201.png)


### 2. Buatlah prosedur untuk menampilkanhasil penelusuran DFS. Prosedur PrintDFS (Graph G, adrNode N);

```C++
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include <iostream>
using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};
 
void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
 
void PrintDFS(Graph G, adrNode N);
 
adrNode FindNode(Graph G, infoGraph X);
void ResetVisited(Graph G);

#endif
```
Penjelasan singkat graph.h:
Isinya sama dengan soal 1, dengan tambahan deklarasi PrintDFS dan ResetVisited.

```C++
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = NULL;
}
 
void InsertNode(Graph &G, infoGraph X) {
    if (FindNode(G, X) != NULL) return;     
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;

    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) Q = Q->Next;
        Q->Next = P;
    }
}
 
static void InsertEdge(adrNode from, adrNode to) {
    adrEdge last = NULL;
    for (adrEdge E = from->firstEdge; E != NULL; E = E->Next) {
        if (E->Node == to) return;         
        last = E;
    }

    adrEdge P = new ElmEdge;
    P->Node = to;
    P->Next = NULL;

    if (last == NULL) from->firstEdge = P;
    else last->Next = P;
}
 
void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == NULL || N2 == NULL) return;
    InsertEdge(N1, N2);
    InsertEdge(N2, N1);
}

void PrintInfoGraph(Graph G) {
    for (adrNode P = G.first; P != NULL; P = P->Next) {
        cout << P->info << " : ";
        for (adrEdge E = P->firstEdge; E != NULL; E = E->Next) {
            cout << E->Node->info << " ";
        }
        cout << endl;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != NULL && P->info != X) P = P->Next;
    return P;
}

void ResetVisited(Graph G) {
    for (adrNode P = G.first; P != NULL; P = P->Next) P->visited = 0;
}

static void DFS(adrNode N) {
    N->visited = 1;
    cout << N->info << " ";
    for (adrEdge E = N->firstEdge; E != NULL; E = E->Next) {
        if (E->Node->visited == 0) DFS(E->Node);
    }
}

void PrintDFS(Graph G, adrNode N) {
    if (N == NULL) return;
    ResetVisited(G);
    DFS(N);
    cout << endl;
}
```
Penjelasan singkat graph.cpp: 
PrintDFS mengosongkan status visited, lalu memanggil fungsi rekursif DFS yang menelusuri satu jalur sedalam mungkin sebelum kembali ke jalur lain.

```C++
#include "graph.h"
 
void PrintBentukGraph() {
    cout << "              A" << endl;
    cout << "            /   \\" << endl;
    cout << "          B       C" << endl;
    cout << "         / \\     / \\" << endl;
    cout << "        D   E   F   G" << endl;
    cout << "        |   |   |   |" << endl;
    cout << "        +---+-+-+---+" << endl;
    cout << "              |" << endl;
    cout << "              H" << endl;
}

int main() {
    Graph G;
    CreateGraph(G);

    for (char c = 'A'; c <= 'H'; c++) InsertNode(G, c);

    const char *edge[] = {"AB", "AC", "BD", "BE", "CF",
                          "CG", "DH", "EH", "FH", "GH"};
    for (int i = 0; i < 10; i++) {
        ConnectNode(FindNode(G, edge[i][0]), FindNode(G, edge[i][1]));
    }

    cout << "=== Isi Graph (node : tetangga) ===" << endl;
    PrintInfoGraph(G);

    cout << "\n=== Bentuk Graph ===" << endl;
    PrintBentukGraph();

    cout << "\n=== Penelusuran DFS dari A ===" << endl;
    PrintDFS(G, FindNode(G, 'A'));

    return 0;
}
```
Penjelasan singkat main.cpp:
Program membentuk graph yang sama dengan soal 1, lalu menampilkan hasil DFS dari simpul A, yaitu A B D H E F C G.

### Output Unguided 2 :

##### Output
![Screenshot Output Unguided 2](https://github.com/nawwarulayya/109082500153_NawwarUlayyaFrodine-StrukturData/blob/main/Modul14/Output%202.png)


## Unguided 

### 3. Buatlah prosedur untuk menampilkanhasil penelusuran DFS. Prosedur PrintBFS (Graph G, adrNode N);

```C++
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include <iostream>
using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};
 
void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
 
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);
 
adrNode FindNode(Graph G, infoGraph X);
void ResetVisited(Graph G);

#endif
```
Penjelasan singkat graph.h:
File ini memuat struktur graph beserta deklarasi PrintDFS dan PrintBFS.

```C++
#include <queue>
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = NULL;
}
 
void InsertNode(Graph &G, infoGraph X) {
    if (FindNode(G, X) != NULL) return;     

    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;

    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) Q = Q->Next;
        Q->Next = P;
    }
}
 
static void InsertEdge(adrNode from, adrNode to) {
    adrEdge last = NULL;
    for (adrEdge E = from->firstEdge; E != NULL; E = E->Next) {
        if (E->Node == to) return;         
        last = E;
    }

    adrEdge P = new ElmEdge;
    P->Node = to;
    P->Next = NULL;

    if (last == NULL) from->firstEdge = P;
    else last->Next = P;
}
 
void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == NULL || N2 == NULL) return;
    InsertEdge(N1, N2);
    InsertEdge(N2, N1);
}

void PrintInfoGraph(Graph G) {
    for (adrNode P = G.first; P != NULL; P = P->Next) {
        cout << P->info << " -> ";
        for (adrEdge E = P->firstEdge; E != NULL; E = E->Next) {
            cout << E->Node->info << " ";
        }
        cout << endl;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != NULL && P->info != X) P = P->Next;
    return P;
}

void ResetVisited(Graph G) {
    for (adrNode P = G.first; P != NULL; P = P->Next) P->visited = 0;
}

static void DFS(adrNode N) {
    N->visited = 1;
    cout << N->info << " ";
    for (adrEdge E = N->firstEdge; E != NULL; E = E->Next) {
        if (E->Node->visited == 0) DFS(E->Node);
    }
}

void PrintDFS(Graph G, adrNode N) {
    if (N == NULL) return;
    ResetVisited(G);
    DFS(N);
    cout << endl;
}

void PrintBFS(Graph G, adrNode N) {
    if (N == NULL) return;
    ResetVisited(G);

    queue<adrNode> Q;
    N->visited = 1;       
    Q.push(N);

    while (!Q.empty()) {
        adrNode X = Q.front();
        Q.pop();
        cout << X->info << " ";
        for (adrEdge E = X->firstEdge; E != NULL; E = E->Next) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                Q.push(E->Node);
            }
        }
    }
    cout << endl;
}
```
Penjelasan singkat graph.cpp: 
PrintBFS menggunakan queue untuk mengunjungi simpul per tingkat. Setiap simpul ditandai saat masuk antrean agar tidak diproses dua kali.

```C++
#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    for (char c = 'A'; c <= 'H'; c++) InsertNode(G, c);
 
    const char *edge[] = {"AB", "AC", "BD", "BE", "CF",
                          "CG", "DH", "EH", "FH", "GH"};
    for (int i = 0; i < 10; i++) {
        ConnectNode(FindNode(G, edge[i][0]), FindNode(G, edge[i][1]));
    }

    cout << "Adjacency List:" << endl;
    PrintInfoGraph(G);

    cout << "\nDFS dari A: ";
    PrintDFS(G, FindNode(G, 'A'));

    cout << "BFS dari A: ";
    PrintBFS(G, FindNode(G, 'A'));

    return 0;
}
```
Penjelasan singkat main.cpp:
Program membentuk graph A sampai H, lalu menampilkan adjacency list, hasil DFS, dan hasil BFS dari simpul A. Urutan BFS yang dihasilkan adalah A B C D E F G H.

### Output Unguided 3 :

##### Output
![Screenshot Output Unguided 3](https://github.com/nawwarulayya/109082500153_NawwarUlayyaFrodine-StrukturData/blob/main/Modul14/Output%203.png)


## Kesimpulan
Graph merupakan struktur data non-linear yang terdiri dari simpul dan sisi, serta dapat diimplementasikan secara dinamis menggunakan multi linked list. Pada graph tidak berarah, setiap hubungan dicatat pada kedua simpul agar dapat dilalui dua arah. Penelusurannya dapat dilakukan dengan DFS, yang menelusuri satu jalur sedalam mungkin, dan BFS, yang mengunjungi simpul per tingkat menggunakan queue. Dari simpul A, DFS menghasilkan urutan A B D H E F C G, sedangkan BFS menghasilkan A B C D E F G H. Hal ini menunjukkan bahwa metode penelusuran memengaruhi urutan kunjungan simpul.


## Referensi
Fakultas Informatika, Telkom University. (t.t.). Modul 14: Graph. Modul Praktikum Struktur Data.
