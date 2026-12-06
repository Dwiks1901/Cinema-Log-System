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

void deleteFilm(ListParent &LP, string id) {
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

    if (P == LP.first) {
        LP.first = P->next;
    } else {
        prev->next = P->next;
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

void deletePenonton(ListChild &LC, string id) {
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
