#include <iostream>
using namespace std;

typedef struct Node *address;
struct Node { int info; address left, right; };

address alokasi(int x) {
    address P = new Node;
    P->info = x; P->left = NULL; P->right = NULL;
    return P;
}

void preOrder(address root) {
    if (root != NULL) {
        cout << root->info << " ";
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(address root) {
    if (root != NULL) {
        postOrder(root->left);
        postOrder(root->right);
        cout << root->info << " ";
    }
}

int main() {
    // Contoh susunan tree:
    //          2
    //        /   \
    //       6     4
    //        \   / \
    //         7  1   3
    //        /
    //       5
    address root = alokasi(2);
    root->left = alokasi(6);
    root->right = alokasi(4);
    root->left->right = alokasi(7);
    root->right->left = alokasi(1);
    root->right->right = alokasi(3);
    root->left->right->left = alokasi(5);

    cout << "Pre-order: ";
    preOrder(root);
    cout << endl;
    cout << "Post-order: ";
    postOrder(root);
    cout << endl;
    return 0;
}
