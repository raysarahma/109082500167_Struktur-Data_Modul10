# <h1 align="center"> Laporan Praktikum Modul 10 - TREE (BAGIAN PERTAMA) </h1>

<p align="center"> Raysa Rahma Irahim - 109082500167 </p>

## Dasar Teori
### A. Rekursif<br/>
Rekursif adalah proses yang memanggil dirinya sendiri. Sub program rekursif adalah prosedur atau fungsi yang memanggil dirinya sendiri selama kondisi pemanggilannya masih terpenuhi, dan konsepnya mirip dengan induksi matematika [1]. Contohnya pada pangkat 2, 2^0 = 1 dan 2^n = 2 * 2^(n-1), jadi pangkat_2(4) akan dipecah terus menjadi 2 * pangkat_2(3) sampai pangkat_2(0) yang langsung menghasilkan 1 [1].
### 1. Kriteria Rekursif<br/>
Sub program rekursif harus punya dua hal, yaitu kondisi khusus (special condition) yang membuat pemanggilan berhenti, dan pemanggilan diri sendiri ketika kondisi khusus itu belum terpenuhi [1]. Kalau kondisi berhentinya tidak ada, fungsi akan terus memanggil dirinya sendiri sampai memori habis (stack overflow) [2].
### 2. Kekurangan Rekursif<br/>
Rekursif biasanya bikin kode lebih singkat dan mudah dibaca, tapi butuh memori lebih banyak untuk menyimpan activation record dan variabel lokal, serta butuh waktu lebih lama untuk mengelola activation record tersebut [1]. Karena itu rekursif sebaiknya dipakai kalau penyelesaian iteratifnya sulit, efisiensinya masih memadai, atau kejelasan logika program lebih penting daripada efisiensi [1].

### B. Tree<br/>
Tree adalah struktur data non-linear, berbeda dengan list, stack, dan queue yang linear. Tree digambarkan sebagai graph tak berarah yang terhubung dan tidak mengandung sirkuit [1]. Tree bisa kosong (empty tree), hanya punya satu node tanpa pendahulu yang disebut root, dan semua node lain hanya punya satu node pendahulu [1].
### 1. Istilah pada Tree<br/>
Beberapa istilah pada tree antara lain parent dan child (node di atas dan di bawahnya langsung), sibling (node yang parent-nya sama), path (lintasan dari satu node ke node lain), degree (jumlah anak sebuah node), leaf (node yang tidak punya anak), internal node (node yang punya anak), dan height atau depth yaitu jumlah maksimum node dari root sampai ke ujung cabang [1].
### 2. Binary Tree dan Binary Search Tree<br/>
Binary tree adalah tree yang setiap node-nya maksimal hanya punya 2 anak, yaitu anak kiri dan anak kanan [1]. Jenis-jenisnya antara lain complete binary tree, extended binary tree, binary search tree, AVL tree, dan heap tree [1]. Binary Search Tree (BST) adalah binary tree yang terurut, semua anak kiri nilainya lebih kecil dari parent dan semua anak kanan nilainya lebih besar dari parent [1][3]. Karena terurut, pencarian di BST cukup membandingkan nilai yang dicari dengan node sekarang, lalu pindah ke kiri kalau lebih kecil atau ke kanan kalau lebih besar [3].

### C. Operasi pada Binary Search Tree<br/>
### 1. Insert<br/>
Kalau nilai yang dimasukkan lebih kecil dari node, nilai di-insert ke subtree kiri, kalau lebih besar di-insert ke subtree kanan. Proses ini diulang secara rekursif sampai ketemu posisi yang kosong (Nil) [1].
### 2. Search<br/>
Pencarian dimulai dari root. Pointer pindah ke anak kiri kalau nilai yang dicari lebih kecil, dan pindah ke anak kanan kalau lebih besar. Pencarian berhenti kalau nilainya ketemu atau pointer sudah menunjuk NULL [1].
### 3. Delete<br/>
Ada tiga kasus. Kalau node yang dihapus adalah leaf, node langsung dihapus. Kalau punya 1 anak, anaknya langsung menggantikan posisi node tersebut. Kalau punya 2 anak, node diganti dengan nilai terbesar dari subtree kiri atau nilai terkecil dari subtree kanan [1][3].
### 4. Most-Left dan Most-Right<br/>
Most-left adalah node paling kiri dalam tree, yaitu node dengan nilai terkecil, didapat dengan terus mengikuti anak kiri dari root. Most-right adalah node paling kanan yaitu node dengan nilai terbesar, didapat dengan terus mengikuti anak kanan [1].
### 5. Traversal<br/>
Traversal adalah cara mengunjungi semua node di tree. Pre-order mengunjungi root dulu lalu subtree kiri dan subtree kanan (R, T1, T2). In-order mengunjungi subtree kiri, root, lalu subtree kanan (T1, R, T2). Post-order mengunjungi subtree kiri, subtree kanan, lalu root (T1, T2, R) [1]. Pada BST, traversal in-order akan menghasilkan data yang terurut dari kecil ke besar [3].

