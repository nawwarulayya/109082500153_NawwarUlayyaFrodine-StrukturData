#include "mll.h"

int main() {
    listinduk L;
    address P, Q;
    address_anak A;

    CreateList(L);
 
    insertLast(L, alokasi(1));       
    insertLast(L, alokasi(2));       
    insertLast(L, alokasi(3));       
 
    P = findElm(L, 1);
    if (P != Nil) {
        insertLastAnak(P->lanak, alokasiAnak(11));
        insertLastAnak(P->lanak, alokasiAnak(12));
        insertLastAnak(P->lanak, alokasiAnak(13));
    }
    P = findElm(L, 3);
    if (P != Nil) {
        insertLastAnak(P->lanak, alokasiAnak(31));
        insertLastAnak(P->lanak, alokasiAnak(32));
    }

    cout << "=== Data awal ===" << endl;
    printInfo(L);
    cout << "Jumlah induk : " << nbList(L) << endl << endl;
 
    P = findElm(L, 1);
    insertFirstAnak(P->lanak, alokasiAnak(10));
    insertAfterAnak(P->lanak, alokasiAnak(121), findElm(P->lanak, 12));
    cout << "=== Setelah insert first/after anak peg 1 ===" << endl;
    printInfoAnak(P->lanak);
    cout << "Jumlah anak peg 1 : " << nbListAnak(P->lanak) << endl << endl;
 
    delLastAnak(P->lanak, A);
    if (A != Nil) dealokasiAnak(A);
    cout << "=== Setelah delete last anak peg 1 ===" << endl;
    printInfoAnak(P->lanak);
    cout << endl;
 
    delPAnak(P->lanak, 121);
    cout << "=== Setelah delete anak 121 ===" << endl;
    printInfoAnak(P->lanak);
    cout << endl;
 
    delP(L, 1);
    cout << "=== Setelah delete induk peg 1 ===" << endl;
    printInfo(L);
    cout << endl;
 
    Q = findElm(L, 3);
    cout << "Induk 3 ditemukan?   " << (Q != Nil ? "ya" : "tidak") << endl;
    cout << "Induk 9 ditemukan?   " << (findElm(L, 9) != Nil ? "ya" : "tidak") << endl;
    cout << "Sebelum induk 3 ada : " << findBefore(L, Q)->info << endl << endl;
 
    delAll(L);
    cout << "=== Setelah delAll ===" << endl;
    printInfo(L);

    return 0;
}