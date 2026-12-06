#include "mll.h"

int main() {
    ListParent LP;
    ListChild LC;
    ListRelasi LR;

    createListFilm(LP);
    createListPenonton(LC);
    createListRelasi(LR);

    int pilihan;
    do {
        cout << "\n=================================================" << endl;
        cout << "   CINEMA LOG SYSTEM - PROGRESS 1 (40% / 8 FITUR)  " << endl;
        cout << "=================================================" << endl;
        cout << "--- LIST FILM (PARENT - PIC: Dwiki Andika) ---" << endl;
        cout << "1. [a] Insert Data Film" << endl;
        cout << "2. [d] Delete Data Film" << endl;
        cout << "3. [g] Find Data Film" << endl;
        cout << "4. [j] Show All Data Film" << endl;
        cout << "--- LIST PENONTON (CHILD - PIC: Putu Keysya Natalie) ---" << endl;
        cout << "5. [b] Insert Data Penonton" << endl;
        cout << "6. [e] Delete Data Penonton" << endl;
        cout << "7. [h] Find Data Penonton" << endl;
        cout << "8. [k] Show All Data Penonton" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            Film f;
            cout << "ID Film      : "; getline(cin, f.id);
            cout << "Judul Film   : "; getline(cin, f.judul);
            cout << "Genre Film   : "; getline(cin, f.genre);
            cout << "Durasi (mnt) : "; cin >> f.durasi;
            cin.ignore();
            insertFilm(LP, f);
        } else if (pilihan == 2) {
            string id;
            cout << "Masukkan ID Film yang akan dihapus: ";
            getline(cin, id);
            deleteFilm(LP, id);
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
            cout << "Umur Penonton : "; cin >> p.umur;
            cin.ignore();
            cout << "Kota Asal     : "; getline(cin, p.kota);
            insertPenonton(LC, p);
        } else if (pilihan == 6) {
            string id;
            cout << "Masukkan ID Penonton yang akan dihapus: ";
            getline(cin, id);
            deletePenonton(LC, id);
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
        } else if (pilihan == 0) {
            cout << "Program selesai." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilihan != 0);

    return 0;
}
