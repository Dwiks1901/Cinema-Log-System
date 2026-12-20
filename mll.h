#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct Film {
    string id;
    string judul;
    string genre;
    int durasi; 
};

struct Penonton {
    string id;
    string nama;
    int umur;   
    string kota;
};

struct InfoRelasi {
    string tanggal;
    int rating; 
};

typedef struct elmParent *adrParent;
typedef struct elmChild *adrChild;
typedef struct elmRelasi *adrRelasi;

struct elmParent {
    Film info;
    adrParent next;
};

struct ListParent {
    adrParent first;
};

struct elmChild {
    Penonton info;
    adrChild next;
    adrChild prev;
};

struct ListChild {
    adrChild first;
    adrChild last;
};

struct elmRelasi {
    InfoRelasi info;
    adrParent parent;
    adrChild child;
    adrRelasi next;
};

struct ListRelasi {
    adrRelasi first;
};

void createListFilm(ListParent &LP);
void createListPenonton(ListChild &LC);
void createListRelasi(ListRelasi &LR);

adrParent alokasiFilm(Film data);
adrChild alokasiPenonton(Penonton data);

void insertFilm(ListParent &LP, Film data);     
void deleteFilm(ListParent &LP, ListRelasi &LR, string id);
adrParent findFilm(ListParent LP, string id);    
void showAllFilm(ListParent LP);                  

void insertPenonton(ListChild &LC, Penonton data); 
void deletePenonton(ListChild &LC, ListRelasi &LR, string id);
adrChild findPenonton(ListChild LC, string id);   
void showAllPenonton(ListChild LC);                

/* ===================== PROGRESS 2 : LIST RELASI & PENELUSURAN ===================== */
adrRelasi alokasiRelasi(adrParent P, adrChild C, InfoRelasi info);

void insertRelasi(ListRelasi &LR, ListParent LP, ListChild LC, string idFilm, string idPenonton, InfoRelasi info);  // [c]
void deleteRelasi(ListRelasi &LR, ListParent LP, ListChild LC, string idFilm, string idPenonton);                   // [f]
adrRelasi findRelasi(ListRelasi LR, adrParent P, adrChild C);                                                       // [i]

void showPenontonDariFilm(ListParent LP, ListRelasi LR, string idFilm);          // [l]
void showFilmDariPenonton(ListChild LC, ListRelasi LR, string idPenonton);       // [m]
void showFilmBesertaPenonton(ListParent LP, ListRelasi LR);                      // [n]
void showPenontonBesertaFilm(ListChild LC, ListRelasi LR);                       // [o]
int countPenontonDariFilm(ListRelasi LR, adrParent P);                           // [p]

/* ===================== PROGRESS 3 : COUNT LANJUTAN & EDIT RELASI ===================== */
int countFilmDariPenonton(ListRelasi LR, adrChild C);                            // [q]
int countPenontonTanpaFilm(ListChild LC, ListRelasi LR);                         // [r]
int countFilmTanpaPenonton(ListParent LP, ListRelasi LR);                        // [s]

void editPenontonDariFilm(ListRelasi &LR, ListParent LP, ListChild LC,
                          string idFilm, string idPenontonLama, string idPenontonBaru);   // [t] ganti penonton dari film
void editFilmDariPenonton(ListRelasi &LR, ListParent LP, ListChild LC,
                          string idPenonton, string idFilmLama, string idFilmBaru);       // [t] ganti film dari penonton

#endif 
