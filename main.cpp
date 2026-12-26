#include "menu.h"

int main() {
    ListDokter LD;
    ListPasien LP;
    ListKonsultasi LK;
    adrNode root;

    createListDokter(LD);
    createListPasien(LP);
    createListKonsultasi(LK);
    createTree(root);

    menuUtama(LD, LP, LK, root);

    hapusSemua(LD, LP, LK, root);
    cout << endl << "Terima kasih." << endl;
    return 0;
}
