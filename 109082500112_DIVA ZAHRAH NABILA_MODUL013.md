# <h1 align="center">Laporan Praktikum Modul 13 - MULTI LINKED LIST- ... </h1>
<p align="center">[Diva Zahrah Nabila] - [109082500112]</p>

## Unguided 

# Dasar Teori 
## 1. Pengertian Multi Linked List (MLL)
## Multi Linked List (MLL) adalah struktur data dinamis yang terdiri atas sekumpulan linked list berbeda yang saling terhubung satu sama lain untuk merepresentasikan relasi hierarkis antar data. Dalam implementasi umumnya, struktur ini dibagi menjadi dua tingkatan utama, yaitu List Induk (Parent List) sebagai daftar utama dan List Anak (Child List) sebagai daftar turunan yang dimiliki oleh masing-masing elemen induk. Setiap simpul (node) pada list induk menyimpan informasi utama sekaligus memiliki penunjuk (pointer) ke elemen pertama dan terakhir pada list anaknya, sehingga satu elemen induk dapat menampung banyak elemen anak secara dinamis.

## 2. Operasi Dasar pada Multi Linked ListPengelolaan data pada Multi Linked List bergantung pada hubungan antara simpul induk dan simpul anak:   
## - Insert Induk dan Insert Anak: Penyisipan elemen pada list induk menerapkan prinsip penyisipan linked list pada umumnya (insert first, insert after, maupun insert last). Sementara itu, untuk menyisipkan elemen baru ke dalam list anak (insert anak), program harus mencari dan menunjuk simpul induknya terlebih dahulu sebelum menempatkan simpul anak tersebut di awal, tengah, atau akhir list anak milik induk yang bersangkutan.
## - Delete Anak dan Delete Induk: Penghapusan elemen anak dilakukan dengan menelusuri simpul induknya terlebih dahulu untuk menemukan lokasi anak yang akan dihapus lalu menyambung kembali pointer di sekitarnya. Adapun pada penghapusan elemen induk (delete induk), seluruh simpul anak yang terhubung dengan induk tersebut wajib dihapus dan didealokasi dari memori terlebih dahulu sebelum simpul induknya dihapus agar tidak terjadi kebocoran memori (memory leak).

## 3. Circular Linked List
## Circular Linked List adalah variasi linked list di mana simpul terakhir tidak menunjuk ke NULL (Nil), melainkan menunjuk kembali ke simpul pertama (First) sehingga membentuk rangkaian pointer melingkar tanpa ujung. Pada Circular Singly Linked List, penelusuran elemen dimulai dari First dan berhenti ketika pointer penelusur kembali menunjuk ke First, sehingga setiap operasi penyisipan maupun penghapusan pada posisi awal (First) atau akhir harus selalu memperbarui pointer next dari simpul terakhir agar lingkaran tetap terhubung.

# GUIDED 
### mll.h: 

```cpp
#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

struct DataMakanan
{
    string idMakanan;
    string namaMakanan;
    float harga;
};

struct KategoriMakanan
{
    string idKategori;
    string namaKategori;
};

typedef struct nodeParent *NodeParent;
typedef struct nodeChild *NodeChild;

struct nodeChild
{
    DataMakanan isidata;
    NodeChild next;
    NodeChild prev;
};

struct listAnak
{
    NodeChild first;
    NodeChild last;
};

struct nodeParent
{
    KategoriMakanan isidata;
    NodeParent next;
    NodeParent prev;
    listAnak L_Anak;
};

struct listInduk
{
    NodeParent first;
    NodeParent last;
};

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk);
bool isEmptyAnak(listAnak LAnak);
void createListInduk(listInduk &LInduk);
void createListAnak(listAnak &LAnak);

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga);
void dealokasiNodeChild(NodeChild &nodeAnak);
void dealokasiNodeParent(NodeParent &nodeInduk);

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent);
void deleteFirstParent(listInduk &LInduk);
void deleteLastParent(listInduk &LInduk);
void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev);
void findParentByID(listInduk &LInduk, string IDCari);
void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori);

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild);
void deleteFirstChild(listAnak &LAnak);
void deleteLastChild(listAnak &LAnak);
void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev);
void findChildByID(listInduk &LInduk, string IDCari);
void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga);

// operasi print
void printStrukturMLL(listInduk &LInduk);
void printListInduk(listInduk &LInduk);
void printListAnak(listInduk &LInduk, NodeParent nodeInduk);

// operasi hapus list
void hapusListInduk(listInduk &LInduk);
void hapusListAnak(listAnak &LAnak);

#endif
```

