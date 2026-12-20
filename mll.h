#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
#include <iomanip>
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

adrRelasi alokasiRelasi(adrParent P, adrChild C, InfoRelasi info);

void insertRelasi(ListRelasi &LR, ListParent LP, ListChild LC, string idFilm, string idPenonton, InfoRelasi info);  
void deleteRelasi(ListRelasi &LR, ListParent LP, ListChild LC, string idFilm, string idPenonton);                  
adrRelasi findRelasi(ListRelasi LR, adrParent P, adrChild C);                                                       

void showPenontonDariFilm(ListParent LP, ListRelasi LR, string idFilm);        
void showFilmDariPenonton(ListChild LC, ListRelasi LR, string idPenonton);     
void showFilmBesertaPenonton(ListParent LP, ListRelasi LR);                      
void showPenontonBesertaFilm(ListChild LC, ListRelasi LR);                       
int countPenontonDariFilm(ListRelasi LR, adrParent P);                           

// ---- Fitur tambahan agar sama dengan UI web ----
void searchFilm(ListParent LP, string keyword);
void searchPenonton(ListChild LC, string keyword);
void showAllRelasi(ListRelasi LR);
void showRingkasan(ListParent LP, ListChild LC, ListRelasi LR);
void muatDataContoh(ListParent &LP, ListChild &LC, ListRelasi &LR);
void kosongkanData(ListParent &LP, ListChild &LC, ListRelasi &LR);

#endif
