#include "mll.h"
#include <limits>

// Membaca angka dalam rentang [minimal, maksimal]; diulang sampai input valid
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
        cout << " CINEMA LOG SYSTEM - PROGRESS 3 " << endl;
        cout << "================================" << endl;
        cout << " LIST FILM " << endl;
        cout << "1. [a] Insert Data Film" << endl;
        cout << "2. [d] Delete Data Film" << endl;
        cout << "3. [g] Find Data Film" << endl;
        cout << "4. [j] Show All Data Film" << endl;
        cout << " LIST PENONTON " << endl;
        cout << "5. [b] Insert Data Penonton" << endl;
        cout << "6. [e] Delete Data Penonton" << endl;
        cout << "7. [h] Find Data Penonton" << endl;
        cout << "8. [k] Show All Data Penonton" << endl;
        cout << " LIST RELASI " << endl;
        cout << "9.  [c] Insert Relasi (Penonton Menonton Film)" << endl;
        cout << "10. [f] Delete Relasi" << endl;
        cout << "11. [i] Find Relasi (Cek Film & Penonton Punya Relasi)" << endl;
        cout << "12. [l] Show Penonton dari Film Tertentu" << endl;
        cout << "13. [m] Show Film dari Penonton Tertentu" << endl;
        cout << "14. [n] Show Setiap Film beserta Penonton (+Info Relasi)" << endl;
        cout << "15. [o] Show Setiap Penonton beserta Film (+Info Relasi)" << endl;
        cout << "16. [p] Count Jumlah Penonton dari Film Tertentu" << endl;
        cout << "17. [q] Count Jumlah Film yang Ditonton Penonton Tertentu" << endl;
        cout << "18. [r] Count Penonton yang Tidak Memiliki Film" << endl;
        cout << "19. [s] Count Film yang Tidak Memiliki Penonton" << endl;
        cout << "20. [t] Edit Relasi (Ganti Penonton dari Film / Ganti Film dari Penonton)" << endl;
        cout << "0. Keluar" << endl;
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
            cout << "ID Film      : "; getline(cin, f.id);
            cout << "Judul Film   : "; getline(cin, f.judul);
            cout << "Genre Film   : "; getline(cin, f.genre);
            f.durasi = bacaAngka("Durasi (mnt) : ", 1, 1000);
            insertFilm(LP, f);
        } else if (pilihan == 2) {
            string id;
            cout << "Masukkan ID Film yang akan dihapus: ";
            getline(cin, id);
            deleteFilm(LP, LR, id);
        } else if (pilihan == 3) {
            string id;
            cout << "Masukkan ID Film yang dicari: ";
            getline(cin, id);
            adrParent hasil = findFilm(LP, id);
            if (hasil != NULL) {
                cout << "[DITEMUKAN] ID: " << hasil->info.id
                     << " | Judul: " << hasil->info.judul
                     << " | Genre: " << hasil->info.genre
                     << " | Durasi: " << hasil->info.durasi << " menit" << endl;
            } else {
                cout << "[TIDAK DITEMUKAN] Film dengan ID '" << id << "' tidak ada." << endl;
            }
        } else if (pilihan == 4) {
            showAllFilm(LP);
        } else if (pilihan == 5) {
            Penonton p;
            cout << "ID Penonton   : "; getline(cin, p.id);
            cout << "Nama Penonton : "; getline(cin, p.nama);
            p.umur = bacaAngka("Umur Penonton : ", 1, 120);
            cout << "Kota Asal     : "; getline(cin, p.kota);
            insertPenonton(LC, p);
        } else if (pilihan == 6) {
            string id;
            cout << "Masukkan ID Penonton yang akan dihapus: ";
            getline(cin, id);
            deletePenonton(LC, LR, id);
        } else if (pilihan == 7) {
            string id;
            cout << "Masukkan ID Penonton yang dicari: ";
            getline(cin, id);
            adrChild hasil = findPenonton(LC, id);
            if (hasil != NULL) {
                cout << "[DITEMUKAN] ID: " << hasil->info.id
                     << " | Nama: " << hasil->info.nama
                     << " | Umur: " << hasil->info.umur << " tahun"
                     << " | Kota: " << hasil->info.kota << endl;
            } else {
                cout << "[TIDAK DITEMUKAN] Penonton dengan ID '" << id << "' tidak ada." << endl;
            }
        } else if (pilihan == 8) {
            showAllPenonton(LC);
        } else if (pilihan == 9) {
            string idFilm, idPenonton;
            InfoRelasi info;
            cout << "ID Film          : "; getline(cin, idFilm);
            cout << "ID Penonton      : "; getline(cin, idPenonton);
            cout << "Tanggal Menonton : "; getline(cin, info.tanggal);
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
                    cout << "[DITEMUKAN] '" << C->info.nama << "' memiliki relasi dengan film '" << P->info.judul
                         << "' | Rating: " << R->info.rating
                         << " | Tanggal: " << R->info.tanggal << endl;
                } else {
                    cout << "[TIDAK DITEMUKAN] '" << C->info.nama << "' dan film '" << P->info.judul
                         << "' tidak memiliki relasi." << endl;
                }
            }
        } else if (pilihan == 12) {
            string id;
            cout << "Masukkan ID Film: ";
            getline(cin, id);
            showPenontonDariFilm(LP, LR, id);
        } else if (pilihan == 13) {
            string id;
            cout << "Masukkan ID Penonton: ";
            getline(cin, id);
            showFilmDariPenonton(LC, LR, id);
        } else if (pilihan == 14) {
            showFilmBesertaPenonton(LP, LR);
        } else if (pilihan == 15) {
            showPenontonBesertaFilm(LC, LR);
        } else if (pilihan == 16) {
            string id;
            cout << "Masukkan ID Film: ";
            getline(cin, id);
            adrParent P = findFilm(LP, id);
            if (P != NULL) {
                cout << "[HASIL] Film '" << P->info.judul << "' ditonton oleh "
                     << countPenontonDariFilm(LR, P) << " penonton." << endl;
            } else {
                cout << "[GAGAL] Film dengan ID '" << id << "' tidak ditemukan." << endl;
            }
        } else if (pilihan == 17) {
            string id;
            cout << "Masukkan ID Penonton: ";
            getline(cin, id);
            adrChild C = findPenonton(LC, id);
            if (C != NULL) {
                cout << "[HASIL] Penonton '" << C->info.nama << "' menonton "
                     << countFilmDariPenonton(LR, C) << " film." << endl;
            } else {
                cout << "[GAGAL] Penonton dengan ID '" << id << "' tidak ditemukan." << endl;
            }
        } else if (pilihan == 18) {
            cout << "[HASIL] Jumlah penonton yang tidak memiliki film: "
                 << countPenontonTanpaFilm(LC, LR) << endl;
        } else if (pilihan == 19) {
            cout << "[HASIL] Jumlah film yang tidak memiliki penonton: "
                 << countFilmTanpaPenonton(LP, LR) << endl;
        } else if (pilihan == 20) {
            cout << "1. Ganti penonton dari film tertentu" << endl;
            cout << "2. Ganti film dari penonton tertentu" << endl;
            int sub = bacaAngka("Pilih jenis edit (1/2): ", 1, 2);
            if (sub == 1) {
                string idFilm, idLama, idBaru;
                cout << "ID Film          : "; getline(cin, idFilm);
                cout << "ID Penonton Lama : "; getline(cin, idLama);
                cout << "ID Penonton Baru : "; getline(cin, idBaru);
                editPenontonDariFilm(LR, LP, LC, idFilm, idLama, idBaru);
            } else {
                string idPenonton, idLama, idBaru;
                cout << "ID Penonton  : "; getline(cin, idPenonton);
                cout << "ID Film Lama : "; getline(cin, idLama);
                cout << "ID Film Baru : "; getline(cin, idBaru);
                editFilmDariPenonton(LR, LP, LC, idPenonton, idLama, idBaru);
            }
        } else if (pilihan == 0) {
            cout << "Program selesai." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilihan != 0);

    return 0;
}