### mll.cpp:
```cpp
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk)
{
    if (LInduk.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isEmptyAnak(listAnak LAnak)
{
    if (LAnak.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createListInduk(listInduk &LInduk)
{
    LInduk.first = LInduk.last = NULL;
}

void createListAnak(listAnak &LAnak)
{
    LAnak.first = LAnak.last = NULL;
}

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori)
{
    NodeParent nodeBaruParent = new nodeParent;
    nodeBaruParent->isidata.idKategori = idKategori;
    nodeBaruParent->isidata.namaKategori = namaKategori;
    nodeBaruParent->next = NULL;
    nodeBaruParent->prev = NULL;
    createListAnak(nodeBaruParent->L_Anak);
    return nodeBaruParent;
}

NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga)
{
    NodeChild nodeBaruChild = new nodeChild;
    nodeBaruChild->isidata.idMakanan = idMakanan;
    nodeBaruChild->isidata.namaMakanan = namaMakanan;
    nodeBaruChild->isidata.harga = harga;
    nodeBaruChild->next = NULL;
    nodeBaruChild->prev = NULL;
    return nodeBaruChild;
}

void dealokasiNodeChild(NodeChild &nodeAnak)
{
    if (nodeAnak != NULL)
    {
        nodeAnak->next = nodeAnak->prev = NULL;
        delete nodeAnak;
        nodeAnak = NULL;
    }
}

void dealokasiNodeParent(NodeParent &nodeInduk)
{
    if (nodeInduk != NULL)
    {
        nodeInduk->next = nodeInduk->prev = NULL;
        delete nodeInduk;
        nodeInduk = NULL;
    }
}

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->next = LInduk.first;
        LInduk.first->prev = nodeBaruParent;
        LInduk.first = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan pertama di list Induk!" << endl;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->prev = LInduk.last;
        LInduk.last->next = nodeBaruParent;
        LInduk.last = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan terakhir di list Induk!" << endl;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent)
{
    if (nodePrevParent == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevParent == LInduk.last)
        {
            insertLastParent(LInduk, nodeBaruParent);
            return;
        }
        else
        {
            nodeBaruParent->next = nodePrevParent->next;
            nodeBaruParent->prev = nodePrevParent;
            (nodePrevParent->next)->prev = nodeBaruParent;
            nodePrevParent->next = nodeBaruParent;
            cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam list induk setelah node parent " << nodePrevParent->isidata.namaKategori << endl;
        }
    }
}

void deleteFirstParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.first;
        if (LInduk.first == LInduk.last)
        { // KASUS KHUSUS 1 ELEMEN
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.first = LInduk.first->next;
            LInduk.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node pertama list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteLastParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.last;
        if (LInduk.first == LInduk.last)
        {
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.last = LInduk.last->prev;
            nodeHapus->prev = NULL;
            LInduk.last->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node terakhir list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeParent nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LInduk.last = nodePrev;
            }
            nodeHapus->next = NULL;
            if (nodeHapus->L_Anak.first != NULL)
            {
                hapusListAnak(nodeHapus->L_Anak);
            }
            dealokasiNodeParent(nodeHapus);
            cout << "Node parent setelah node " << nodePrev->isidata.namaKategori << " berhasil dihapus beserta anak-anaknya!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findParentByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        int index = 1;
        int ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                cout << "Data ID parent ditemukan pada list induk posisi ke-" << index << "!" << endl;
                cout << "ID : " << nodeBantu->isidata.idKategori << endl;
                cout << "Posisi dalam list induk : posisi ke-" << index << endl;
                cout << "Nama Kategori : " << nodeBantu->isidata.namaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
                index++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID parent tidak ditemukan didalam list induk!" << endl;
        }
    }
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        bool ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                // Proses Update
                nodeBantu->isidata.namaKategori = newNamaKategori;
                cout << "Update Parent Berhasil!" << endl;
                cout << "Node parent dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                cout << "Nama Kategori baru  : " << newNamaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
            }
        }
        if (!ketemu)
        {
            cout << "Parent dengan ID " << IDCari << " tidak ditemukan" << endl;
        }
    }
}

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->next = LAnak.first;
        LAnak.first->prev = nodeBaruChild;
        LAnak.first = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan pertama di list Anak!" << endl;
}

void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->prev = LAnak.last;
        LAnak.last->next = nodeBaruChild;
        LAnak.last = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan terakhir di list Anak!" << endl;
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild)
{
    if (nodePrevChild == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevChild == LAnak.last)
        {
            insertLastChild(LAnak, nodeBaruChild);
            return;
        }
        else
        {
            nodeBaruChild->next = nodePrevChild->next;
            nodeBaruChild->prev = nodePrevChild;
            (nodePrevChild->next)->prev = nodeBaruChild;
            nodePrevChild->next = nodeBaruChild;
            cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam list anak setelah node child " << nodePrevChild->isidata.namaMakanan << endl;
        }
    }
}

void deleteFirstChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.first;
        if (LAnak.first == LAnak.last)
        { // KASUS KHUSUS 1 ELEMEN
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.first = LAnak.first->next;
            LAnak.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node pertama list anak berhasil dihapus!" << endl;
    }
}

void deleteLastChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.last;
        if (LAnak.first == LAnak.last)
        {
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.last = LAnak.last->prev;
            nodeHapus->prev = NULL;
            LAnak.last->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node terakhir list anak berhasil dihapus!" << endl;
    }
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeChild nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LAnak.last = nodePrev;
            }
            nodeHapus->next = NULL;
            dealokasiNodeChild(nodeHapus);
            cout << "Node child setelah node " << nodePrev->isidata.namaMakanan << " berhasil dihapus!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findChildByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        int ketemu = false;
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            int indexChild = 1;
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    cout << "Data ID child ditemukan pada list anak dari node parent " << nodeBantuParent->isidata.namaKategori << " pada posisi ke-" << indexChild << "!" << endl;
                    cout << "--- Data Child ---" << endl;
                    cout << "ID Child : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "Posisi dalam list anak : posisi ke-" << indexChild << endl;
                    cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                    cout << "---------------------------" << endl;
                    cout << "--- Data Parent ---" << endl;
                    cout << "ID Parent : " << nodeBantuParent->isidata.idKategori << endl;
                    cout << "Posisi dalam list induk : posisi ke-" << indexParent << endl;
                    cout << "Nama kategori : " << nodeBantuParent->isidata.namaKategori << endl;
                    ketemu = true;
                    break;
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            if (ketemu)
            {
                break;
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
                indexParent++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID child tidak ditemukan didalam list anak!" << endl;
        }
    }
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        bool ketemu = false;
        // Loop Parent (karena child ada di dalam parent)
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            // Loop Child
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    // Proses Update
                    nodeBantuChild->isidata.namaMakanan = newNamaMakanan;
                    nodeBantuChild->isidata.harga = newHarga;
                    cout << "Update Child Berhasil!" << endl;
                    cout << "Lokasi : Ada di dalam Parent " << nodeBantuParent->isidata.namaKategori << endl;
                    cout << "Node child dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                    cout << "Nama Makanan Baru  : " << newNamaMakanan << endl;
                    cout << "Harga Baru : " << newHarga << endl;
                    ketemu = true;
                    break; // Break loop child
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                }
            }
            if (ketemu)
            {
                break; // Break loop parent jika sudah ketemu di dalam
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
            }
        }
        if (!ketemu)
        {
            cout << "Child dengan ID " << IDCari << " tidak ditemukan di parent manapun." << endl;
        }
    }
}

// operasi print
void printStrukturMLL(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << indexParent << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;

            // print list anak dari node parentnya
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            if (nodeBantuChild == NULL)
            {
                cout << "  (tidak ada child)" << endl;
            }
            else
            {
                int indexChild = 1;
                while (nodeBantuChild != NULL)
                {
                    cout << "  - Child " << indexChild << " :" << endl;
                    cout << "      ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "      Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "      Harga : " << nodeBantuChild->isidata.harga << endl;
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            indexParent++;
        }
    }
}

void printListInduk(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk Kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int index = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << index << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            index++;
        }
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk)
{
    if (isEmptyInduk(LInduk) == true || nodeInduk == NULL)
    {
        cout << "List induk kosong atau node induk tidak valid!" << endl;
    }
    else
    {
        NodeChild nodeBantuChild = nodeInduk->L_Anak.first;
        if (nodeBantuChild == NULL)
        {
            cout << "node parent " << nodeInduk->isidata.namaKategori << " tidak memiliki list anak!" << endl;
        }
        else
        {
            cout << "=== List Anak Node Parent " << nodeInduk->isidata.namaKategori << " ===" << endl;
            int index = 1;
            while (nodeBantuChild != NULL)
            {
                cout << "Child " << index << " :" << endl;
                cout << "ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                cout << "---------------------------" << endl;
                nodeBantuChild = nodeBantuChild->next;
                index++;
            }
        }
    }
}

// operasi hapus list
void hapusListInduk(listInduk &LInduk)
{
    NodeParent nodeBantu = LInduk.first;
    while (nodeBantu != NULL)
    {
        NodeParent nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        // panggil prosedur hapusListAnak() untuk menghapus child-child nya
        hapusListAnak(nodeHapus->L_Anak);
        dealokasiNodeParent(nodeHapus);
    }
    LInduk.first = LInduk.last = NULL;
}

void hapusListAnak(listAnak &LAnak)
{
    NodeChild nodeBantu = LAnak.first;
    while (nodeBantu != NULL)
    {
        NodeChild nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        dealokasiNodeChild(nodeHapus);
    }
    LAnak.first = LAnak.last = NULL;
}
```

