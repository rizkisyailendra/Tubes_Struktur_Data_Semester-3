#include "keluarga.h"

void createListParent(ListParent &LP) {
    LP.first = NULL;
    LP.last = NULL;
}

void createListChild(ListChild &LC) {
    LC.first = NULL;
    LC.last = NULL;
}

adrParent createParent(string namaAyah, string namaIbu) {
    adrParent P = new elmParent;
    P->namaAyah = namaAyah;
    P->namaIbu = namaIbu;
    P->next = NULL;
    P->prev = NULL;
    P->firstRelasi = NULL;
    return P;
}

void insertParent(ListParent &LP, adrParent P) {
    if (LP.first == NULL) {
        LP.first = P;
        LP.last = P;
    } else {
        P->prev = LP.last;
        LP.last->next = P;
        LP.last = P;
    }
}

adrParent findParent(ListParent LP, string namaAyah, string namaIbu) {
    adrParent P = LP.first;
    while (P != NULL) {
        if (P->namaAyah == namaAyah && P->namaIbu == namaIbu) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

void deleteParent(ListParent &LP, string namaAyah, string namaIbu) {
    adrParent P = findParent(LP, namaAyah, namaIbu);
    if (P == NULL) {
        cout << "Data orang tua tidak ditemukan.\n";
        return;
    }

    deleteAllRelasiOfParent(P);

    if (P == LP.first && P == LP.last) {
        LP.first = NULL;
        LP.last = NULL;
    } else if (P == LP.first) {
        LP.first = P->next;
        LP.first->prev = NULL;
    } else if (P == LP.last) {
        LP.last = P->prev;
        LP.last->next = NULL;
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }

    delete P;
    cout << "Data orang tua berhasil dihapus.\n";
}

void printParent(ListParent LP) {
    if (LP.first == NULL) {
        cout << "Data orang tua masih kosong.\n";
        return;
    }
    adrParent P = LP.first;
    int i = 1;
    while (P != NULL) {
        cout << i++ << ". " << P->namaAyah << " & " << P->namaIbu << "\n";
        P = P->next;
    }
}

adrChild createChild(string namaAnak, string jenisKelamin, int umur) {
    adrChild C = new elmChild;
    C->namaAnak = namaAnak;
    C->jenisKelamin = jenisKelamin;
    C->umur = umur;
    C->next = NULL;
    C->prev = NULL;
    return C;
}

void insertChild(ListChild &LC, adrChild C) {
    if (LC.first == NULL) {
        LC.first = C;
        LC.last = C;
    } else {
        C->prev = LC.last;
        LC.last->next = C;
        LC.last = C;
    }
}

adrChild findChild(ListChild LC, string namaAnak) {
    adrChild C = LC.first;
    while (C != NULL) {
        if (C->namaAnak == namaAnak) {
            return C;
        }
        C = C->next;
    }
    return NULL;
}

void deleteChild(ListParent &LP, ListChild &LC, string namaAnak) {
    adrChild C = findChild(LC, namaAnak);
    if (C == NULL) {
        cout << "Data anak tidak ditemukan.\n";
        return;
    }

    adrParent P = LP.first;
    while (P != NULL) {
        deleteRelasiToChild(P, C);
        P = P->next;
    }

    if (C == LC.first && C == LC.last) {
        LC.first = NULL;
        LC.last = NULL;
    } else if (C == LC.first) {
        LC.first = C->next;
        LC.first->prev = NULL;
    } else if (C == LC.last) {
        LC.last = C->prev;
        LC.last->next = NULL;
    } else {
        C->prev->next = C->next;
        C->next->prev = C->prev;
    }

    delete C;
    cout << "Data anak berhasil dihapus.\n";
}

void printChild(ListChild LC) {
    if (LC.first == NULL) {
        cout << "Data anak masih kosong.\n";
        return;
    }
    adrChild C = LC.first;
    int i = 1;
    while (C != NULL) {
        cout << i++ << ". " << C->namaAnak << " (" << C->jenisKelamin << ", " << C->umur << " th)\n";
        C = C->next;
    }
}

adrRelasi createRelasi(adrChild C, string statusRelasi) {
    adrRelasi R = new elmRelasi;
    R->toChild = C;
    R->statusRelasi = statusRelasi;
    R->next = NULL;
    return R;
}

adrRelasi findRelasi(adrParent P, adrChild C) {
    adrRelasi R = P->firstRelasi;
    while (R != NULL) {
        if (R->toChild == C) {
            return R;
        }
        R = R->next;
    }
    return NULL;
}

bool isRelated(adrParent P, adrChild C) {
    return findRelasi(P, C) != NULL;
}

void connectParentChild(ListParent &LP, ListChild &LC, string namaAyah, string namaIbu, string namaAnak, string statusRelasi) {
    adrParent P = findParent(LP, namaAyah, namaIbu);
    adrChild C = findChild(LC, namaAnak);

    if (P == NULL || C == NULL) {
        cout << "Orang tua atau anak tidak ditemukan.\n";
        return;
    }
    if (isRelated(P, C)) {
        cout << "Relasi sudah ada sebelumnya.\n";
        return;
    }

    adrRelasi R = createRelasi(C, statusRelasi);
    if (P->firstRelasi == NULL) {
        P->firstRelasi = R;
    } else {
        adrRelasi Q = P->firstRelasi;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = R;
    }
    cout << "Relasi (" << statusRelasi << ") berhasil ditambahkan.\n";
}

void deleteAllRelasiOfParent(adrParent P) {
    adrRelasi R = P->firstRelasi;
    while (R != NULL) {
        adrRelasi hapus = R;
        R = R->next;
        delete hapus;
    }
    P->firstRelasi = NULL;
}

void deleteRelasiToChild(adrParent P, adrChild C) {
    adrRelasi R = P->firstRelasi;
    adrRelasi prev = NULL;

    while (R != NULL) {
        if (R->toChild == C) {
            adrRelasi hapus = R;
            if (prev == NULL) {
                P->firstRelasi = R->next;
                R = P->firstRelasi;
            } else {
                prev->next = R->next;
                R = prev->next;
            }
            delete hapus;
        } else {
            prev = R;
            R = R->next;
        }
    }
}

void printAll(ListParent LP, ListChild LC) {
    cout << "\n--- Data Anak & Orang Tuanya ---\n";
    if (LC.first == NULL) {
        cout << "Belum ada data anak.\n";
    } else {
        adrChild C = LC.first;
        int i = 1;
        while (C != NULL) {
            cout << i++ << ". " << C->namaAnak << " (" << C->jenisKelamin << ", " << C->umur << " th)\n";
            cout << "   Orang tua: ";
            adrParent P = LP.first;
            bool ada = false;
            while (P != NULL) {
                adrRelasi R = findRelasi(P, C);
                if (R != NULL) {
                    if (ada) cout << ", ";
                    cout << P->namaAyah << " & " << P->namaIbu << " [" << R->statusRelasi << "]";
                    ada = true;
                }
                P = P->next;
            }
            if (!ada) cout << "-";
            cout << "\n";
            C = C->next;
        }
    }

    cout << "\n--- Pasangan Orang Tua Tanpa Anak ---\n";
    adrParent P = LP.first;
    bool kosong = true;
    while (P != NULL) {
        if (P->firstRelasi == NULL) {
            cout << "- " << P->namaAyah << " & " << P->namaIbu << "\n";
            kosong = false;
        }
        P = P->next;
    }
    if (kosong) cout << "Tidak ada.\n";
}

void printChildOfParent(ListParent LP, string namaAyah, string namaIbu) {
    adrParent P = findParent(LP, namaAyah, namaIbu);
    if (P == NULL) {
        cout << "Data orang tua tidak ditemukan.\n";
        return;
    }

    cout << "\nAnak dari " << P->namaAyah << " & " << P->namaIbu << ":\n";
    if (P->firstRelasi == NULL) {
        cout << "Belum memiliki anak.\n";
        return;
    }

    adrRelasi R = P->firstRelasi;
    int i = 1;
    while (R != NULL) {
        cout << i++ << ". " << R->toChild->namaAnak
             << " (" << R->toChild->jenisKelamin << ", " << R->toChild->umur << " th)"
             << " - Anak " << R->statusRelasi << "\n";
        R = R->next;
    }
}

void printParentOfChild(ListParent LP, ListChild LC, string namaAnak) {
    adrChild C = findChild(LC, namaAnak);
    if (C == NULL) {
        cout << "Data anak tidak ditemukan.\n";
        return;
    }

    cout << "\nOrang tua dari " << C->namaAnak << ":\n";
    adrParent P = LP.first;
    int i = 1;
    bool ada = false;
    while (P != NULL) {
        adrRelasi R = findRelasi(P, C);
        if (R != NULL) {
            cout << i++ << ". " << P->namaAyah << " & " << P->namaIbu
                 << " (Orang Tua " << R->statusRelasi << ")\n";
            ada = true;
        }
        P = P->next;
    }
    if (!ada) cout << "Belum terhubung dengan orang tua.\n";
}

int countChild(adrParent P) {
    int n = 0;
    adrRelasi R = P->firstRelasi;
    while (R != NULL) {
        n++;
        R = R->next;
    }
    return n;
}

void printMinMaxChildParent(ListParent LP) {
    if (LP.first == NULL) {
        cout << "Data orang tua masih kosong.\n";
        return;
    }

    adrParent P = LP.first;
    int minAnak = countChild(P);
    int maxAnak = minAnak;

    while (P != NULL) {
        int jml = countChild(P);
        if (jml < minAnak) minAnak = jml;
        if (jml > maxAnak) maxAnak = jml;
        P = P->next;
    }

    cout << "\nOrang tua anak terbanyak (" << maxAnak << " anak):\n";
    P = LP.first;
    while (P != NULL) {
        if (countChild(P) == maxAnak) {
            cout << "- " << P->namaAyah << " & " << P->namaIbu << "\n";
        }
        P = P->next;
    }

    cout << "Orang tua anak tersedikit (" << minAnak << " anak):\n";
    P = LP.first;
    while (P != NULL) {
        if (countChild(P) == minAnak) {
            cout << "- " << P->namaAyah << " & " << P->namaIbu << "\n";
        }
        P = P->next;
    }
}
