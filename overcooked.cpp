#include "overcooked.h"

void createListResep(ListResep &LR) {
    LR.first = NULL;
}

adrResep createElmResep(int id, string nama, int poin) {
    adrResep P = new ElmResep;
    P->info.idResep = id;
    P->info.namaResep = nama;
    P->info.poin = poin;
    P->next = NULL;
    P->firstBahan = NULL;
    return P;
}

adrBahan createElmBahan(string namaBahan, string proses) {
    adrBahan B = new ElmBahan;
    B->info.namaBahan = namaBahan;
    B->info.proses = proses;
    B->next = NULL;
    return B;
}

void insertLastResep(ListResep &LR, adrResep P) {
    if (LR.first == NULL) {
        LR.first = P;
    } else {
        adrResep Q = LR.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void insertLastBahan(adrResep R, adrBahan B) {
    if (R == NULL) return;
    if (R->firstBahan == NULL) {
        R->firstBahan = B;
    } else {
        adrBahan Q = R->firstBahan;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = B;
    }
}

adrResep findResep(ListResep LR, string namaResep) {
    adrResep P = LR.first;
    while (P != NULL) {
        if (P->info.namaResep == namaResep) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

void deleteResep(ListResep &LR, string namaResep) {
    adrResep P = LR.first;
    adrResep prev = NULL;

    while (P != NULL && P->info.namaResep != namaResep) {
        prev = P;
        P = P->next;
    }

    if (P == NULL) {
        cout << "Resep tidak ditemukan." << endl;
        return;
    }

    adrBahan B = P->firstBahan;
    while (B != NULL) {
        adrBahan tempB = B;
        B = B->next;
        delete tempB;
    }

    if (prev == NULL) {
        LR.first = P->next;
    } else {
        prev->next = P->next;
    }
    delete P;
    cout << "Resep '" << namaResep << "' berhasil dihapus." << endl;
}

void showResepDetail(adrResep R) {
    if (R == NULL) {
        cout << "Resep tidak ditemukan." << endl;
        return;
    }
    cout << "[" << R->info.idResep << "] " << R->info.namaResep
         << " (Poin: " << R->info.poin << ")" << endl;
    adrBahan B = R->firstBahan;
    int no = 1;
    while (B != NULL) {
        cout << "    " << no << ". " << B->info.namaBahan
             << " [" << B->info.proses << "]" << endl;
        B = B->next;
        no++;
    }
}

void showAllResep(ListResep LR) {
    if (LR.first == NULL) {
        cout << "Buku resep masih kosong." << endl;
        return;
    }
    adrResep P = LR.first;
    cout << "\n=== BUKU RESEP DAPUR ===" << endl;
    while (P != NULL) {
        showResepDetail(P);
        P = P->next;
    }
}

void createListOrder(ListOrder &LO) {
    LO.first = NULL;
    LO.last = NULL;
}

adrOrder createElmOrder(int idOrder, string namaMenu, int sisaWaktu) {
    adrOrder P = new ElmOrder;
    P->info.idOrder = idOrder;
    P->info.namaMenu = namaMenu;
    P->info.sisaWaktu = sisaWaktu;
    P->next = NULL;
    P->prev = NULL;
    return P;
}

void insertLastOrder(ListOrder &LO, adrOrder P) {
    if (LO.first == NULL) {
        LO.first = P;
        LO.last = P;
    } else {
        P->prev = LO.last;
        LO.last->next = P;
        LO.last = P;
    }
}

void deleteFirstOrder(ListOrder &LO, adrOrder &P) {
    if (LO.first == NULL) {
        P = NULL;
    } else if (LO.first == LO.last) {
        P = LO.first;
        LO.first = NULL;
        LO.last = NULL;
    } else {
        P = LO.first;
        LO.first = P->next;
        LO.first->prev = NULL;
        P->next = NULL;
    }
}

void deleteLastOrder(ListOrder &LO, adrOrder &P) {
    if (LO.first == NULL) {
        P = NULL;
    } else if (LO.first == LO.last) {
        P = LO.last;
        LO.first = NULL;
        LO.last = NULL;
    } else {
        P = LO.last;
        LO.last = P->prev;
        LO.last->next = NULL;
        P->prev = NULL;
    }
}

void deleteOrder(ListOrder &LO, adrOrder P) {
    if (P == NULL || LO.first == NULL) return;

    adrOrder temp = NULL;
    if (P == LO.first) {
        deleteFirstOrder(LO, temp);
    } else if (P == LO.last) {
        deleteLastOrder(LO, temp);
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
        P->next = NULL;
        P->prev = NULL;
        temp = P;
    }
    delete temp;
}

void showAllOrder(ListOrder LO, adrOrder fokusOrder) {
    if (LO.first == NULL) {
        cout << "Tidak ada pesanan aktif saat ini." << endl;
        return;
    }
    adrOrder P = LO.first;
    cout << "\n=== DAFTAR PESANAN AKTIF (ORDER BAR) ===" << endl;
    while (P != NULL) {
        if (P == fokusOrder) {
            cout << " -> ";
        } else {
            cout << "    ";
        }
        cout << "[ID: " << P->info.idOrder
             << " | Menu: " << P->info.namaMenu
             << " | Sisa Waktu: " << P->info.sisaWaktu << "s]" << endl;
        P = P->next;
    }
}

int countOrder(ListOrder LO) {
    int total = 0;
    adrOrder P = LO.first;
    while (P != NULL) {
        total++;
        P = P->next;
    }
    return total;
}

bool validasiHidangan(ListResep LR, string namaMenu) {
    adrResep R = findResep(LR, namaMenu);
    if (R == NULL) {
        cout << "Resep untuk menu ini tidak ditemukan di buku resep." << endl;
        return false;
    }

    cout << "\n--- Proses Memasak: " << namaMenu << " ---" << endl;
    cout << "Masukkan bahan dan proses olah sesuai urutan resep:" << endl;

    adrBahan B = R->firstBahan;
    int step = 1;
    bool semuaCocok = true;

    while (B != NULL) {
        string inputBahan, inputProses;
        cout << "Bahan ke-" << step << " (Nama Bahan): ";
        getline(cin, inputBahan);
        cout << "Bahan ke-" << step << " (Proses Olah): ";
        getline(cin, inputProses);

        if (inputBahan != B->info.namaBahan || inputProses != B->info.proses) {
            semuaCocok = false;
        }
        B = B->next;
        step++;
    }
    return semuaCocok;
}

void updateWaktuPesanan(ListOrder &LO, int waktuAksi, int &skor, adrOrder &fokusOrder) {
    adrOrder P = LO.first;
    while (P != NULL) {
        adrOrder nextNode = P->next;
        P->info.sisaWaktu -= waktuAksi;

        if (P->info.sisaWaktu <= 0) {
            cout << "[TIMEOUT] Pesanan ID " << P->info.idOrder
                 << " (" << P->info.namaMenu << ") hangus! Skor -20." << endl;
            skor -= 20;

            if (P == fokusOrder) {
                if (P->next != NULL) {
                    fokusOrder = P->next;
                } else if (P->prev != NULL) {
                    fokusOrder = P->prev;
                } else {
                    fokusOrder = NULL;
                }
            }
            deleteOrder(LO, P);
        }
        P = nextNode;
    }
}

void sajikanPesanan(ListOrder &LO, ListResep LR, adrOrder &fokusOrder, int &skor) {
    if (fokusOrder == NULL) {
        cout << "Tidak ada pesanan yang sedang dipilih." << endl;
        return;
    }

    string targetMenu = fokusOrder->info.namaMenu;
    int targetId = fokusOrder->info.idOrder;

    bool valid = validasiHidangan(LR, targetMenu);

    if (valid) {
        adrResep R = findResep(LR, targetMenu);
        int poin = (R != NULL) ? R->info.poin : 0;
        skor += poin;
        cout << "\n[BERHASIL] Pesanan ID " << targetId << " (" << targetMenu
             << ") disajikan! Skor +" << poin << "." << endl;

        adrOrder targetHapus = fokusOrder;
        if (fokusOrder->next != NULL) {
            fokusOrder = fokusOrder->next;
        } else if (fokusOrder->prev != NULL) {
            fokusOrder = fokusOrder->prev;
        } else {
            fokusOrder = NULL;
        }
        deleteOrder(LO, targetHapus);
    } else {
        cout << "\n[GAGAL] Bahan atau proses olah tidak sesuai resep! Pesanan belum selesai." << endl;
    }

    updateWaktuPesanan(LO, 15, skor, fokusOrder);
}

void initResepBawaan(ListResep &LR) {
    adrResep r1 = createElmResep(1, "Classic Burger", 50);
    insertLastBahan(r1, createElmBahan("Roti", "Siap"));
    insertLastBahan(r1, createElmBahan("Daging", "Goreng"));
    insertLastBahan(r1, createElmBahan("Selada", "Potong"));
    insertLastResep(LR, r1);

    adrResep r2 = createElmResep(2, "Fresh Salad", 30);
    insertLastBahan(r2, createElmBahan("Selada", "Potong"));
    insertLastBahan(r2, createElmBahan("Tomat", "Potong"));
    insertLastResep(LR, r2);

    adrResep r3 = createElmResep(3, "Tomato Soup", 40);
    insertLastBahan(r3, createElmBahan("Tomat", "Potong"));
    insertLastBahan(r3, createElmBahan("Tomat", "Rebus"));
    insertLastResep(LR, r3);
}

void menuKelolaResep(ListResep &LR, int &nextResepId) {
    int pil = -1;
    while (pil != 0) {
        cout << "\n--- KELOLA BUKU RESEP (MLL) ---" << endl;
        cout << "1. Lihat Semua Resep" << endl;
        cout << "2. Tambah Resep Baru" << endl;
        cout << "3. Hapus Resep" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilihan: ";
        cin >> pil;
        cin.ignore();

        if (pil == 1) {
            showAllResep(LR);
        } else if (pil == 2) {
            string nama;
            int poin, jmlBahan;
            cout << "Nama Resep Baru: ";
            getline(cin, nama);
            cout << "Poin Resep: ";
            cin >> poin;
            cout << "Jumlah Bahan: ";
            cin >> jmlBahan;
            cin.ignore();

            adrResep R = createElmResep(nextResepId++, nama, poin);
            for (int i = 1; i <= jmlBahan; i++) {
                string bNama, bProses;
                cout << "  Nama Bahan ke-" << i << ": ";
                getline(cin, bNama);
                cout << "  Proses Olah ke-" << i << ": ";
                getline(cin, bProses);
                insertLastBahan(R, createElmBahan(bNama, bProses));
            }
            insertLastResep(LR, R);
            cout << "Resep berhasil ditambahkan." << endl;
        } else if (pil == 3) {
            string nama;
            cout << "Nama Resep yang akan dihapus: ";
            getline(cin, nama);
            deleteResep(LR, nama);
        }
    }
}

void jalankanAplikasi() {
    ListResep LR;
    ListOrder LO;
    createListResep(LR);
    createListOrder(LO);
    initResepBawaan(LR);

    int skor = 0;
    int nextOrderId = 1;
    int nextResepId = 4;
    adrOrder fokusOrder = NULL;

    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n=========================================" << endl;
        cout << "      OVERCOOKED CONSOLE SIMULATOR       " << endl;
        cout << "=========================================" << endl;
        cout << "Skor: " << skor << " | Pesanan Aktif: " << countOrder(LO) << endl;
        if (fokusOrder != NULL) {
            cout << "Fokus Saat Ini: [ID: " << fokusOrder->info.idOrder
                 << " | " << fokusOrder->info.namaMenu
                 << " | Sisa Waktu: " << fokusOrder->info.sisaWaktu << "s]" << endl;
        } else {
            cout << "Fokus Saat Ini: (Kosong)" << endl;
        }
        cout << "-----------------------------------------" << endl;
        cout << "1. Tambah Pesanan Masuk" << endl;
        cout << "2. Lihat Semua Pesanan Aktif" << endl;
        cout << "3. Geser Fokus ke Pesanan Sebelumnya (Prev)" << endl;
        cout << "4. Geser Fokus ke Pesanan Berikutnya (Next)" << endl;
        cout << "5. Cek Resep Pesanan Fokus" << endl;
        cout << "6. Masak & Sajikan Pesanan Fokus" << endl;
        cout << "7. Kelola Buku Resep" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            showAllResep(LR);
            string menu;
            int waktu;
            cout << "\nMasukkan Nama Menu Pesanan: ";
            getline(cin, menu);

            if (findResep(LR, menu) == NULL) {
                cout << "Menu tidak tersedia di Buku Resep." << endl;
            } else {
                cout << "Batas Waktu Pesanan (detik, misal 60): ";
                cin >> waktu;
                cin.ignore();
                adrOrder O = createElmOrder(nextOrderId++, menu, waktu);
                insertLastOrder(LO, O);
                if (fokusOrder == NULL) {
                    fokusOrder = LO.first;
                }
                cout << "Pesanan berhasil masuk ke Order Bar." << endl;
            }
        } else if (pilihan == 2) {
            showAllOrder(LO, fokusOrder);
        } else if (pilihan == 3) {
            if (fokusOrder != NULL && fokusOrder->prev != NULL) {
                fokusOrder = fokusOrder->prev;
                cout << "Fokus digeser ke pesanan sebelumnya." << endl;
            } else {
                cout << "Sudah berada di pesanan paling depan atau list kosong." << endl;
            }
        } else if (pilihan == 4) {
            if (fokusOrder != NULL && fokusOrder->next != NULL) {
                fokusOrder = fokusOrder->next;
                cout << "Fokus digeser ke pesanan berikutnya." << endl;
            } else {
                cout << "Sudah berada di pesanan paling belakang atau list kosong." << endl;
            }
        } else if (pilihan == 5) {
            if (fokusOrder == NULL) {
                cout << "Tidak ada pesanan yang sedang dipilih." << endl;
            } else {
                adrResep R = findResep(LR, fokusOrder->info.namaMenu);
                cout << "\n--- RESEP UNTUK PESANAN ID " << fokusOrder->info.idOrder << " ---" << endl;
                showResepDetail(R);
            }
        } else if (pilihan == 6) {
            sajikanPesanan(LO, LR, fokusOrder, skor);
        } else if (pilihan == 7) {
            menuKelolaResep(LR, nextResepId);
        } else if (pilihan == 0) {
            cout << "Terima kasih telah bermain! Skor Akhir: " << skor << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}