### main.cpp:
```cpp
#include "mll.h"
#include <iostream>

using namespace std;

int main()
{
    // 1. Inisialisasi List
    listInduk L;
    createListInduk(L);
    cout << "=== MENU RESTORAN DIBUAT ===" << endl
         << endl;

    // 2. Membuat Data Parent (Kategori Makanan)
    // Kita simpan pointer-nya agar mudah memasukkan anak nanti
    NodeParent Kat1 = alokasiNodeParent("K01", "Makanan Berat");
    insertFirstParent(L, Kat1);

    NodeParent Kat2 = alokasiNodeParent("K02", "Minuman");
    insertAfterParent(L, Kat2, Kat1);

    NodeParent Kat3 = alokasiNodeParent("K03", "Dessert");
    insertLastParent(L, Kat3);

    cout << endl;

    // 3. Memasukkan Data Child (Menu Makanan) ke Kategori Tertentu

    // --> Isi Kategori Makanan Berat (K01)
    NodeChild Mkn1 = alokasiNodeChild("M01", "Nasi Goreng Spesial", 25000);
    insertFirstChild(Kat1->L_Anak, Mkn1);

    NodeChild Mkn2 = alokasiNodeChild("M02", "Ayam Bakar Madu", 30000);
    insertLastChild(Kat1->L_Anak, Mkn2);

    // --> Isi Kategori Minuman (K02)
    NodeChild Min1 = alokasiNodeChild("D01", "Es Teh Manis", 5000);
    insertLastChild(Kat2->L_Anak, Min1);

    NodeChild Min2 = alokasiNodeChild("D02", "Jus Alpukat", 15000);
    insertFirstChild(Kat2->L_Anak, Min2);

    // --> Isi Kategori Dessert (K03)
    NodeChild Des1 = alokasiNodeChild("S01", "Puding Coklat", 10000);
    insertLastChild(Kat3->L_Anak, Des1);
    cout << endl;

    cout << "=== TAMPILAN AWAL MENU ===" << endl;
    printStrukturMLL(L);
    cout << endl;

    // 4. Test Pencarian (Find)
    cout << "=== TEST PENCARIAN ===" << endl;
    findParentByID(L, "K02"); // Cari Kategori Minuman
    cout << "---------------------------" << endl;
    findChildByID(L, "M01"); // Cari Nasi Goreng
    cout << "---------------------------" << endl;
    findChildByID(L, "X99"); // Cari data ngawur (harus not found)
    cout << "---------------------------" << endl;
    cout << endl;

    // 5. Test Update Data
    cout << "=== TEST UPDATE ===" << endl;
    // Update Nama Kategori (Parent)
    // Mengubah "Dessert" menjadi "Makanan Penutup"
    updateDataParentByID(L, "K03", "Makanan Penutup");
    cout << "---------------------------" << endl;

    // Update Data Makanan (Child)
    // Mengubah "Nasi Goreng Spesial" jadi "Nasgor Gila", harga naik jadi 28000
    updateDataChildByID(L, "M01", "Nasgor Gila", 28000);
    cout << "---------------------------" << endl;

    cout << "\n=== SETELAH UPDATE ===" << endl;
    // Kita cek apakah data berubah
    printListInduk(L); // Cek nama kategori saja
    cout << endl;
    printListAnak(L, Kat1); // Cek list anak di kategori 1
    cout << endl;

    // 6. Test Penghapusan (Delete)
    cout << "=== TEST DELETE ===" << endl;

    // Hapus Child: Hapus Jus Alpukat (D02) dari Minuman
    cout << "> Menghapus Child D02..." << endl;
    deleteFirstChild(Kat2->L_Anak);

    // Hapus Parent: Hapus Kategori Dessert/Makanan Penutup (K03)
    // DeleteLastParent akan menghapus elemen terakhir (K03)
    cout << "> Menghapus Parent Terakhir (K03)..." << endl;
    deleteLastParent(L);

    cout << "\n=== TAMPILAN AKHIR MENU ===" << endl;
    printStrukturMLL(L);

    return 0;
}
```
### Penjelasan Program:  Program Guided pada Modul 13 ini mengimplementasikan struktur data Multi Linked List (MLL) berbasis Doubly Linked List untuk memodelkan sistem menu restoran yang terdiri atas kategori makanan sebagai list induk (listInduk) dan daftar menu makanan sebagai list anak (listAnak). Berkas mll.h berperan sebagai cetak biru ADT yang mendefinisikan struktur data KategoriMakanan dan DataMakanan, struktur simpul nodeParent yang menyimpan daftar anak (L_Anak) beserta pointer dua arah (next dan prev), struktur simpul nodeChild, serta prototipe seluruh operasi primitifnya, sedangkan mll.cpp memuat implementasi fungsi manajemen memori dinamis, penyisipan (insertFirst, insertLast, insertAfter), pencarian dan pembaruan data berdasarkan ID (findParentByID, findChildByID, updateDataParentByID, updateDataChildByID), penayangan hierarki menu (printStrukturMLL), hingga penghapusan elemen di mana penghapusan simpul induk otomatis memanggil hapusListAnak untuk membersihkan seluruh simpul anak di dalamnya. Seluruh fitur tersebut kemudian diuji di dalam main.cpp dengan membuat tiga kategori utama (Makanan Berat, Minuman, dan Dessert), mengisi beragam menu ke setiap kategori, melakukan pencarian dan pembaruan nama serta harga menu, lalu menghapus salah satu menu minuman (D02) dan kategori terakhir (K03) sebelum menampilkan struktur akhir menu ke layar terminal.



