#ifndef PERGURUANTINGGI_H_INCLUDED
#define PERGURUANTINGGI_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

// Data yang disimpan pada Parent List
struct infotypePT {
    string id;
    string nama;
    string jenis;
    string lokasi;
};

// Data yang disimpan pada Child List
struct infotypeFakultas {
    string id;
    string nama;
};

// Node Parent: Double Linked List
struct elmPT {
    infotypePT info;
    elmPT *next;
    elmPT *prev;
};

// Node Child: Single Linked List
struct elmFakultas {
    infotypeFakultas info;
    elmFakultas *next;
};

// Node Relation: Single Linked List
struct elmRelasi {
    elmPT *pt;
    elmFakultas *fakultas;
    elmRelasi *next;
};

// Struktur list
struct ListPT {
    elmPT *first;
    elmPT *last;
};

struct ListFakultas {
    elmFakultas *first;
};

struct ListRelasi {
    elmRelasi *first;
};

// Inisialisasi list
void createListPT(ListPT &L);
void createListFakultas(ListFakultas &L);
void createListRelasi(ListRelasi &L);

// Pencarian node
elmPT* findPT(ListPT L, string id);
elmFakultas* findFakultas(ListFakultas L, string id);

// Operasi penambahan
bool insertLastPT(ListPT &L, infotypePT data);
bool insertAfterFakultas(ListFakultas &L, infotypeFakultas data, string idSebelumnya);
bool insertFirstRelasi(ListRelasi &LR, ListPT LP, ListFakultas LF,
                       string idPT, string idFakultas);

// Operasi penghapusan
bool deletePT(ListPT &LP, ListRelasi &LR, string id);
bool deleteFakultas(ListFakultas &LF, ListRelasi &LR, string id);
bool deleteRelasi(ListRelasi &LR, ListPT LP, ListFakultas LF,
                  string idPT, string idFakultas);

// Operasi tampilan dan pencarian
void tampilSemuaData(ListPT LP, ListFakultas LF, ListRelasi LR);
void cariPTBerdasarkanFakultas(ListPT LP, ListFakultas LF,
                               ListRelasi LR, string idFakultas);
void cariFakultasBerdasarkanPT(ListPT LP, ListFakultas LF,
                               ListRelasi LR, string idPT);

// Analisis jumlah fakultas
void analisisJumlahFakultas(ListPT LP, ListRelasi LR);

#endif




