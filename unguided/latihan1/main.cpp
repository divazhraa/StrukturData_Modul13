#include "multilist.h"

int main() {
    listinduk L;
    CreateList(L);

    // Tambah elemen induk (10, 20, 30)
    address P1 = alokasi(10);
    address P2 = alokasi(30);
    address P3 = alokasi(20);
    insertFirst(L, P1);
    insertLast(L, P2);
    insertAfter(L, P3, P1);

    // Tambah elemen anak ke masing-masing induk
    insertFirstAnak(P1->lanak, alokasiAnak(101));
    insertLastAnak(P1->lanak, alokasiAnak(103));
    insertAfterAnak(P1->lanak, alokasiAnak(102), P1->lanak.first);

    insertLastAnak(P3->lanak, alokasiAnak(201));
    insertLastAnak(P3->lanak, alokasiAnak(202));

    insertFirstAnak(P2->lanak, alokasiAnak(301));

    cout << "=== Kondisi Awal Multi Linked List ===" << endl;
    printInfo(L);
    cout << "Jumlah Induk: " << nbList(L) << endl;
    cout << "Jumlah Anak Induk 10: " << nbListAnak(P1->lanak) << endl << endl;

    // Hapus anak 102 pada induk 10 dan hapus induk 20 beserta anaknya
    delPAnak(P1->lanak, 102);
    delP(L, 20);

    cout << "=== Setelah Penghapusan Anak 102 & Induk 20 ===" << endl;
    printInfo(L);
    cout << "Jumlah Induk: " << nbList(L) << endl << endl;

    // Hapus seluruh list
    delAll(L);
    cout << "=== Setelah delAll ===" << endl;
    printInfo(L);

    return 0;
}