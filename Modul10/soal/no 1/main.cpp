#include <iostream>
#include "bstree.h"
using namespace std;

int main() {
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);

    cout << "Hasil Inorder: ";
    printInorder(root);
    cout << endl;

    int cari;
    cout << "Masukkan angka yang dicari: ";
    cin >> cari;
    address hasil = findNode(cari, root);

    if (hasil != Nil) cout << "Data " << cari << " ditemukan." << endl;
    else cout << "Data " << cari << " tidak ditemukan." << endl;
    return 0;
}
