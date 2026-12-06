#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

// ==================== TIPE DATA INFO ====================
struct Film {
    string id;
    string judul;
    string genre;
    int durasi; // dalam menit (memenuhi syarat minimal 1 atribut numerik)
};

struct Penonton {
    string id;
    string nama;
    int umur;   // dalam tahun (memenuhi syarat minimal 1 atribut numerik)
    string kota;
};

struct InfoRelasi {
    string tanggal;
    int rating; // 1 sampai 10
};

// ==================== POINTER & ELEMEN ====================
typedef struct elmParent *adrParent;
typedef struct elmChild *adrChild;
typedef struct elmRelasi *adrRelasi;

// List Parent: Single Linked List (Data Film)
struct elmParent {
    Film info;
    adrParent next;
};

struct ListParent {
    adrParent first;
};

// List Child: Double Linked List (Data Penonton)
struct elmChild {
    Penonton info;
    adrChild next;
    adrChild prev;
};

struct ListChild {
    adrChild first;
    adrChild last;
};

// List Relasi: Single Linked List (MLL Tipe B - didefinisikan bersama)
struct elmRelasi {
    InfoRelasi info;
    adrParent parent;
    adrChild child;
    adrRelasi next;
};

struct ListRelasi {
    adrRelasi first;
};

// ==================== PRIMITIF LIST ====================
void createListFilm(ListParent &LP);
void createListPenonton(ListChild &LC);
void createListRelasi(ListRelasi &LR);

adrParent alokasiFilm(Film data);
adrChild alokasiPenonton(Penonton data);

// ==================== FITUR PROGRESS 1 (40% = 8 DARI 20 SPESIFIKASI / 40 POIN) ====================
// PIC: Dwiki Andika (List Film - Single Linked List)
void insertFilm(ListParent &LP, Film data);       // Spesifikasi a (5 poin)
void deleteFilm(ListParent &LP, string id);       // Spesifikasi d (5 poin)
adrParent findFilm(ListParent LP, string id);     // Spesifikasi g (5 poin)
void showAllFilm(ListParent LP);                  // Spesifikasi j (5 poin)

// PIC: Putu Keysya Natalie (List Penonton - Double Linked List)
void insertPenonton(ListChild &LC, Penonton data); // Spesifikasi b (5 poin)
void deletePenonton(ListChild &LC, string id);     // Spesifikasi e (5 poin)
adrChild findPenonton(ListChild LC, string id);    // Spesifikasi h (5 poin)
void showAllPenonton(ListChild LC);                // Spesifikasi k (5 poin)

#endif // MLL_H_INCLUDED
