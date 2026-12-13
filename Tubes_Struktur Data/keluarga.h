#ifndef KELUARGA_H_INCLUDED
#define KELUARGA_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

struct elmParent;
struct elmChild;
struct elmRelasi;

typedef elmParent* adrParent;
typedef elmChild* adrChild;
typedef elmRelasi* adrRelasi;

struct elmParent {
    string namaAyah;
    string namaIbu;
    adrParent next;
    adrParent prev;
    adrRelasi firstRelasi;
};

struct elmChild {
    string namaAnak;
    string jenisKelamin;
    int umur;
    adrChild next;
    adrChild prev;
};

struct elmRelasi {
    adrChild toChild;
    string statusRelasi; // "Kandung atau Angkat"
    adrRelasi next;
};

struct ListParent {
    adrParent first;
    adrParent last;
};

struct ListChild {
    adrChild first;
    adrChild last;
};

void createListParent(ListParent &LP);
void createListChild(ListChild &LC);

// Pengelolaan Parent
adrParent createParent(string namaAyah, string namaIbu);
void insertParent(ListParent &LP, adrParent P);
adrParent findParent(ListParent LP, string namaAyah, string namaIbu);
void deleteParent(ListParent &LP, string namaAyah, string namaIbu);
void printParent(ListParent LP);

// Pengelolaan Child
adrChild createChild(string namaAnak, string jenisKelamin, int umur);
void insertChild(ListChild &LC, adrChild C);
adrChild findChild(ListChild LC, string namaAnak);
void deleteChild(ListParent &LP, ListChild &LC, string namaAnak);
void printChild(ListChild LC);

// Pengelolaan Relasi
adrRelasi createRelasi(adrChild C, string statusRelasi);
adrRelasi findRelasi(adrParent P, adrChild C);
bool isRelated(adrParent P, adrChild C);
void connectParentChild(ListParent &LP, ListChild &LC, string namaAyah, string namaIbu, string namaAnak, string statusRelasi);
void deleteAllRelasiOfParent(adrParent P);
void deleteRelasiToChild(adrParent P, adrChild C);

// Tampilan
void printAll(ListParent LP, ListChild LC);
void printChildOfParent(ListParent LP, string namaAyah, string namaIbu);
void printParentOfChild(ListParent LP, ListChild LC, string namaAnak);
int countChild(adrParent P);
void printMinMaxChildParent(ListParent LP);

#endif
