#include "mll.h"

void createListFilm(ListParent &LP) {
    LP.first = NULL;
}

void createListPenonton(ListChild &LC) {
    LC.first = NULL;
    LC.last = NULL;
}

void createListRelasi(ListRelasi &LR) {
    LR.first = NULL;
}

adrParent alokasiFilm(Film data) {
    adrParent P = new elmParent;
    P->info = data;
    P->next = NULL;
    return P;
}

adrChild alokasiPenonton(Penonton data) {
    adrChild P = new elmChild;
    P->info = data;
    P->next = NULL;
    P->prev = NULL;
    return P;
}


// Fungsi bantu internal: melepas satu elemen relasi dari List Relasi
static void lepasRelasi(ListRelasi &LR, adrRelasi R) {
    if (LR.first == NULL || R == NULL) return;
    if (LR.first == R) {
        LR.first = R->next;
    } else {
        adrRelasi prev = LR.first;
        while (prev->next != NULL && prev->next != R) {
            prev = prev->next;
        }
        if (prev->next == NULL) return;
        prev->next = R->next;
    }
    R->next = NULL;
    delete R;
}

adrParent findFilm(ListParent LP, string id) {
    adrParent P = LP.first;
    while (P != NULL) {
        if (P->info.id == id) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}


void insertFilm(ListParent &LP, Film data) {
    if (findFilm(LP, data.id) != NULL) {
        cout << "[GAGAL] ID Film '" << data.id << "' sudah digunakan! ID film harus unik." << endl;
        return;
    }

    adrParent baru = alokasiFilm(data);
    if (LP.first == NULL) {
        LP.first = baru;
    } else {
        adrParent Q = LP.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = baru;
    }
    cout << "[BERHASIL] Film '" << data.judul << "' (" << data.id << ") berhasil ditambahkan." << endl;
}

void deleteFilm(ListParent &LP, ListRelasi &LR, string id) {
    if (LP.first == NULL) {
        cout << "[GAGAL] List Film masih kosong." << endl;
        return;
    }

    adrParent P = LP.first;
    adrParent prev = NULL;

    while (P != NULL && P->info.id != id) {
        prev = P;
        P = P->next;
    }

    if (P == NULL) {
        cout << "[GAGAL] Film dengan ID '" << id << "' tidak ditemukan." << endl;
        return;
    }

    // hapus semua relasi yang menunjuk ke film ini agar tidak ada pointer menggantung
    int jumlahRelasi = 0;
    adrRelasi R = LR.first;
    while (R != NULL) {
        adrRelasi berikut = R->next;
        if (R->parent == P) {
            lepasRelasi(LR, R);
            jumlahRelasi++;
        }
        R = berikut;
    }

    if (P == LP.first) {
        LP.first = P->next;
    } else {
        prev->next = P->next;
    }

    if (jumlahRelasi > 0) {
        cout << "[INFO] " << jumlahRelasi << " relasi yang terhubung dengan film ini ikut dihapus." << endl;
    }
    cout << "[BERHASIL] Film '" << P->info.judul << "' (" << P->info.id << ") berhasil dihapus." << endl;
    delete P;
}

void showAllFilm(ListParent LP) {
    if (LP.first == NULL) {
        cout << "[INFO] List Film kosong." << endl;
        return;
    }

    cout << "\n--- DAFTAR DATA FILM (PARENT) ---" << endl;
    adrParent P = LP.first;
    int no = 1;
    while (P != NULL) {
        cout << no++ << ". ID: " << P->info.id
             << " | Judul: " << P->info.judul
             << " | Genre: " << P->info.genre
             << " | Durasi: " << P->info.durasi << " menit" << endl;
        P = P->next;
    }
}


adrChild findPenonton(ListChild LC, string id) {
    adrChild P = LC.first;
    while (P != NULL) {
        if (P->info.id == id) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

void insertPenonton(ListChild &LC, Penonton data) {
    if (findPenonton(LC, data.id) != NULL) {
        cout << "[GAGAL] ID Penonton '" << data.id << "' sudah digunakan! ID penonton harus unik." << endl;
        return;
    }

    adrChild baru = alokasiPenonton(data);
    if (LC.first == NULL) {
        LC.first = baru;
        LC.last = baru;
    } else {
        baru->prev = LC.last;
        LC.last->next = baru;
        LC.last = baru;
    }
    cout << "[BERHASIL] Penonton '" << data.nama << "' (" << data.id << ") berhasil ditambahkan." << endl;
}

void deletePenonton(ListChild &LC, ListRelasi &LR, string id) {
    if (LC.first == NULL) {
        cout << "[GAGAL] List Penonton masih kosong." << endl;
        return;
    }

    adrChild P = LC.first;
    while (P != NULL && P->info.id != id) {
        P = P->next;
    }

    if (P == NULL) {
        cout << "[GAGAL] Penonton dengan ID '" << id << "' tidak ditemukan." << endl;
        return;
    }

    // hapus semua relasi yang menunjuk ke penonton ini agar tidak ada pointer menggantung
    int jumlahRelasi = 0;
    adrRelasi R = LR.first;
    while (R != NULL) {
        adrRelasi berikut = R->next;
        if (R->child == P) {
            lepasRelasi(LR, R);
            jumlahRelasi++;
        }
        R = berikut;
    }

    if (P == LC.first && P == LC.last) {
        LC.first = NULL;
        LC.last = NULL;
    } else if (P == LC.first) {
        LC.first = P->next;
        LC.first->prev = NULL;
    } else if (P == LC.last) {
        LC.last = P->prev;
        LC.last->next = NULL;
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }

    if (jumlahRelasi > 0) {
        cout << "[INFO] " << jumlahRelasi << " relasi yang terhubung dengan penonton ini ikut dihapus." << endl;
    }
    cout << "[BERHASIL] Penonton '" << P->info.nama << "' (" << P->info.id << ") berhasil dihapus." << endl;
    delete P;
}

void showAllPenonton(ListChild LC) {
    if (LC.first == NULL) {
        cout << "[INFO] List Penonton kosong." << endl;
        return;
    }

    cout << "\n--- DAFTAR DATA PENONTON (CHILD) ---" << endl;
    adrChild P = LC.first;
    int no = 1;
    while (P != NULL) {
        cout << no++ << ". ID: " << P->info.id
             << " | Nama: " << P->info.nama
             << " | Umur: " << P->info.umur << " tahun"
             << " | Kota: " << P->info.kota << endl;
        P = P->next;
    }
}


/* ===================== PROGRESS 2 : LIST RELASI ===================== */

adrRelasi alokasiRelasi(adrParent P, adrChild C, InfoRelasi info) {
    adrRelasi R = new elmRelasi;
    R->info = info;
    R->parent = P;
    R->child = C;
    R->next = NULL;
    return R;
}

// [i] mencari relasi antara film P dan penonton C (NULL jika tidak ada)
adrRelasi findRelasi(ListRelasi LR, adrParent P, adrChild C) {
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->parent == P && R->child == C) {
            return R;
        }
        R = R->next;
    }
    return NULL;
}

// [c] insert relasi: penonton menonton film, menjadi elemen terakhir List Relasi
void insertRelasi(ListRelasi &LR, ListParent LP, ListChild LC, string idFilm, string idPenonton, InfoRelasi info) {
    adrParent P = findFilm(LP, idFilm);
    if (P == NULL) {
        cout << "[GAGAL] Film dengan ID '" << idFilm << "' tidak ditemukan." << endl;
        return;
    }
    adrChild C = findPenonton(LC, idPenonton);
    if (C == NULL) {
        cout << "[GAGAL] Penonton dengan ID '" << idPenonton << "' tidak ditemukan." << endl;
        return;
    }
    if (findRelasi(LR, P, C) != NULL) {
        cout << "[GAGAL] Relasi antara film '" << idFilm << "' dan penonton '" << idPenonton << "' sudah ada." << endl;
        return;
    }
    if (info.rating < 1 || info.rating > 10) {
        cout << "[GAGAL] Rating harus bernilai 1 sampai 10." << endl;
        return;
    }

    adrRelasi baru = alokasiRelasi(P, C, info);
    if (LR.first == NULL) {
        LR.first = baru;
    } else {
        adrRelasi Q = LR.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = baru;
    }
    cout << "[BERHASIL] Relasi '" << C->info.nama << "' menonton '" << P->info.judul << "' berhasil ditambahkan." << endl;
}

// [f] delete relasi: hanya relasi yang dihapus, data film dan penonton tetap ada
void deleteRelasi(ListRelasi &LR, ListParent LP, ListChild LC, string idFilm, string idPenonton) {
    adrParent P = findFilm(LP, idFilm);
    adrChild C = findPenonton(LC, idPenonton);
    if (P == NULL || C == NULL) {
        cout << "[GAGAL] Film atau penonton tidak ditemukan." << endl;
        return;
    }
    adrRelasi R = findRelasi(LR, P, C);
    if (R == NULL) {
        cout << "[GAGAL] Relasi antara film '" << idFilm << "' dan penonton '" << idPenonton << "' tidak ditemukan." << endl;
        return;
    }
    lepasRelasi(LR, R);
    cout << "[BERHASIL] Relasi '" << C->info.nama << "' menonton '" << P->info.judul << "' berhasil dihapus." << endl;
}

// [l] show data penonton dari film tertentu
void showPenontonDariFilm(ListParent LP, ListRelasi LR, string idFilm) {
    adrParent P = findFilm(LP, idFilm);
    if (P == NULL) {
        cout << "[GAGAL] Film dengan ID '" << idFilm << "' tidak ditemukan." << endl;
        return;
    }

    cout << "\n--- PENONTON DARI FILM '" << P->info.judul << "' (" << P->info.id << ") ---" << endl;
    int no = 1;
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->parent == P) {
            cout << no++ << ". ID: " << R->child->info.id
                 << " | Nama: " << R->child->info.nama
                 << " | Umur: " << R->child->info.umur << " tahun"
                 << " | Kota: " << R->child->info.kota << endl;
        }
        R = R->next;
    }
    if (no == 1) {
        cout << "[INFO] Film ini belum memiliki penonton." << endl;
    }
}

