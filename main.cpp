#include "mll.h"
#include <limits>

int bacaAngka(string prompt, int minimal, int maksimal) {
    int nilai;
    while (true) {
        cout << prompt;
        if (cin >> nilai && nilai >= minimal && nilai <= maksimal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }
        if (cin.eof()) {
            exit(0);
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "[GAGAL] Masukkan angka antara " << minimal << " sampai " << maksimal << "." << endl;
    }
}

int main() {
    ListParent LP;
    ListChild LC;
    ListRelasi LR;

    createListFilm(LP);
    createListPenonton(LC);
    createListRelasi(LR);

    int pilihan;
    do {
        cout << "\n=================================" << endl;
        cout << "          CINEMA LOG             " << endl;
        cout << "   Sistem pencatatan penonton    " << endl;
        cout << "=================================" << endl;
        cout << "-- FILM --" << endl;
        cout << " 1. Tambah film" << endl;
        cout << " 2. Hapus film" << endl;
        cout << " 3. Cari film (ID / judul / genre)" << endl;
        cout << " 4. Daftar film" << endl;
        cout << "-- PENONTON --" << endl;
        cout << " 5. Tambah penonton" << endl;
        cout << " 6. Hapus penonton" << endl;
        cout << " 7. Cari penonton (ID / nama / kota)" << endl;
        cout << " 8. Daftar penonton" << endl;
        cout << "-- RELASI MENONTON --" << endl;
        cout << " 9. Catat tontonan" << endl;
        cout << "10. Hapus relasi" << endl;
        cout << "11. Cek relasi film & penonton" << endl;
        cout << "12. Riwayat menonton" << endl;
        cout << "-- LAPORAN --" << endl;
        cout << "13. Film beserta penonton" << endl;
        cout << "14. Penonton beserta film" << endl;
        cout << "15. Penonton dari film tertentu (+jumlah)" << endl;
        cout << "16. Film dari penonton tertentu" << endl;
        cout << "17. Ringkasan laporan" << endl;
        cout << "-- DATA --" << endl;
        cout << "18. Muat data contoh" << endl;
        cout << "19. Kosongkan data" << endl;
        cout << " 0. Keluar" << endl;
        cout << "Pilih menu: ";
        if (!(cin >> pilihan)) {
            if (cin.eof()) {
                break;
            }
            cin.clear();
            pilihan = -1;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (pilihan == 1) {
            Film f;
            cout << "ID Film        : "; getline(cin, f.id);
            cout << "Judul          : "; getline(cin, f.judul);
            cout << "Genre          : "; getline(cin, f.genre);
            f.durasi = bacaAngka("Durasi (menit) : ", 1, 1000);
            insertFilm(LP, f);
        } else if (pilihan == 2) {
            string id;
            cout << "ID Film yang dihapus: ";
            getline(cin, id);
            deleteFilm(LP, LR, id);
        } else if (pilihan == 3) {
            string kata;
            cout << "Kata kunci: ";
            getline(cin, kata);
            searchFilm(LP, kata);
        } else if (pilihan == 4) {
            showAllFilm(LP);
        } else if (pilihan == 5) {
            Penonton p;
            cout << "ID Penonton    : "; getline(cin, p.id);
            cout << "Nama           : "; getline(cin, p.nama);
            p.umur = bacaAngka("Umur           : ", 1, 120);
            cout << "Kota asal      : "; getline(cin, p.kota);
            insertPenonton(LC, p);
        } else if (pilihan == 6) {
            string id;
            cout << "ID Penonton yang dihapus: ";
            getline(cin, id);
            deletePenonton(LC, LR, id);
        } else if (pilihan == 7) {
            string kata;
            cout << "Kata kunci: ";
            getline(cin, kata);
            searchPenonton(LC, kata);
        } else if (pilihan == 8) {
            showAllPenonton(LC);
        } else if (pilihan == 9) {
            string idFilm, idPenonton;
            InfoRelasi info;
            cout << "ID Film          : "; getline(cin, idFilm);
            cout << "ID Penonton      : "; getline(cin, idPenonton);
            cout << "Tanggal (YYYY-MM-DD) : "; getline(cin, info.tanggal);
            info.rating = bacaAngka("Rating (1-10)    : ", 1, 10);
            insertRelasi(LR, LP, LC, idFilm, idPenonton, info);
        } else if (pilihan == 10) {
            string idFilm, idPenonton;
            cout << "ID Film     : "; getline(cin, idFilm);
            cout << "ID Penonton : "; getline(cin, idPenonton);
            deleteRelasi(LR, LP, LC, idFilm, idPenonton);
        } else if (pilihan == 11) {
            string idFilm, idPenonton;
            cout << "ID Film     : "; getline(cin, idFilm);
            cout << "ID Penonton : "; getline(cin, idPenonton);
            adrParent P = findFilm(LP, idFilm);
            adrChild C = findPenonton(LC, idPenonton);
            if (P == NULL || C == NULL) {
                cout << "[GAGAL] Film atau penonton tidak ditemukan." << endl;
            } else {
                adrRelasi R = findRelasi(LR, P, C);
                if (R != NULL) {
                    cout << "[DITEMUKAN] " << C->info.nama << " menonton " << P->info.judul
                         << " pada " << R->info.tanggal << " | Rating: " << R->info.rating << "/10" << endl;
                } else {
                    cout << "[TIDAK DITEMUKAN] " << C->info.nama << " dan " << P->info.judul
                         << " tidak memiliki relasi." << endl;
                }
            }
        } else if (pilihan == 12) {
            showAllRelasi(LR);
        } else if (pilihan == 13) {
            showFilmBesertaPenonton(LP, LR);
        } else if (pilihan == 14) {
            showPenontonBesertaFilm(LC, LR);
        } else if (pilihan == 15) {
            string id;
            cout << "ID Film: ";
            getline(cin, id);
            showPenontonDariFilm(LP, LR, id);
            adrParent P = findFilm(LP, id);
            if (P != NULL) {
                cout << "[HASIL] Film '" << P->info.judul << "' ditonton oleh "
                     << countPenontonDariFilm(LR, P) << " penonton." << endl;
            }
        } else if (pilihan == 16) {
            string id;
            cout << "ID Penonton: ";
            getline(cin, id);
            showFilmDariPenonton(LC, LR, id);
        } else if (pilihan == 17) {
            showRingkasan(LP, LC, LR);
        } else if (pilihan == 18) {
            muatDataContoh(LP, LC, LR);
        } else if (pilihan == 19) {
            kosongkanData(LP, LC, LR);
        } else if (pilihan == 0) {
            cout << "Program selesai." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilihan != 0);

    return 0;
}
