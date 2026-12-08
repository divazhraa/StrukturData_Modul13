#include "circularlist.h"

void CreateList(List &L)
{
    L.First = Nil;
}

void createList(List &L)
{
    CreateList(L);
}

address alokasi(infotype x)
{
    address P = new ElmList;
    P->info = x;
    P->next = Nil;
    return P;
}

void dealokasi(address &P)
{
    delete P;
    P = Nil;
}

void insertFirst(List &L, address P)
{
    if (L.First == Nil)
    {
        L.First = P;
        P->next = L.First;
    }
    else
    {
        address last = L.First;
        while (last->next != L.First)
        {
            last = last->next;
        }
        P->next = L.First;
        last->next = P;
        L.First = P;
    }
}

void insertAfter(List &L, address Prec, address P)
{
    (void)L;
    if (Prec != Nil && P != Nil)
    {
        P->next = Prec->next;
        Prec->next = P;
    }
}

void insertLast(List &L, address P)
{
    if (L.First == Nil)
    {
        L.First = P;
        P->next = L.First;
    }
    else
    {
        address last = L.First;
        while (last->next != L.First)
        {
            last = last->next;
        }
        last->next = P;
        P->next = L.First;
    }
}

void deleteFirst(List &L, address &P)
{
    if (L.First != Nil)
    {
        P = L.First;
        if (L.First->next == L.First)
        {
            L.First = Nil;
        }
        else
        {
            address last = L.First;
            while (last->next != L.First)
            {
                last = last->next;
            }
            L.First = P->next;
            last->next = L.First;
        }
        P->next = Nil;
    }
}

void deleteAfter(List &L, address Prec, address &P)
{
    if (L.First != Nil && Prec != Nil)
    {
        P = Prec->next;
        if (P == L.First && P->next == L.First)
        {
            L.First = Nil;
        }
        else
        {
            if (P == L.First)
            {
                L.First = P->next;
            }
            Prec->next = P->next;
        }
        P->next = Nil;
    }
}

void deleteLast(List &L, address &P)
{
    if (L.First != Nil)
    {
        if (L.First->next == L.First)
        {
            P = L.First;
            L.First = Nil;
        }
        else
        {
            address prev = Nil;
            address last = L.First;
            while (last->next != L.First)
            {
                prev = last;
                last = last->next;
            }
            P = last;
            prev->next = L.First;
        }
        P->next = Nil;
    }
}

address findElm(List L, infotype x)
{
    if (L.First == Nil)
    {
        return Nil;
    }
    address P = L.First;
    do
    {
        if (P->info.nim == x.nim)
        {
            return P;
        }
        P = P->next;
    } while (P != L.First);
    return Nil;
}

void printInfo(List L)
{
    if (L.First != Nil)
    {
        address P = L.First;
        do
        {
            cout << "Nama : " << P->info.nama << endl;
            cout << "NIM  : " << P->info.nim << endl;
            cout << "L/P  : " << P->info.jenis_kelamin << endl;
            cout << "IPK  : " << P->info.ipk << endl
                 << endl;
            P = P->next;
        } while (P != L.First);
    }
}