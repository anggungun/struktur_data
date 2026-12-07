#include <iostream>
#include "circularlist.h"
using namespace std;

void createList(List &L) {
    L.First = Nil;
}

address alokasi(infotype x) {
    address P = new ElmList;
    if (P != Nil) {
        P->info = x;
        P->next = Nil;
    }
    return P;
}

void dealokasi(address &P) {
    delete P;
    P = Nil;
}

void insertFirst(List &L, address P) {
    if (P == Nil) return;
    if (L.First == Nil) {
        L.First = P;
        P->next = Nil;
    } else {
        P->next = L.First;
        L.First = P;
    }
}

void insertAfter(List &L, address Prec, address P) {
    if (Prec == Nil || P == Nil) return;
    address Q = L.First;
    while (Q != Nil && Q != Prec) Q = Q->next;
    if (Q != Nil) {
        P->next = Prec->next;
        Prec->next = P;
    }
}

void insertLast(List &L, address P) {
    if (P == Nil) return;
    if (L.First == Nil) {
        insertFirst(L, P);
    } else {
        address Q = L.First;
        while (Q->next != Nil) Q = Q->next;
        Q->next = P;
        P->next = Nil;
    }
}

void deleteFirst(List &L, address &P) {
    P = L.First;
    if (P != Nil) {
        L.First = P->next;
        P->next = Nil;
    }
}

void deleteAfter(List &L, address Prec, address &P) {
    P = Nil;
    if (Prec == Nil) return;
    address Q = L.First;
    while (Q != Nil && Q != Prec) Q = Q->next;
    if (Q != Nil && Prec->next != Nil) {
        P = Prec->next;
        Prec->next = P->next;
        P->next = Nil;
    }
}

void deleteLast(List &L, address &P) {
    P = Nil;
    if (L.First == Nil) return;
    if (L.First->next == Nil) {
        deleteFirst(L, P);
    } else {
        address Q = L.First;
        while (Q->next->next != Nil) Q = Q->next;
        P = Q->next;
        Q->next = Nil;
    }
}

address findElm(List L, infotype x) {
    address P = L.First;
    while (P != Nil) {
        if (P->info.nim == x.nim) return P;
        P = P->next;
    }
    return Nil;
}

void printInfo(List L) {
    address P = L.First;
    while (P != Nil) {
        cout << "Nama: " << P->info.nama
             << " | NIM: " << P->info.nim
             << " | Jenis Kelamin: " << P->info.jenis_kelamin
             << " | IPK: " << P->info.ipk << endl;
        P = P->next;
    }
}
