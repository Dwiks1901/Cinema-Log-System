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
        cout << "[GAGAL] ID Film '" << data.id << "' sudah digunakan. ID film harus unik." << endl;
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
        }
    cout << "[BERHASIL] Film '" << P->info.judul << "' dihapus."
         << (jumlahRelasi > 0 ? " " + to_string(jumlahRelasi) + " relasi ikut dihapus." : "") << endl;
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
        cout << "[GAGAL] ID Penonton '" << data.id << "' sudah digunakan. ID penonton harus unik." << endl;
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
        }
    cout << "[BERHASIL] Penonton '" << P->info.nama << "' dihapus."
         << (jumlahRelasi > 0 ? " " + to_string(jumlahRelasi) + " relasi ikut dihapus." : "") << endl;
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


adrRelasi alokasiRelasi(adrParent P, adrChild C, InfoRelasi info) {
    adrRelasi R = new elmRelasi;
    R->info = info;
    R->parent = P;
    R->child = C;
    R->next = NULL;
    return R;
}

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
    cout << "[BERHASIL] Relasi '" << C->info.nama << "' menonton '" << P->info.judul << "' berhasil dicatat." << endl;
}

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
    cout << "[BERHASIL] Relasi berhasil dihapus." << endl;
}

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


// ---------- Fitur tambahan (selaras dengan UI web) ----------

static string kecil(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = tolower((unsigned char)s[i]);
    return s;
}

static bool memuat(string teks, string kunci) {
    return kecil(teks).find(kecil(kunci)) != string::npos;
}

void searchFilm(ListParent LP, string keyword) {
    int no = 1;
    adrParent P = LP.first;
    while (P != NULL) {
        if (memuat(P->info.id + " " + P->info.judul + " " + P->info.genre, keyword)) {
            if (no == 1) cout << "\n--- HASIL PENCARIAN FILM '" << keyword << "' ---" << endl;
            cout << no++ << ". ID: " << P->info.id
                 << " | Judul: " << P->info.judul
                 << " | Genre: " << P->info.genre
                 << " | Durasi: " << P->info.durasi << " menit" << endl;
        }
        P = P->next;
    }
    if (no == 1) cout << "[TIDAK DITEMUKAN] Tidak ada film yang cocok dengan '" << keyword << "'." << endl;
}

void searchPenonton(ListChild LC, string keyword) {
    int no = 1;
    adrChild P = LC.first;
    while (P != NULL) {
        if (memuat(P->info.id + " " + P->info.nama + " " + P->info.kota, keyword)) {
            if (no == 1) cout << "\n--- HASIL PENCARIAN PENONTON '" << keyword << "' ---" << endl;
            cout << no++ << ". ID: " << P->info.id
                 << " | Nama: " << P->info.nama
                 << " | Umur: " << P->info.umur << " tahun"
                 << " | Kota: " << P->info.kota << endl;
        }
        P = P->next;
    }
    if (no == 1) cout << "[TIDAK DITEMUKAN] Tidak ada penonton yang cocok dengan '" << keyword << "'." << endl;
}

void showAllRelasi(ListRelasi LR) {
    if (LR.first == NULL) {
        cout << "[INFO] Belum ada relasi." << endl;
        return;
    }
    cout << "\n--- RIWAYAT MENONTON ---" << endl;
    int no = 1;
    adrRelasi R = LR.first;
    while (R != NULL) {
        cout << no++ << ". " << R->child->info.nama << " (" << R->child->info.id << ")"
             << " menonton " << R->parent->info.judul << " (" << R->parent->info.id << ")"
             << " | Tanggal: " << R->info.tanggal
             << " | Rating: " << R->info.rating << "/10" << endl;
        R = R->next;
    }
}

void showRingkasan(ListParent LP, ListChild LC, ListRelasi LR) {
    int totalFilm = 0, totalPenonton = 0, totalRelasi = 0, jumlahRating = 0;
    for (adrParent P = LP.first; P != NULL; P = P->next) totalFilm++;
    for (adrChild C = LC.first; C != NULL; C = C->next) totalPenonton++;
    for (adrRelasi R = LR.first; R != NULL; R = R->next) {
        totalRelasi++;
        jumlahRating += R->info.rating;
    }

    adrParent terpopuler = NULL;
    int terbanyak = 0;
    for (adrParent P = LP.first; P != NULL; P = P->next) {
        int n = countPenontonDariFilm(LR, P);
        if (n > terbanyak) {
            terbanyak = n;
            terpopuler = P;
        }
    }

    cout << "\n--- RINGKASAN LAPORAN ---" << endl;
    cout << "Total film         : " << totalFilm << endl;
    cout << "Total penonton     : " << totalPenonton << endl;
    cout << "Total relasi       : " << totalRelasi << endl;
    cout << "Rata-rata rating   : ";
    if (totalRelasi > 0) cout << fixed << setprecision(1) << (double)jumlahRating / totalRelasi << endl;
    else cout << "-" << endl;
    cout << "Film terpopuler    : ";
    if (terpopuler != NULL) cout << terpopuler->info.judul << " (" << terbanyak << " penonton)" << endl;
    else cout << "-" << endl;
}

void kosongkanData(ListParent &LP, ListChild &LC, ListRelasi &LR) {
    while (LR.first != NULL) {
        adrRelasi R = LR.first;
        LR.first = R->next;
        delete R;
    }
    while (LP.first != NULL) {
        adrParent P = LP.first;
        LP.first = P->next;
        delete P;
    }
    while (LC.first != NULL) {
        adrChild C = LC.first;
        LC.first = C->next;
        delete C;
    }
    LC.last = NULL;
    cout << "[BERHASIL] Semua data dikosongkan." << endl;
}

void muatDataContoh(ListParent &LP, ListChild &LC, ListRelasi &LR) {
    kosongkanData(LP, LC, LR);
    insertFilm(LP, {"F01", "Laskar Pelangi", "Drama", 125});
    insertFilm(LP, {"F02", "Pengabdi Setan", "Horor", 107});
    insertFilm(LP, {"F03", "Gundala", "Aksi", 123});
    insertPenonton(LC, {"P01", "Aulia Rahma", 22, "Bandung"});
    insertPenonton(LC, {"P02", "Bagas Pratama", 27, "Jakarta"});
    insertPenonton(LC, {"P03", "Citra Dewi", 19, "Surabaya"});
    insertRelasi(LR, LP, LC, "F01", "P01", {"2025-03-02", 9});
    insertRelasi(LR, LP, LC, "F01", "P02", {"2025-03-05", 8});
    insertRelasi(LR, LP, LC, "F02", "P01", {"2025-03-10", 7});
    insertRelasi(LR, LP, LC, "F03", "P03", {"2025-03-12", 10});
    cout << "[BERHASIL] Data contoh dimuat." << endl;
}
