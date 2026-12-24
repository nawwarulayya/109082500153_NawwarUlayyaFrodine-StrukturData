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