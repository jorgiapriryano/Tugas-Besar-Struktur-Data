#include "PerguruanTinggi.h"

// ======================================================
// INISIALISASI LIST
// ======================================================

void createListPT(ListPT &L) {
    L.first = NULL;
    L.last = NULL;
}

void createListFakultas(ListFakultas &L) {
    L.first = NULL;
}

void createListRelasi(ListRelasi &L) {
    L.first = NULL;
}

// ======================================================
// PENCARIAN NODE
// ======================================================

elmPT* findPT(ListPT L, string id) {
    elmPT *P = L.first;

    while (P != NULL) {
        if (P->info.id == id) {
            return P;
        }
        P = P->next;
    }

    return NULL;
}

elmFakultas* findFakultas(ListFakultas L, string id) {
    elmFakultas *P = L.first;

    while (P != NULL) {
        if (P->info.id == id) {
            return P;
        }
        P = P->next;
    }

    return NULL;
}

// ======================================================
// INSERT LAST PARENT (DOUBLE LINKED LIST)
// ======================================================

bool insertLastPT(ListPT &L, infotypePT data) {
    if (findPT(L, data.id) != NULL) {
        cout << "ID perguruan tinggi sudah digunakan.\n";
        return false;
    }

    elmPT *P = new elmPT;
    P->info = data;
    P->next = NULL;
    P->prev = NULL;

    if (L.first == NULL) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }

    cout << "Data perguruan tinggi berhasil ditambahkan.\n";
    return true;
}

// ======================================================
// INSERT AFTER CHILD (SINGLE LINKED LIST)
// ======================================================

bool insertAfterFakultas(ListFakultas &L, infotypeFakultas data,
                         string idSebelumnya) {
    if (findFakultas(L, data.id) != NULL) {
        cout << "ID fakultas sudah digunakan.\n";
        return false;
    }

    elmFakultas *P = new elmFakultas;
    P->info = data;
    P->next = NULL;

    // Jika list masih kosong, node menjadi node pertama.
    if (L.first == NULL) {
        L.first = P;
        cout << "Fakultas berhasil ditambahkan sebagai data pertama.\n";
        return true;
    }

    elmFakultas *Q = findFakultas(L, idSebelumnya);

    if (Q == NULL) {
        cout << "ID fakultas sebelumnya tidak ditemukan.\n";
        delete P;
        return false;
    }

    P->next = Q->next;
    Q->next = P;

    cout << "Data fakultas berhasil ditambahkan.\n";
    return true;
}

// ======================================================
// INSERT FIRST RELATION (SINGLE LINKED LIST)
// ======================================================

bool insertFirstRelasi(ListRelasi &LR, ListPT LP, ListFakultas LF,
                       string idPT, string idFakultas) {
    elmPT *P = findPT(LP, idPT);
    elmFakultas *F = findFakultas(LF, idFakultas);

    if (P == NULL) {
        cout << "ID perguruan tinggi tidak ditemukan.\n";
        return false;
    }

    if (F == NULL) {
        cout << "ID fakultas tidak ditemukan.\n";
        return false;
    }

    // Memeriksa agar relasi yang sama tidak dibuat dua kali.
    elmRelasi *R = LR.first;
    while (R != NULL) {
        if (R->pt == P && R->fakultas == F) {
            cout << "Relasi tersebut sudah ada.\n";
            return false;
        }
        R = R->next;
    }

    elmRelasi *Q = new elmRelasi;
    Q->pt = P;
    Q->fakultas = F;
    Q->next = LR.first;
    LR.first = Q;

    cout << "Relasi berhasil ditambahkan.\n";
    return true;
}

// ======================================================
// HAPUS RELASI BERDASARKAN NODE PARENT ATAU CHILD
// ======================================================

bool deleteRelasi(ListRelasi &LR, ListPT LP, ListFakultas LF,
                  string idPT, string idFakultas) {
    elmPT *P = findPT(LP, idPT);
    elmFakultas *F = findFakultas(LF, idFakultas);

    if (P == NULL || F == NULL) {
        cout << "Data perguruan tinggi atau fakultas tidak ditemukan.\n";
        return false;
    }

    elmRelasi *Q = LR.first;
    elmRelasi *prevQ = NULL;

    while (Q != NULL) {
        if (Q->pt == P && Q->fakultas == F) {
            if (prevQ == NULL) {
                LR.first = Q->next;
            } else {
                prevQ->next = Q->next;
            }

            delete Q;
            cout << "Relasi berhasil dihapus. Data utama tetap tersimpan.\n";
            return true;
        }

        prevQ = Q;
        Q = Q->next;
    }

    cout << "Relasi tidak ditemukan.\n";
    return false;
}

