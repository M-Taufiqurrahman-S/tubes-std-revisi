#ifndef OVERCOOKED_H
#define OVERCOOKED_H

#include <iostream>
using namespace std;

typedef struct ElmBahan* adrBahan;
typedef struct ElmResep* adrResep;
typedef struct ElmOrder* adrOrder;

struct Bahan {
    string namaBahan;
    string proses;
};

struct ElmBahan {
    Bahan info;
    adrBahan next;
};

struct Resep {
    int idResep;
    string namaResep;
    int poin;
};

struct ElmResep {
    Resep info;
    adrResep next;
    adrBahan firstBahan;
};

struct ListResep {
    adrResep first;
};

struct Pesanan {
    int idOrder;
    string namaMenu;
    int sisaWaktu;
};

struct ElmOrder {
    Pesanan info;
    adrOrder next;
    adrOrder prev;
};

struct ListOrder {
    adrOrder first;
    adrOrder last;
};

void createListResep(ListResep &LR);
adrResep createElmResep(int id, string nama, int poin);
adrBahan createElmBahan(string namaBahan, string proses);
void insertLastResep(ListResep &LR, adrResep P);
void insertLastBahan(adrResep R, adrBahan B);
adrResep findResep(ListResep LR, string namaResep);
void deleteResep(ListResep &LR, string namaResep);
void showAllResep(ListResep LR);
void showResepDetail(adrResep R);

void createListOrder(ListOrder &LO);
adrOrder createElmOrder(int idOrder, string namaMenu, int sisaWaktu);
void insertLastOrder(ListOrder &LO, adrOrder P);
void deleteFirstOrder(ListOrder &LO, adrOrder &P);
void deleteLastOrder(ListOrder &LO, adrOrder &P);
void deleteOrder(ListOrder &LO, adrOrder P);
void showAllOrder(ListOrder LO, adrOrder fokusOrder);
int countOrder(ListOrder LO);

bool validasiHidangan(ListResep LR, string namaMenu);
void updateWaktuPesanan(ListOrder &LO, int waktuAksi, int &skor, adrOrder &fokusOrder);
void sajikanPesanan(ListOrder &LO, ListResep LR, adrOrder &fokusOrder, int &skor);

void initResepBawaan(ListResep &LR);
void menuKelolaResep(ListResep &LR, int &nextResepId);
void jalankanAplikasi();

#endif