// [m] show data film dari penonton tertentu
void showFilmDariPenonton(ListChild LC, ListRelasi LR, string idPenonton) {
    adrChild C = findPenonton(LC, idPenonton);
    if (C == NULL) {
        cout << "[GAGAL] Penonton dengan ID '" << idPenonton << "' tidak ditemukan." << endl;
        return;
    }

    cout << "\n--- FILM YANG DITONTON '" << C->info.nama << "' (" << C->info.id << ") ---" << endl;
    int no = 1;
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->child == C) {
            cout << no++ << ". ID: " << R->parent->info.id
                 << " | Judul: " << R->parent->info.judul
                 << " | Genre: " << R->parent->info.genre
                 << " | Durasi: " << R->parent->info.durasi << " menit" << endl;
        }
        R = R->next;
    }
    if (no == 1) {
        cout << "[INFO] Penonton ini belum menonton film apa pun." << endl;
    }
}

// [n] show setiap film beserta penonton yang berelasi, termasuk info relasi
void showFilmBesertaPenonton(ListParent LP, ListRelasi LR) {
    if (LP.first == NULL) {
        cout << "[INFO] List Film kosong." << endl;
        return;
    }

    cout << "\n--- SETIAP FILM BESERTA PENONTONNYA ---" << endl;
    adrParent P = LP.first;
    while (P != NULL) {
        cout << "FILM [" << P->info.id << "] " << P->info.judul
             << " | Genre: " << P->info.genre
             << " | Durasi: " << P->info.durasi << " menit" << endl;
        int no = 1;
        adrRelasi R = LR.first;
        while (R != NULL) {
            if (R->parent == P) {
                cout << "    " << no++ << ". " << R->child->info.nama
                     << " (" << R->child->info.id << ")"
                     << " | Rating: " << R->info.rating
                     << " | Tanggal: " << R->info.tanggal << endl;
            }
            R = R->next;
        }
        if (no == 1) {
            cout << "    (belum ada penonton)" << endl;
        }
        P = P->next;
    }
}