// ======================================================
// HAPUS PARENT BESERTA SELURUH RELASINYA
// ======================================================

bool deletePT(ListPT &LP, ListRelasi &LR, string id) {
    elmPT *P = findPT(LP, id);

    if (P == NULL) {
        cout << "Perguruan tinggi tidak ditemukan.\n";
        return false;
    }

    // Hapus semua relasi yang menunjuk ke perguruan tinggi ini.
    elmRelasi *R = LR.first;
    elmRelasi *prevR = NULL;

    while (R != NULL) {
        if (R->pt == P) {
            elmRelasi *hapus = R;

            if (prevR == NULL) {
                LR.first = R->next;
            } else {
                prevR->next = R->next;
            }

            R = R->next;
            delete hapus;
        } else {
            prevR = R;
            R = R->next;
        }
    }

    // Putuskan hubungan node dari Double Linked List.
    if (P->prev == NULL) {
        LP.first = P->next;
    } else {
        P->prev->next = P->next;
    }

    if (P->next == NULL) {
        LP.last = P->prev;
    } else {
        P->next->prev = P->prev;
    }

    delete P;
    cout << "Perguruan tinggi dan seluruh relasinya berhasil dihapus.\n";
    return true;
}

// ======================================================
// HAPUS CHILD BESERTA SELURUH RELASINYA
// ======================================================

bool deleteFakultas(ListFakultas &LF, ListRelasi &LR, string id) {
    elmFakultas *P = findFakultas(LF, id);

    if (P == NULL) {
        cout << "Fakultas tidak ditemukan.\n";
        return false;
    }

    // Hapus semua relasi yang menunjuk ke fakultas ini.
    elmRelasi *R = LR.first;
    elmRelasi *prevR = NULL;

    while (R != NULL) {
        if (R->fakultas == P) {
            elmRelasi *hapus = R;

            if (prevR == NULL) {
                LR.first = R->next;
            } else {
                prevR->next = R->next;
            }

            R = R->next;
            delete hapus;
        } else {
            prevR = R;
            R = R->next;
        }
    }

    // Hapus node fakultas dari Single Linked List.
    elmFakultas *Q = LF.first;
    elmFakultas *prevQ = NULL;

    while (Q != NULL && Q != P) {
        prevQ = Q;
        Q = Q->next;
    }

    if (prevQ == NULL) {
        LF.first = P->next;
    } else {
        prevQ->next = P->next;
    }

    delete P;
    cout << "Fakultas dan seluruh relasinya berhasil dihapus.\n";
    return true;
}

// ======================================================
// TAMPILKAN SELURUH DATA
// ======================================================

void tampilSemuaData(ListPT LP, ListFakultas LF, ListRelasi LR) {
    if (LP.first == NULL) {
        cout << "Belum ada data perguruan tinggi.\n";
        return;
    }

    elmPT *P = LP.first;

    cout << "\n========== SELURUH DATA PERGURUAN TINGGI ==========\n";

    while (P != NULL) {
        cout << "\nID       : " << P->info.id << endl;
        cout << "Nama     : " << P->info.nama << endl;
        cout << "Jenis    : " << P->info.jenis << endl;
        cout << "Lokasi   : " << P->info.lokasi << endl;
        cout << "Fakultas :\n";

        elmRelasi *R = LR.first;
        bool adaFakultas = false;

        while (R != NULL) {
            if (R->pt == P) {
                cout << "  - " << R->fakultas->info.nama
                     << " (ID: " << R->fakultas->info.id << ")\n";
                adaFakultas = true;
            }
            R = R->next;
        }

        if (!adaFakultas) {
            cout << "  Belum memiliki fakultas.\n";
        }

        P = P->next;
    }
    cout << "\n========== SELURUH DATA FAKULTAS ==========" << endl;

    if (LF.first == NULL) {
        cout << "Belum ada data fakultas.\n";
    } else {
        elmFakultas *F = LF.first;
        int nomor = 1;

        while (F != NULL) {
            cout << nomor << ". ID Fakultas   : " << F->info.id << endl;
            cout << "   Nama Fakultas : " << F->info.nama << endl;

            F = F->next;
            nomor++;
        }
    }
}

