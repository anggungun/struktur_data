#include <iostream>
#include <queue>
#include "graph.h"

using namespace std;

// Mencari node berdasarkan hurufnya.
adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;

    while (P != nullptr) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }

    return nullptr;
}

// Mengosongkan graph saat pertama kali dibuat.
void CreateGraph(Graph &G) {
    G.first = nullptr;
}

// Menambahkan node baru ke bagian akhir list node.
void InsertNode(Graph &G, infoGraph X) {
    if (FindNode(G, X) != nullptr) {
        return; // Node yang sama tidak perlu ditambahkan lagi.
    }

    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = nullptr;
    P->Next = nullptr;

    if (G.first == nullptr) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != nullptr) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

// Menghubungkan dua node. Karena graph tidak berarah,
// hubungan dibuat dari N1 ke N2 dan dari N2 ke N1.
void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == nullptr || N2 == nullptr || N1 == N2) {
        return;
    }

    // Cek agar edge tidak dibuat dua kali.
    adrEdge cek = N1->firstEdge;
    while (cek != nullptr) {
        if (cek->Node == N2) {
            return;
        }
        cek = cek->Next;
    }

    adrEdge E1 = new ElmEdge;
    E1->Node = N2;
    E1->Next = nullptr;

    if (N1->firstEdge == nullptr) {
        N1->firstEdge = E1;
    } else {
        adrEdge Q = N1->firstEdge;
        while (Q->Next != nullptr) {
            Q = Q->Next;
        }
        Q->Next = E1;
    }

    adrEdge E2 = new ElmEdge;
    E2->Node = N1;
    E2->Next = nullptr;

    if (N2->firstEdge == nullptr) {
        N2->firstEdge = E2;
    } else {
        adrEdge Q = N2->firstEdge;
        while (Q->Next != nullptr) {
            Q = Q->Next;
        }
        Q->Next = E2;
    }
}

// Menampilkan semua node beserta tetangganya.
void PrintInfoGraph(Graph G) {
    cout << "Isi Graph:" << endl;

    adrNode P = G.first;
    while (P != nullptr) {
        cout << P->info << " terhubung dengan: ";

        adrEdge E = P->firstEdge;
        if (E == nullptr) {
            cout << "-";
        }

        while (E != nullptr) {
            cout << E->Node->info;
            if (E->Next != nullptr) {
                cout << ", ";
            }
            E = E->Next;
        }

        cout << endl;
        P = P->Next;
    }
}

// Mengatur kembali visited semua node menjadi 0.
void ResetVisited(Graph G) {
    adrNode P = G.first;
    while (P != nullptr) {
        P->visited = 0;
        P = P->Next;
    }
}

// Fungsi bantu DFS menggunakan rekursi.
void DFSVisit(adrNode N) {
    if (N == nullptr || N->visited == 1) {
        return;
    }

    N->visited = 1;
    cout << N->info << " ";

    adrEdge E = N->firstEdge;
    while (E != nullptr) {
        if (E->Node->visited == 0) {
            DFSVisit(E->Node);
        }
        E = E->Next;
    }
}

// Menampilkan penelusuran Depth First Search.
void PrintDFS(Graph G, adrNode N) {
    if (N == nullptr) {
        cout << "Node awal tidak ditemukan." << endl;
        return;
    }

    ResetVisited(G);
    cout << "Hasil DFS: ";
    DFSVisit(N);
    cout << endl;
}

// Menampilkan penelusuran Breadth First Search.
void PrintBFS(Graph G, adrNode N) {
    if (N == nullptr) {
        cout << "Node awal tidak ditemukan." << endl;
        return;
    }

    ResetVisited(G);

    queue<adrNode> Q;
    N->visited = 1;
    Q.push(N);

    cout << "Hasil BFS: ";

    while (!Q.empty()) {
        adrNode P = Q.front();
        Q.pop();

        cout << P->info << " ";

        adrEdge E = P->firstEdge;
        while (E != nullptr) {
            adrNode tetangga = E->Node;

            if (tetangga->visited == 0) {
                tetangga->visited = 1;
                Q.push(tetangga);
            }

            E = E->Next;
        }
    }

    cout << endl;
}