// [o] show setiap penonton beserta film yang berelasi, termasuk info relasi
void showPenontonBesertaFilm(ListChild LC, ListRelasi LR) {
    if (LC.first == NULL) {
        cout << "[INFO] List Penonton kosong." << endl;
        return;
    }

    cout << "\n--- SETIAP PENONTON BESERTA FILMNYA ---" << endl;
    adrChild C = LC.first;
    while (C != NULL) {
        cout << "PENONTON [" << C->info.id << "] " << C->info.nama
             << " | Umur: " << C->info.umur << " tahun"
             << " | Kota: " << C->info.kota << endl;
        int no = 1;
        adrRelasi R = LR.first;
        while (R != NULL) {
            if (R->child == C) {
                cout << "    " << no++ << ". " << R->parent->info.judul
                     << " (" << R->parent->info.id << ")"
                     << " | Rating: " << R->info.rating
                     << " | Tanggal: " << R->info.tanggal << endl;
            }
            R = R->next;
        }
        if (no == 1) {
            cout << "    (belum menonton film apa pun)" << endl;
        }
        C = C->next;
    }
}

// [p] count jumlah penonton dari film tertentu
int countPenontonDariFilm(ListRelasi LR, adrParent P) {
    int jumlah = 0;
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->parent == P) {
            jumlah++;
        }
        R = R->next;
    }
    return jumlah;
}


/* ===================== PROGRESS 3 : COUNT LANJUTAN ===================== */

// [q] count jumlah film yang ditonton oleh penonton tertentu
int countFilmDariPenonton(ListRelasi LR, adrChild C) {
    int jumlah = 0;
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->child == C) {
            jumlah++;
        }
        R = R->next;
    }
    return jumlah;
}

