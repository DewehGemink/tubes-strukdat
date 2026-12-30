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

    judul("TUGAS BESAR STRUKTUR DATA - TOPIK 12");
    cout << "Kelas IF-05-04" << endl;
    cout << "1. I Made Diksatya Wilwadarma (108072500069)" << endl;
    cout << "2. Razan Mahardhika (108072500084)" << endl;
    cout << "3. Ilman Baruna (108072500147)" << endl;
    jeda();

    menuUtama(LD, LP, LK, root);

    hapusSemua(LD, LP, LK, root);
    cout << endl << "Terima kasih." << endl;
    return 0;
}
