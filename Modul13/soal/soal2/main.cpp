#include "multilist.h"

int main() {
    listinduk L;
    address I1, I2, I3;
    address_anak A;

    CreateList(L);

    I1 = alokasi(1);
    I2 = alokasi(2);
    I3 = alokasi(3);
    insertLast(L, I1);
    insertLast(L, I2);
    insertLast(L, I3);

    insertLastAnak(I1->lanak, alokasiAnak(101));
    insertLastAnak(I1->lanak, alokasiAnak(102));
    insertLastAnak(I2->lanak, alokasiAnak(201));
    insertLastAnak(I2->lanak, alokasiAnak(202));
    insertLastAnak(I3->lanak, alokasiAnak(301));

    cout << "Multi Linked List awal:" << endl;
    printInfo(L);
    cout << "Jumlah induk: " << nbList(L) << endl;
    cout << "Jumlah anak pada induk 1: " << nbListAnak(I1->lanak) << endl;

    delPAnak(I1->lanak, 101);
    cout << endl << "Setelah menghapus anak 101:" << endl;
    printInfo(L);

    delP(L, 2);
    cout << endl << "Setelah menghapus induk 2 beserta anaknya:" << endl;
    printInfo(L);

    A = findElm(I3->lanak, 301);
    cout << endl << "Pencarian anak 301 pada induk 3: "
         << (A != Nil ? "ditemukan" : "tidak ditemukan") << endl;

    delAll(L);
    cout << "Jumlah induk setelah delAll: " << nbList(L) << endl;
    return 0;
}
