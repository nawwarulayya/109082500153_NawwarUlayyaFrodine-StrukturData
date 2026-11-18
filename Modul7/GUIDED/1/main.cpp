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