// ======================================================
// CARI PERGURUAN TINGGI BERDASARKAN FAKULTAS
// ======================================================

void cariPTBerdasarkanFakultas(ListPT LP, ListFakultas LF,
                               ListRelasi LR, string idFakultas) {
    elmFakultas *F = findFakultas(LF, idFakultas);

    if (F == NULL) {
        cout << "Fakultas tidak ditemukan.\n";
        return;
    }

    cout << "\nPerguruan tinggi yang memiliki fakultas "
         << F->info.nama << ":\n";

    elmRelasi *R = LR.first;
    bool ditemukan = false;

    while (R != NULL) {
        if (R->fakultas == F) {
            cout << "- " << R->pt->info.nama
                 << " (ID: " << R->pt->info.id << ")\n";
            ditemukan = true;
        }
        R = R->next;
    }

    if (!ditemukan) {
        cout << "Belum ada perguruan tinggi yang memiliki fakultas ini.\n";
    }
}

// ======================================================
// CARI FAKULTAS BERDASARKAN PERGURUAN TINGGI
// ======================================================

void cariFakultasBerdasarkanPT(ListPT LP, ListFakultas LF,
                               ListRelasi LR, string idPT) {
    elmPT *P = findPT(LP, idPT);

    if (P == NULL) {
        cout << "Perguruan tinggi tidak ditemukan.\n";
        return;
    }

    cout << "\nFakultas milik " << P->info.nama << ":\n";

    elmRelasi *R = LR.first;
    bool ditemukan = false;

    while (R != NULL) {
        if (R->pt == P) {
            cout << "- " << R->fakultas->info.nama
                 << " (ID: " << R->fakultas->info.id << ")\n";
            ditemukan = true;
        }
        R = R->next;
    }

    if (!ditemukan) {
        cout << "Perguruan tinggi ini belum memiliki fakultas.\n";
    }
}

// ======================================================
// ANALISIS FAKULTAS TERBANYAK DAN TERSEDIKIT
// ======================================================

void analisisJumlahFakultas(ListPT LP, ListRelasi LR) {
    if (LP.first == NULL) {
        cout << "Belum ada data perguruan tinggi.\n";
        return;
    }

    int terbanyak = -1;
    int tersedikit = 1000000;

    elmPT *P = LP.first;

    // Menghitung jumlah fakultas setiap perguruan tinggi.
    while (P != NULL) {
        int jumlah = 0;
        elmRelasi *R = LR.first;

        while (R != NULL) {
            if (R->pt == P) {
                jumlah++;
            }
            R = R->next;
        }

        if (jumlah > terbanyak) {
            terbanyak = jumlah;
        }

        if (jumlah < tersedikit) {
            tersedikit = jumlah;
        }

        P = P->next;
    }

    cout << "\n========== ANALISIS JUMLAH FAKULTAS ==========\n";

    cout << "\nPerguruan tinggi dengan fakultas TERBANYAK ("
         << terbanyak << "):\n";

    P = LP.first;
    while (P != NULL) {
        int jumlah = 0;
        elmRelasi *R = LR.first;

        while (R != NULL) {
            if (R->pt == P) {
                jumlah++;
            }
            R = R->next;
        }

        if (jumlah == terbanyak) {
            cout << "- " << P->info.nama << " ("
                 << P->info.id << ")\n";
        }

        P = P->next;
    }

    cout << "\nPerguruan tinggi dengan fakultas TERSEDIKIT ("
         << tersedikit << "):\n";

    P = LP.first;
    while (P != NULL) {
        int jumlah = 0;
        elmRelasi *R = LR.first;

        while (R != NULL) {
            if (R->pt == P) {
                jumlah++;
            }
            R = R->next;
        }

        if (jumlah == tersedikit) {
            cout << "- " << P->info.nama << " ("
                 << P->info.id << ")\n";
        }

        P = P->next;
    }
}
