#include "PerguruanTinggi.h"

void tampilMenu() {
    cout << "\n========================================\n";
    cout << "       APLIKASI DATA PERGURUAN TINGGI\n";
    cout << "========================================\n";
    cout << "1.  Tambah Perguruan Tinggi\n";
    cout << "2.  Tambah Fakultas\n";
    cout << "3.  Tambah Relasi Perguruan Tinggi - Fakultas\n";
    cout << "4.  Hapus Perguruan Tinggi\n";
    cout << "5.  Hapus Fakultas\n";
    cout << "6.  Tampilkan Seluruh Data\n";
    cout << "7.  Cari Perguruan Tinggi Berdasarkan Fakultas\n";
    cout << "8.  Cari Fakultas Berdasarkan Perguruan Tinggi\n";
    cout << "9.  Perguruan Tinggi dengan Fakultas Terbanyak dan Tersedikit\n";
    cout << "10. Hapus Relasi Perguruan Tinggi - Fakultas\n";
    cout << "0.  Keluar\n";
    cout << "----------------------------------------\n";
    cout << "Pilih menu: ";
}

int main() {
    ListPT LP;
    ListFakultas LF;
    ListRelasi LR;

    createListPT(LP);
    createListFakultas(LF);
    createListRelasi(LR);

    int pilihan;

    do {
        tampilMenu();
        cin >> pilihan;
        cin.ignore(1000, '\n');

        if (pilihan == 1) {
            infotypePT data;

            cout << "\nID Perguruan Tinggi   : ";
            getline(cin, data.id);

            cout << "Nama Perguruan Tinggi : ";
            getline(cin, data.nama);

            do {
                cout << "Jenis (Negeri/Swasta) : ";
                getline(cin, data.jenis);

                if (data.jenis != "Negeri" && data.jenis != "Swasta" &&
                    data.jenis != "negeri" && data.jenis != "swasta") {
                    cout << "Jenis harus Negeri atau Swasta.\n";
                }
            } while (data.jenis != "Negeri" && data.jenis != "Swasta" &&
                     data.jenis != "negeri" && data.jenis != "swasta");

            cout << "Lokasi                : ";
            getline(cin, data.lokasi);

            insertLastPT(LP, data);
        }
        else if (pilihan == 2) {
            infotypeFakultas data;
            string idSebelumnya = "";

            cout << "\nID Fakultas   : ";
            getline(cin, data.id);

            cout << "Nama Fakultas : ";
            getline(cin, data.nama);

            if (LF.first != NULL) {
                cout << "Masukkan ID fakultas sebelumnya: ";
                getline(cin, idSebelumnya);
            }

            insertAfterFakultas(LF, data, idSebelumnya);
        }
        else if (pilihan == 3) {
            string idPT, idFakultas;

            cout << "\nID Perguruan Tinggi : ";
            getline(cin, idPT);

            cout << "ID Fakultas         : ";
            getline(cin, idFakultas);

            insertFirstRelasi(LR, LP, LF, idPT, idFakultas);
        }
        else if (pilihan == 4) {
            string id;

            cout << "\nID Perguruan Tinggi yang akan dihapus: ";
            getline(cin, id);

            deletePT(LP, LR, id);
        }
        else if (pilihan == 5) {
            string id;

            cout << "\nID Fakultas yang akan dihapus: ";
            getline(cin, id);

            deleteFakultas(LF, LR, id);
        }
        else if (pilihan == 6) {
            tampilSemuaData(LP, LF, LR);
        }
        else if (pilihan == 7) {
            string idFakultas;

            cout << "\nID Fakultas yang dicari: ";
            getline(cin, idFakultas);

            cariPTBerdasarkanFakultas(LP, LF, LR, idFakultas);
        }
        else if (pilihan == 8) {
            string idPT;

            cout << "\nID Perguruan Tinggi yang dicari: ";
            getline(cin, idPT);

            cariFakultasBerdasarkanPT(LP, LF, LR, idPT);
        }
        else if (pilihan == 9) {
            analisisJumlahFakultas(LP, LR);
        }
        else if (pilihan == 10) {
            string idPT, idFakultas;

            cout << "\nID Perguruan Tinggi : ";
            getline(cin, idPT);

            cout << "ID Fakultas         : ";
            getline(cin, idFakultas);

            deleteRelasi(LR, LP, LF, idPT, idFakultas);
        }
        else if (pilihan == 0) {
            cout << "\nProgram selesai. Terima kasih.\n";
        }
        else {
            cout << "\nPilihan tidak tersedia. Silakan pilih kembali.\n";
        }

    } while (pilihan != 0);

    return 0;
}

