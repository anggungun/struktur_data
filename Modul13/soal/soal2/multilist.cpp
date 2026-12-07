#include "multilist.h"

boolean ListEmpty(listinduk L) { return L.first == Nil; }
boolean ListEmptyAnak(listanak L) { return L.first == Nil; }

void CreateList(listinduk &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L) {
    L.first = Nil;
    L.last = Nil;
}

address alokasi(infotypeinduk X) {
    address P = new elemen_list_induk;
    if (P != Nil) {
        P->info = X;
        P->next = Nil;
        P->prev = Nil;
        CreateListAnak(P->lanak);
    }
    return P;
}

address_anak alokasiAnak(infotypeanak X) {
    address_anak P = new elemen_list_anak;
    if (P != Nil) {
        P->info = X;
        P->next = Nil;
        P->prev = Nil;
    }
    return P;
}

void dealokasi(address P) { delete P; }
void dealokasiAnak(address_anak P) { delete P; }

address findElm(listinduk L, infotypeinduk X) {
    address P = L.first;
    while (P != Nil && P->info != X) P = P->next;
    return P;
}

address_anak findElm(listanak L, infotypeanak X) {
    address_anak P = L.first;
    while (P != Nil && P->info != X) P = P->next;
    return P;
}

boolean fFindElm(listinduk L, address P) {
    address Q = L.first;
    while (Q != Nil) {
        if (Q == P) return true;
        Q = Q->next;
    }
    return false;
}

boolean fFindElmanak(listanak L, address_anak P) {
    address_anak Q = L.first;
    while (Q != Nil) {
        if (Q == P) return true;
        Q = Q->next;
    }
    return false;
}

address findBefore(listinduk L, address P) {
    if (P == Nil || P == L.first) return Nil;
    address Q = L.first;
    while (Q != Nil && Q->next != P) Q = Q->next;
    return Q;
}

address_anak findBeforeAnak(listanak L, infotypeinduk X, address_anak P) {
    (void)X;
    if (P == Nil || P == L.first) return Nil;
    address_anak Q = L.first;
    while (Q != Nil && Q->next != P) Q = Q->next;
    return Q;
}

void insertFirst(listinduk &L, address P) {
    if (P == Nil) return;
    P->prev = Nil;
    P->next = L.first;
    if (L.first != Nil) L.first->prev = P;
    else L.last = P;
    L.first = P;
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (P == Nil || Prec == Nil || !fFindElm(L, Prec)) return;
    P->prev = Prec;
    P->next = Prec->next;
    if (Prec->next != Nil) Prec->next->prev = P;
    else L.last = P;
    Prec->next = P;
}

void insertLast(listinduk &L, address P) {
    if (P == Nil) return;
    if (ListEmpty(L)) insertFirst(L, P);
    else {
        P->prev = L.last;
        P->next = Nil;
        L.last->next = P;
        L.last = P;
    }
}

void insertFirstAnak(listanak &L, address_anak P) {
    if (P == Nil) return;
    P->prev = Nil;
    P->next = L.first;
    if (L.first != Nil) L.first->prev = P;
    else L.last = P;
    L.first = P;
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) {
    if (P == Nil || Prec == Nil || !fFindElmanak(L, Prec)) return;
    P->prev = Prec;
    P->next = Prec->next;
    if (Prec->next != Nil) Prec->next->prev = P;
    else L.last = P;
    Prec->next = P;
}

void insertLastAnak(listanak &L, address_anak P) {
    if (P == Nil) return;
    if (ListEmptyAnak(L)) insertFirstAnak(L, P);
    else {
        P->prev = L.last;
        P->next = Nil;
        L.last->next = P;
        L.last = P;
    }
}

void delFirst(listinduk &L, address &P) {
    P = L.first;
    if (P == Nil) return;
    L.first = P->next;
    if (L.first != Nil) L.first->prev = Nil;
    else L.last = Nil;
    P->next = Nil;
    P->prev = Nil;
}

void delLast(listinduk &L, address &P) {
    P = L.last;
    if (P == Nil) return;
    L.last = P->prev;
    if (L.last != Nil) L.last->next = Nil;
    else L.first = Nil;
    P->next = Nil;
    P->prev = Nil;
}

void delAfter(listinduk &L, address &P, address Prec) {
    P = Nil;
    if (Prec == Nil || !fFindElm(L, Prec) || Prec->next == Nil) return;
    P = Prec->next;
    Prec->next = P->next;
    if (P->next != Nil) P->next->prev = Prec;
    else L.last = Prec;
    P->next = Nil;
    P->prev = Nil;
}

void delFirstAnak(listanak &L, address_anak &P) {
    P = L.first;
    if (P == Nil) return;
    L.first = P->next;
    if (L.first != Nil) L.first->prev = Nil;
    else L.last = Nil;
    P->next = Nil;
    P->prev = Nil;
}

void delLastAnak(listanak &L, address_anak &P) {
    P = L.last;
    if (P == Nil) return;
    L.last = P->prev;
    if (L.last != Nil) L.last->next = Nil;
    else L.first = Nil;
    P->next = Nil;
    P->prev = Nil;
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    P = Nil;
    if (Prec == Nil || !fFindElmanak(L, Prec) || Prec->next == Nil) return;
    P = Prec->next;
    Prec->next = P->next;
    if (P->next != Nil) P->next->prev = Prec;
    else L.last = Prec;
    P->next = Nil;
    P->prev = Nil;
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);
    if (P == Nil) return;
    if (P == L.first) delFirstAnak(L, P);
    else if (P == L.last) delLastAnak(L, P);
    else {
        address_anak Prec = P->prev;
        delAfterAnak(L, P, Prec);
    }
    dealokasiAnak(P);
}

void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);
    if (P == Nil) return;
    address_anak A;
    while (!ListEmptyAnak(P->lanak)) {
        delFirstAnak(P->lanak, A);
        dealokasiAnak(A);
    }
    if (P == L.first) delFirst(L, P);
    else if (P == L.last) delLast(L, P);
    else {
        address Prec = P->prev;
        delAfter(L, P, Prec);
    }
    dealokasi(P);
}

void printInfoAnak(listanak Lanak) {
    address_anak P = Lanak.first;
    while (P != Nil) {
        cout << P->info;
        if (P->next != Nil) cout << ", ";
        P = P->next;
    }
}

void printInfo(list L) {
    address P = L.first;
    while (P != Nil) {
        cout << "Induk " << P->info << " -> Anak: ";
        if (ListEmptyAnak(P->lanak)) cout << "(kosong)";
        else printInfoAnak(P->lanak);
        cout << endl;
        P = P->next;
    }
}

int nbList(list L) {
    int jumlah = 0;
    address P = L.first;
    while (P != Nil) { jumlah++; P = P->next; }
    return jumlah;
}

int nbListAnak(listanak Lanak) {
    int jumlah = 0;
    address_anak P = Lanak.first;
    while (P != Nil) { jumlah++; P = P->next; }
    return jumlah;
}

void delAll(listinduk &L) {
    address P;
    while (!ListEmpty(L)) {
        delFirst(L, P);
        address_anak A;
        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, A);
            dealokasiAnak(A);
        }
        dealokasi(P);
    }
}
