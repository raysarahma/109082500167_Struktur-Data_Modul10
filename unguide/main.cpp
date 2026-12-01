#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    // ===== Latihan 1 & 2 =====
    cout << "===== Latihan 1 & 2 =====" << endl;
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
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah Node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotalInfo(root, 0) << endl;

    if (findNode(5, root) != Nil) {
        cout << "node 5 ditemukan" << endl;
    } else {
        cout << "node 5 tidak ditemukan" << endl;
    }
    cout << endl;

    // ===== Latihan 3 =====
    cout << "===== Latihan 3 =====" << endl;
    address root2 = Nil;
    insertNode(root2, 6);
    insertNode(root2, 4);
    insertNode(root2, 7);
    insertNode(root2, 2);
    insertNode(root2, 5);
    insertNode(root2, 1);
    insertNode(root2, 3);

    cout << "pre-order  : ";
    printPreorder(root2);
    cout << endl;
    cout << "in-order   : ";
    printInorder(root2);
    cout << endl;
    cout << "post-order : ";
    printPostorder(root2);
    cout << endl;

    return 0;
}