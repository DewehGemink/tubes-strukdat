#include "bst.h"

void createTree(adrNode &root) {
    root = nullptr;
}

adrNode createNode(adrPasien p) {
    adrNode n = new Node;
    n->info.noRM = p->info.noRM;
    n->info.pasien = p;
    n->left = nullptr;
    n->right = nullptr;
    return n;
}

void insertNode(adrNode &root, adrNode p) {
    if (root == nullptr) {
        root = p;
    } else if (p->info.noRM < root->info.noRM) {
        insertNode(root->left, p);
    } else {
        insertNode(root->right, p);
    }
}

adrNode searchNode(adrNode root, int noRM) {
    if (root == nullptr || root->info.noRM == noRM) {
        return root;
    } else if (noRM < root->info.noRM) {
        return searchNode(root->left, noRM);
    } else {
        return searchNode(root->right, noRM);
    }
}

adrNode getMinNode(adrNode root) {
    adrNode p = root;
    while (p != nullptr && p->left != nullptr) {
        p = p->left;
    }
    return p;
}

adrNode getMaxNode(adrNode root) {
    adrNode p = root;
    while (p != nullptr && p->right != nullptr) {
        p = p->right;
    }
    return p;
}

void deleteNode(adrNode &root, int noRM) {
    adrNode hapus, pengganti;
    if (root != nullptr) {
        if (noRM < root->info.noRM) {
            deleteNode(root->left, noRM);
        } else if (noRM > root->info.noRM) {
            deleteNode(root->right, noRM);
        } else if (root->left != nullptr && root->right != nullptr) {
            pengganti = getMinNode(root->right);
            root->info = pengganti->info;
            deleteNode(root->right, pengganti->info.noRM);
        } else {
            hapus = root;
            if (root->left != nullptr) {
                root = root->left;
            } else {
                root = root->right;
            }
            delete hapus;
        }
    }
}

int heightTree(adrNode root) {
    int kiri, kanan, hasil = -1;
    if (root != nullptr) {
        kiri = heightTree(root->left);
        kanan = heightTree(root->right);
        if (kiri > kanan) {
            hasil = kiri + 1;
        } else {
            hasil = kanan + 1;
        }
    }
    return hasil;
}

int countNode(adrNode root) {
    int hasil = 0;
    if (root != nullptr) {
        hasil = 1 + countNode(root->left) + countNode(root->right);
    }
    return hasil;
}

void printInOrder(adrNode root) {
    if (root != nullptr) {
        printInOrder(root->left);
        printPasien(root->info.pasien);
        printInOrder(root->right);
    }
}

void printPreOrder(adrNode root) {
    if (root != nullptr) {
        printPasien(root->info.pasien);
        printPreOrder(root->left);
        printPreOrder(root->right);
    }
}

void printPostOrder(adrNode root) {
    if (root != nullptr) {
        printPostOrder(root->left);
        printPostOrder(root->right);
        printPasien(root->info.pasien);
    }
}

void printBentukPohon(adrNode root, int level) {
    if (root != nullptr) {
        printBentukPohon(root->right, level + 1);
        cout << string(level * 8, ' ') << "[" << root->info.noRM << "]" << endl;
        printBentukPohon(root->left, level + 1);
    }
}

void deleteTree(adrNode &root) {
    if (root != nullptr) {
        deleteTree(root->left);
        deleteTree(root->right);
        delete root;
        root = nullptr;
    }
}