// [r] count penonton yang tidak memiliki film (tidak punya relasi sama sekali)
int countPenontonTanpaFilm(ListChild LC, ListRelasi LR) {
    int jumlah = 0;
    adrChild C = LC.first;
    while (C != NULL) {
        if (countFilmDariPenonton(LR, C) == 0) {
            jumlah++;
        }
        C = C->next;
    }
    return jumlah;
}

// [s] count film yang tidak memiliki penonton (tidak punya relasi sama sekali)
int countFilmTanpaPenonton(ListParent LP, ListRelasi LR) {
    int jumlah = 0;
    adrParent P = LP.first;
    while (P != NULL) {
        if (countPenontonDariFilm(LR, P) == 0) {
            jumlah++;
        }
        P = P->next;
    }
    return jumlah;
}


/* ===================== PROGRESS 3 : EDIT RELASI ===================== */

// [t] ganti penonton dari film tertentu: relasi (film, penonton lama) menjadi (film, penonton baru)
void editPenontonDariFilm(ListRelasi &LR, ListParent LP, ListChild LC,
                          string idFilm, string idPenontonLama, string idPenontonBaru) {
    adrParent P = findFilm(LP, idFilm);
    if (P == NULL) {
        cout << "[GAGAL] Film dengan ID '" << idFilm << "' tidak ditemukan." << endl;
        return;
    }
    adrChild lama = findPenonton(LC, idPenontonLama);
    if (lama == NULL) {
        cout << "[GAGAL] Penonton lama dengan ID '" << idPenontonLama << "' tidak ditemukan." << endl;
        return;
    }
    adrChild baru = findPenonton(LC, idPenontonBaru);
    if (baru == NULL) {
        cout << "[GAGAL] Penonton baru dengan ID '" << idPenontonBaru << "' tidak ditemukan." << endl;
        return;
    }
    adrRelasi R = findRelasi(LR, P, lama);
    if (R == NULL) {
        cout << "[GAGAL] Relasi antara film '" << idFilm << "' dan penonton '" << idPenontonLama << "' tidak ditemukan." << endl;
        return;
    }
    if (lama == baru) {
        cout << "[GAGAL] Penonton lama dan penonton baru sama." << endl;
        return;
    }
    if (findRelasi(LR, P, baru) != NULL) {
        cout << "[GAGAL] Film '" << idFilm << "' sudah memiliki relasi dengan penonton '" << idPenontonBaru << "'." << endl;
        return;
    }

    R->child = baru;    // cukup mengubah pointer child pada elemen relasi
    cout << "[BERHASIL] Film '" << P->info.judul << "': penonton '" << lama->info.nama
         << "' diganti menjadi '" << baru->info.nama << "'." << endl;
}

// [t] ganti film dari penonton tertentu: relasi (film lama, penonton) menjadi (film baru, penonton)
void editFilmDariPenonton(ListRelasi &LR, ListParent LP, ListChild LC,
                          string idPenonton, string idFilmLama, string idFilmBaru) {
    adrChild C = findPenonton(LC, idPenonton);
    if (C == NULL) {
        cout << "[GAGAL] Penonton dengan ID '" << idPenonton << "' tidak ditemukan." << endl;
        return;
    }
    adrParent lama = findFilm(LP, idFilmLama);
    if (lama == NULL) {
        cout << "[GAGAL] Film lama dengan ID '" << idFilmLama << "' tidak ditemukan." << endl;
        return;
    }
    adrParent baru = findFilm(LP, idFilmBaru);
    if (baru == NULL) {
        cout << "[GAGAL] Film baru dengan ID '" << idFilmBaru << "' tidak ditemukan." << endl;
        return;
    }
    adrRelasi R = findRelasi(LR, lama, C);
    if (R == NULL) {
        cout << "[GAGAL] Relasi antara penonton '" << idPenonton << "' dan film '" << idFilmLama << "' tidak ditemukan." << endl;
        return;
    }
    if (lama == baru) {
        cout << "[GAGAL] Film lama dan film baru sama." << endl;
        return;
    }
    if (findRelasi(LR, baru, C) != NULL) {
        cout << "[GAGAL] Penonton '" << idPenonton << "' sudah memiliki relasi dengan film '" << idFilmBaru << "'." << endl;
        return;
    }

    R->parent = baru;   // cukup mengubah pointer parent pada elemen relasi
    cout << "[BERHASIL] Penonton '" << C->info.nama << "': film '" << lama->info.judul
         << "' diganti menjadi '" << baru->info.judul << "'." << endl;
}