# UNGUIDED 1 
### 1. multilist.h
```cpp
#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotypeanak;
typedef int infotypeinduk;
typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

struct elemen_list_anak
{
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

struct listanak
{
    address_anak first;
    address_anak last;
};

struct elemen_list_induk
{
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

struct listinduk
{
    address first;
    address last;
};

// Pengecekan apakah list kosong
bool ListEmpty(listinduk L);
bool ListEmptyAnak(listanak L);

// Pembuatan list kosong
void CreateList(listinduk &L);
void CreateListAnak(listanak &L);

// Manajemen memori
address alokasi(infotypeinduk P);
address_anak alokasiAnak(infotypeanak P);
void dealokasi(address P);
void dealokasiAnak(address_anak P);

// Pencarian sebuah elemen list
address findElm(listinduk L, infotypeinduk X);
address_anak findElm(listanak Lanak, infotypeanak X);
bool fFindElm(listinduk L, address P);
bool fFindElmanak(listanak Lanak, address_anak P);
address findBefore(listinduk L, address P);
address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P);

// Penambahan elemen
void insertFirst(listinduk &L, address P);
void insertAfter(listinduk &L, address P, address Prec);
void insertLast(listinduk &L, address P);
void insertFirstAnak(listanak &L, address_anak P);
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
void insertLastAnak(listanak &L, address_anak P);

// Penghapusan sebuah elemen
void delFirst(listinduk &L, address &P);
void delLast(listinduk &L, address &P);
void delAfter(listinduk &L, address &P, address Prec);
void delP(listinduk &L, infotypeinduk X);
void delFirstAnak(listanak &L, address_anak &P);
void delLastAnak(listanak &L, address_anak &P);
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
void delPAnak(listanak &L, infotypeanak X);

// Proses semua elemen list
void printInfo(listinduk L);
int nbList(listinduk L);
void printInfoAnak(listanak Lanak);
int nbListAnak(listanak Lanak);

// Proses terhadap list
void delAll(listinduk &L);

#endif
```


