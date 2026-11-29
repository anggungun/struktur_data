#include <iostream>
#include <algorithm>
using namespace std;

typedef struct Node *address;
struct Node { int info; address left, right; };

address alokasi(int x) {
    address P = new Node;
    P->info = x; P->left = NULL; P->right = NULL;
    return P;
}

void insertNode(address &root, int x) {
    if (root == NULL) root = alokasi(x);
    else if (x < root->info) insertNode(root->left, x);
    else if (x > root->info) insertNode(root->right, x);
}

void printInorder(address root) {
    if (root != NULL) {
        printInorder(root->left);
        cout << root->info << " ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == NULL) return 0;
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == NULL) return start;
    return root->info + hitungTotalInfo(root->left, 0)
                      + hitungTotalInfo(root->right, 0);
}

int hitungKedalaman(address root, int start) {
    if (root == NULL) return start - 1;
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    return max(kiri, kanan);
}

int main() {
    address root = NULL;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);

    cout << "Inorder: ";
    printInorder(root);
    cout << endl;
    cout << "Kedalaman: " << hitungKedalaman(root, 0) << endl;
    cout << "Jumlah node: " << hitungJumlahNode(root) << endl;
    cout << "Total info: " << hitungTotalInfo(root, 0) << endl;
    return 0;
}
