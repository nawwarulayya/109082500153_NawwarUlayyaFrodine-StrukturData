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

    cout << "\n=== Penelusuran BFS dari A ===" << endl;
    PrintBFS(G, FindNode(G, 'A'));

    return 0;
}