### 2. multilist.cpp

```cpp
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
```


### 3. main.cpp

```cpp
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
```


### Penjelasan Program : Program ini mengimplementasikan keseluruhan primitif ADT Multi Linked List berbasis Doubly Linked List sesuai spesifikasi multilist.h pada modul, di mana setiap simpul induk menyimpan nilai bilangan bulat beserta pointer first dan last yang merujuk pada rangkaian simpul anak. Berkas multilist.cpp menangani operasi dasar mulai dari pengecekan kondisi kosong, alokasi serta dealokasi memori dinamis, pencarian berdasarkan nilai maupun alamat memori (findElm, fFindElm, findBefore), penyisipan serta penghapusan elemen di posisi awal, tengah, dan akhir baik pada list induk maupun list anak, hingga penghapusan berantai (delP dan delAll) yang memastikan seluruh simpul anak dibersihkan terlebih dahulu sebelum simpul induknya dilepas dari memori. Seluruh fungsi tersebut kemudian diuji dalam main.cpp dengan menyusun tiga simpul induk (10, 20, 30) beserta elemen anaknya, menampilkan statistik jumlah simpul, menguji penghapusan elemen tertentu, dan mengosongkan seluruh struktur list di akhir eksekusi



# UNGUIDED 2 
### 1. circularlist.h
```cpp
#ifndef CIRCULARLIST_H
#define CIRCULARLIST_H

#include <iostream>
#include <string>
using namespace std;

#define Nil NULL

struct mahasiswa
{
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};

typedef mahasiswa infotype;
typedef struct ElmList *address;

struct ElmList
{
    infotype info;
    address next;
};

struct List
{
    address First;
};

void CreateList(List &L);
void createList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);
void insertFirst(List &L, address P);
void insertAfter(List &L, address Prec, address P);
void insertLast(List &L, address P);
void deleteFirst(List &L, address &P);
void deleteAfter(List &L, address Prec, address &P);
void deleteLast(List &L, address &P);
address findElm(List L, infotype x);
void printInfo(List L);

#endif
```