## Guided
### GUIDE 01

### bst.h
```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif
```

### bst.cpp
```C+++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
    cout << endl;
}
```

### main.cpp
```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}
```

penjelasan singkat guided 1 : Di guided ini dibuat Binary Search Tree pakai pointer dengan menu. Tiap node (struct BST) isinya angka, pointer left, dan pointer right, sedangkan BinTree adalah pointer ke root. Tree kosong kalau root-nya Nil. insertNode jalan rekursif, kalau angkanya lebih kecil turun ke kiri, kalau lebih besar turun ke kanan, sampai ketemu posisi Nil, dan angka yang sudah ada nggak dimasukin lagi. searchByData nyari pakai while sambil nyatet parent, jadi kalau ketemu bisa nampilin parent, sibling, dan child-nya. preOrder, inOrder, dan postOrder nampilin isi tree secara rekursif dengan urutan root-kiri-kanan, kiri-root-kanan, dan kiri-kanan-root. deleteNode punya 4 kasus: leaf langsung dihapus, node dengan satu anak diganti anaknya, dan node dengan dua anak diganti successor (mostLeft dari subtree kanan). size ngitung jumlah node, height ngitung tinggi tree dengan tree kosong bernilai -1, dan deleteTree ngapus semua node secara post-order.

Waktu dicoba dengan insert 20, 10, 35, 5, 18, in-order hasilnya 5 - 10 - 18 - 20 - 35 yang udah urut. Search 10 nampilin parent 20, sibling 35, child kiri 5, dan child kanan 18. Size-nya 5, height-nya 2, mostleft 5, dan mostright 35. Waktu 20 dihapus, karena punya dua anak, posisinya diganti 35 sebagai successor-nya.


## UNGUIDED
### Unguided 1
### 1. Buatlah ADT Binary Search Tree menggunakan Linked list di dalam file "bstree.h" dengan infotype integer, address pointer to Node, Node (info, left, right), serta primitif alokasi, insertNode, findNode, dan printInorder. Buatlah implementasinya pada file "bstree.cpp" dan cobalah pada file "main.cpp".
### 2. Buatlah fungsi untuk menghitung jumlah node dengan fungsi hitungJumlahNode(root), hitungTotalInfo(root, start), dan hitungKedalaman(root, start).
### 3. Print tree secara pre-order dan post-order.

### bstree.h
```C++
#ifndef BSTREE_H_INCLUDED
#define BSTREE_H_INCLUDED

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

// soal 2
int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

// soal 3
void printPreorder(address root);
void printPostorder(address root);

#endif
```
### bstree.cpp
```C++
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    P->info = x;
    P->left = Nil;
    P->right = Nil;
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
    // kalau x sudah ada, tidak dimasukkan lagi
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }
    start = start + root->info;
    start = hitungTotalInfo(root->left, start);
    start = hitungTotalInfo(root->right, start);
    return start;
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    if (kiri > kanan) {
        return kiri;
    } else {
        return kanan;
    }
}

void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}
```
### main.cpp
```C++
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
```

