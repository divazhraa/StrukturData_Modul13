#include "multilist.h"

// Pengecekan apakah list kosong
bool ListEmpty(listinduk L)
{
    return (L.first == Nil && L.last == Nil);
}

bool ListEmptyAnak(listanak L)
{
    return (L.first == Nil && L.last == Nil);
}

// Pembuatan list kosong
void CreateList(listinduk &L)
{
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L)
{
    L.first = Nil;
    L.last = Nil;
}

// Manajemen memori
address alokasi(infotypeinduk P)
{
    address Q = new elemen_list_induk;
    Q->info = P;
    CreateListAnak(Q->lanak);
    Q->next = Nil;
    Q->prev = Nil;
    return Q;
}

address_anak alokasiAnak(infotypeanak P)
{
    address_anak Q = new elemen_list_anak;
    Q->info = P;
    Q->next = Nil;
    Q->prev = Nil;
    return Q;
}

void dealokasi(address P)
{
    delete P;
}

void dealokasiAnak(address_anak P)
{
    delete P;
}

// Pencarian sebuah elemen list
address findElm(listinduk L, infotypeinduk X)
{
    address P = L.first;
    while (P != Nil)
    {
        if (P->info == X)
        {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

address_anak findElm(listanak Lanak, infotypeanak X)
{
    address_anak P = Lanak.first;
    while (P != Nil)
    {
        if (P->info == X)
        {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

bool fFindElm(listinduk L, address P)
{
    address Q = L.first;
    while (Q != Nil)
    {
        if (Q == P)
        {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

bool fFindElmanak(listanak Lanak, address_anak P)
{
    address_anak Q = Lanak.first;
    while (Q != Nil)
    {
        if (Q == P)
        {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

address findBefore(listinduk L, address P)
{
    if (ListEmpty(L) || P == Nil || P == L.first)
    {
        return Nil;
    }
    return P->prev;
}

address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P)
{
    (void)X;
    if (ListEmptyAnak(Lanak) || P == Nil || P == Lanak.first)
    {
        return Nil;
    }
    return P->prev;
}

// Penambahan elemen induk
void insertFirst(listinduk &L, address P)
{
    if (ListEmpty(L))
    {
        L.first = P;
        L.last = P;
    }
    else
    {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfter(listinduk &L, address P, address Prec)
{
    if (Prec != Nil)
    {
        if (Prec == L.last)
        {
            insertLast(L, P);
        }
        else
        {
            P->next = Prec->next;
            P->prev = Prec;
            Prec->next->prev = P;
            Prec->next = P;
        }
    }
}

void insertLast(listinduk &L, address P)
{
    if (ListEmpty(L))
    {
        L.first = P;
        L.last = P;
    }
    else
    {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

// Penambahan elemen anak
void insertFirstAnak(listanak &L, address_anak P)
{
    if (ListEmptyAnak(L))
    {
        L.first = P;
        L.last = P;
    }
    else
    {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec)
{
    if (Prec != Nil)
    {
        if (Prec == L.last)
        {
            insertLastAnak(L, P);
        }
        else
        {
            P->next = Prec->next;
            P->prev = Prec;
            Prec->next->prev = P;
            Prec->next = P;
        }
    }
}

void insertLastAnak(listanak &L, address_anak P)
{
    if (ListEmptyAnak(L))
    {
        L.first = P;
        L.last = P;
    }
    else
    {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

// Penghapusan elemen induk
void delFirst(listinduk &L, address &P)
{
    if (!ListEmpty(L))
    {
        P = L.first;
        if (L.first == L.last)
        {
            L.first = Nil;
            L.last = Nil;
        }
        else
        {
            L.first = P->next;
            L.first->prev = Nil;
            P->next = Nil;
        }
    }
}

void delLast(listinduk &L, address &P)
{
    if (!ListEmpty(L))
    {
        P = L.last;
        if (L.first == L.last)
        {
            L.first = Nil;
            L.last = Nil;
        }
        else
        {
            L.last = P->prev;
            L.last->next = Nil;
            P->prev = Nil;
        }
    }
}

void delAfter(listinduk &L, address &P, address Prec)
{
    if (!ListEmpty(L) && Prec != Nil && Prec->next != Nil)
    {
        P = Prec->next;
        if (P == L.last)
        {
            delLast(L, P);
        }
        else
        {
            Prec->next = P->next;
            P->next->prev = Prec;
            P->next = Nil;
            P->prev = Nil;
        }
    }
}

void delP(listinduk &L, infotypeinduk X)
{
    address P = findElm(L, X);
    if (P != Nil)
    {
        address_anak PA;
        while (!ListEmptyAnak(P->lanak))
        {
            delFirstAnak(P->lanak, PA);
            dealokasiAnak(PA);
        }
        address dihapus;
        if (P == L.first)
        {
            delFirst(L, dihapus);
        }
        else if (P == L.last)
        {
            delLast(L, dihapus);
        }
        else
        {
            delAfter(L, dihapus, P->prev);
        }
        dealokasi(dihapus);
    }
}

// Penghapusan elemen anak
void delFirstAnak(listanak &L, address_anak &P)
{
    if (!ListEmptyAnak(L))
    {
        P = L.first;
        if (L.first == L.last)
        {
            L.first = Nil;
            L.last = Nil;
        }
        else
        {
            L.first = P->next;
            L.first->prev = Nil;
            P->next = Nil;
        }
    }
}

void delLastAnak(listanak &L, address_anak &P)
{
    if (!ListEmptyAnak(L))
    {
        P = L.last;
        if (L.first == L.last)
        {
            L.first = Nil;
            L.last = Nil;
        }
        else
        {
            L.last = P->prev;
            L.last->next = Nil;
            P->prev = Nil;
        }
    }
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec)
{
    if (!ListEmptyAnak(L) && Prec != Nil && Prec->next != Nil)
    {
        P = Prec->next;
        if (P == L.last)
        {
            delLastAnak(L, P);
        }
        else
        {
            Prec->next = P->next;
            P->next->prev = Prec;
            P->next = Nil;
            P->prev = Nil;
        }
    }
}

void delPAnak(listanak &L, infotypeanak X)
{
    address_anak P = findElm(L, X);
    if (P != Nil)
    {
        address_anak dihapus;
        if (P == L.first)
        {
            delFirstAnak(L, dihapus);
        }
        else if (P == L.last)
        {
            delLastAnak(L, dihapus);
        }
        else
        {
            delAfterAnak(L, dihapus, P->prev);
        }
        dealokasiAnak(dihapus);
    }
}

// Proses semua elemen list
void printInfo(listinduk L)
{
    if (ListEmpty(L))
    {
        cout << "List Induk Kosong" << endl;
    }
    else
    {
        address P = L.first;
        while (P != Nil)
        {
            cout << "Induk : " << P->info << " -> Anak : ";
            printInfoAnak(P->lanak);
            P = P->next;
        }
    }
}

int nbList(listinduk L)
{
    int count = 0;
    address P = L.first;
    while (P != Nil)
    {
        count++;
        P = P->next;
    }
    return count;
}

void printInfoAnak(listanak Lanak)
{
    if (ListEmptyAnak(Lanak))
    {
        cout << "(kosong)";
    }
    else
    {
        address_anak P = Lanak.first;
        while (P != Nil)
        {
            cout << P->info << " ";
            P = P->next;
        }
    }
    cout << endl;
}

int nbListAnak(listanak Lanak)
{
    int count = 0;
    address_anak P = Lanak.first;
    while (P != Nil)
    {
        count++;
        P = P->next;
    }
    return count;
}

// Hapus semua elemen list induk beserta anaknya
void delAll(listinduk &L)
{
    address P;
    address_anak PA;
    while (!ListEmpty(L))
    {
        delFirst(L, P);
        while (!ListEmptyAnak(P->lanak))
        {
            delFirstAnak(P->lanak, PA);
            dealokasiAnak(PA);
        }
        dealokasi(P);
    }
}