### 2. circularlist.cpp

```cpp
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
```


### 2. main.cpp

```cpp
#include "circularlist.h"

address createData(string nama, string nim, char jenis_kelamin, float ipk)
{
    /**
     * PR : mengalokasikan sebuah elemen list dengan info sesuai input
     * FS : address P menunjuk elemen dengan info sesuai input
     */
    infotype x;
    address P;
    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;
    P = alokasi(x);
    return P;
}

int main()
{
    List L, A, B, L2;
    address P1 = Nil;
    address P2 = Nil;
    infotype x;
    createList(L);

    cout << "coba insert first, last, dan after" << endl;
    P1 = createData("Danu", "04", 'l', 4.0);
    insertFirst(L, P1);

    P1 = createData("Fahmi", "06", 'l', 3.45);
    insertLast(L, P1);

    P1 = createData("Bobi", "02", 'l', 3.71);
    insertFirst(L, P1);

    P1 = createData("Ali", "01", 'l', 3.3);
    insertFirst(L, P1);

    P1 = createData("Gita", "07", 'p', 3.75);
    insertLast(L, P1);

    x.nim = "02";
    P1 = findElm(L, x);
    P2 = createData("Cindi", "03", 'p', 3.5);
    insertAfter(L, P1, P2);

    x.nim = "07";
    P1 = findElm(L, x);
    P2 = createData("Hilmi", "08", 'p', 3.3);
    insertAfter(L, P1, P2);

    x.nim = "04";
    P1 = findElm(L, x);
    P2 = createData("Eli", "05", 'p', 3.4);
    insertAfter(L, P1, P2);

    printInfo(L);
    return 0;
}
```