### Output Unguided :
Output Latihan 1, 2, dan 3
![Screenshot Output Unguided Latihan 1, 2, dan 3](https://github.com/raysarahma/109082500167_Struktur-Data_Modul10/blob/main/output/output-unguided.png)

penjelasan unguided : Di unguided ini saya bikin ADT Binary Search Tree pakai linked list, dibagi jadi bstree.h, bstree.cpp, sama main.cpp. Node-nya punya info bertipe integer dan dua pointer yaitu left sama right, terus address adalah pointer ke Node. Latihan 1, 2, dan 3 saya jadikan satu ADT, jadi semua fungsi ada di bstree.h dan dipanggil dari satu main.cpp. Outputnya juga keluar sekaligus dalam sekali run, dan saya kasih judul "Latihan 1 & 2" sama "Latihan 3" biar kelihatan bagian mana hasil latihan yang mana. Di modul, main-nya manggil `InOrder(root)`, `hitungNode(root)`, dan `hitungTotal(root)`, padahal nama di soal `printInorder`, `hitungJumlahNode`, dan `hitungTotalInfo(root, start)`, jadi di main saya ganti pakai nama yang sesuai soal biar bisa dicompile.

Latihan 1: alokasi bikin node baru dengan left dan right Nil. insertNode pakai parameter `address &root` biar perubahan root kebawa keluar fungsi, terus secara rekursif turun ke kiri kalau x lebih kecil dan ke kanan kalau x lebih besar. Kalau x udah ada di tree, nggak dimasukin lagi, makanya angka 6 yang di-insert dua kali cuma muncul sekali. findNode nyari nilai x dengan cara yang sama dan ngembaliin address node-nya atau Nil kalau nggak ada. printInorder nampilin kiri, root, kanan, jadi hasilnya urut 1 - 2 - 3 - 4 - 5 - 6 - 7 - sesuai output di modul.

Latihan 2: hitungJumlahNode return 0 kalau root Nil, kalau nggak return 1 ditambah jumlah node kiri dan kanan, hasilnya 7. hitungTotalInfo pakai parameter start sebagai penampung jumlah, info tiap node ditambahin ke start lalu diterusin ke subtree kiri dan kanan, jadi total 1 + 2 + 3 + 4 + 5 + 6 + 7 = 28. hitungKedalaman nambahin start satu tiap turun satu level, terus ngambil nilai yang paling besar antara kiri dan kanan. Karena urutan insert-nya 1, 2, 6, 4, 5, 3, tree-nya jadi miring ke kanan dengan lintasan terpanjang 1 - 2 - 6 - 4 - 5 (atau 1 - 2 - 6 - 4 - 3), jadi kedalamannya 5. Hasil ini sama dengan output di modul.

Latihan 3: tree pada gambar modul root-nya 6, anaknya 4 dan 7, anak 4 adalah 2 dan 5, terus anak 2 adalah 1 dan 3. Tree ini saya bikin dengan insert berurutan 6, 4, 7, 2, 5, 1, 3. printPreorder nampilin root dulu baru kiri dan kanan, hasilnya 6 - 4 - 2 - 1 - 3 - 5 - 7. printPostorder nampilin kiri dan kanan dulu baru root, hasilnya 1 - 3 - 2 - 5 - 4 - 7 - 6. In-order juga saya tampilin buat ngecek, hasilnya 1 sampai 7 urut, berarti tree-nya udah bener sebagai BST.

## Kesimpulan
Dari praktikum modul 10 ini saya belajar bahwa rekursif adalah fungsi yang memanggil dirinya sendiri, dan wajib punya kondisi berhenti supaya pemanggilannya tidak terus-menerus. Rekursif bikin kode lebih singkat, tapi butuh memori lebih banyak karena tiap pemanggilan menyimpan activation record. Saya juga belajar tentang tree sebagai struktur data non-linear, khususnya Binary Search Tree, yaitu tree yang anak kirinya selalu lebih kecil dan anak kanannya selalu lebih besar dari parent. Hampir semua operasi pada BST seperti insert, search, menghitung jumlah node, total info, kedalaman, dan traversal bisa ditulis dengan rekursif karena setiap subtree juga merupakan tree. Dari unguided terlihat bahwa traversal in-order pada BST selalu menghasilkan data terurut, sedangkan pre-order dan post-order menghasilkan urutan yang berbeda tergantung posisi root. Selain itu, urutan insert sangat berpengaruh pada bentuk tree, misalnya data 1, 2, 6, 4, 5, 3 menghasilkan tree yang miring sehingga kedalamannya jadi 5 walaupun jumlah node-nya cuma 7.

## Referensi
[1] Telkom University. (2023). Modul 10 Tree (Bagian Pertama), Modul Praktikum Struktur Data. Fakultas Informatika, Telkom University.<br/> 
[2] GeeksforGeeks. (n.d.). Introduction to Recursion. Diakses melalui https://www.geeksforgeeks.org/introduction-to-recursion-2/.<br/> 
[3] GeeksforGeeks. (n.d.). Binary Search Tree. Diakses melalui https://www.geeksforgeeks.org/binary-search-tree-data-structure/.<br/>