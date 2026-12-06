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
void deleteFilm(ListParent &LP, string id);       
adrParent findFilm(ListParent LP, string id);    
void showAllFilm(ListParent LP);                  

void insertPenonton(ListChild &LC, Penonton data); 
void deletePenonton(ListChild &LC, string id);     
adrChild findPenonton(ListChild LC, string id);   
void showAllPenonton(ListChild LC);                

#endif 