### Penjelasan Program: Program pada unguided2 membangun struktur data Circular Singly Linked List untuk mengelola data mahasiswa (nama, nim, jenis_kelamin, dan ipk) di mana pointer next pada simpul terakhir selalu menunjuk kembali ke elemen pertama (L.First). Di dalam circularlist.cpp, seluruh 11 operasi primitif diimplementasikan agar tetap menjaga keutuhan rantai melingkar saat melakukan penambahan maupun penghapusan di posisi awal, tengah, maupun akhir, sementara fungsi findElm menelusuri list menggunakan perulangan do-while untuk mencari kecocokan nim. Pada main.cpp, fungsi pembantu createData digunakan untuk mengalokasikan delapan data mahasiswa lalu menyisipkannya secara kombinasi melalui insertFirst, insertLast, dan insertAfter berdasarkan hasil pencarian findElm, sehingga printInfo menampilkan seluruh data mahasiswa secara berurutan dari NIM 01 hingga 08



### Output :
![Screenshot Output Latihan 1](./output/multilist.png)
![Screenshot Output Latihan 2](./output/circularlist.png)


# Kesimpulan
[Praktikum Modul 13 ini membuktikan bahwa Multi Linked List merupakan struktur data yang sangat fleksibel untuk memodelkan relasi hierarkis satu-ke-banyak (one-to-many) antara list induk dan list anak, serta dapat dikombinasikan dengan mekanisme Doubly Linked List maupun Circular Linked List sesuai kebutuhan pengelolaan data. Melalui praktikum ini juga dapat disimpulkan bahwa ketelitian dalam manajemen pointer dinamis—khususnya memastikan seluruh simpul anak didealokasi terlebih dahulu sebelum menghapus simpul induknya dan menjaga keterhubungan pointer ekor ke kepala pada struktur melingkar—merupakan kunci utama agar program berjalan bebas dari memory leak maupun dangling pointer.]


### Referensi
### Modul Praktikum Struktur Data — Modul 13 MULTI LINKED LIST


