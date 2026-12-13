#include <iostream>
#include <string>
#include <cctype>
#include "keluarga.h"

using namespace std;

string trim(string s) {
    size_t awal = s.find_first_not_of(" \t\r\n");
    if (awal == string::npos) return "";
    size_t akhir = s.find_last_not_of(" \t\r\n");
    return s.substr(awal, akhir - awal + 1);
}

string toLowerStr(string s) {
    for (size_t i = 0; i < s.length(); i++) {
        s[i] = tolower(s[i]);
    }
    return s;
}

int main() {
    ListParent LP;
    ListChild LC;
    createListParent(LP);
    createListChild(LC);

    int pilih;
    string ayah, ibu, anak, jk, status;
    int umur, cara, pilStatus;

    do {
        cout << "\n=== MENU DATA KELUARGA ===\n";
        cout << "1. Tambah Data Orang Tua\n";
        cout << "2. Tambah Data Anak\n";
        cout << "3. Hubungkan Orang Tua & Anak\n";
        cout << "4. Hapus Data Orang Tua\n";
        cout << "5. Hapus Data Anak\n";
        cout << "6. Tampilkan Semua Data\n";
        cout << "7. Cari Anak dari Orang Tua\n";
        cout << "8. Cari Orang Tua dari Anak\n";
        cout << "9. Orang Tua Anak Terbanyak & Tersedikit\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";

        while (!(cin >> pilih)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Input harus angka! Pilih: ";
        }
        cin.ignore(1000, '\n');

        switch (pilih) {
            case 1:
                cout << "Nama Ayah : "; getline(cin, ayah); ayah = trim(ayah);
                cout << "Nama Ibu  : "; getline(cin, ibu);  ibu = trim(ibu);
                if (findParent(LP, ayah, ibu) != NULL) {
                    cout << "Pasangan orang tua sudah ada.\n";
                } else {
                    insertParent(LP, createParent(ayah, ibu));
                    cout << "Data orang tua tersimpan.\n";
                }
                break;

            case 2:
                cout << "Nama Anak : "; getline(cin, anak); anak = trim(anak);
                if (findChild(LC, anak) != NULL) {
                    cout << "Nama anak sudah terdaftar.\n";
                } else {
                    while (true) {
                        cout << "Jenis Kelamin (Laki-Laki / Perempuan): ";
                        getline(cin, jk);
                        jk = trim(jk);
                        if (toLowerStr(jk) == "laki-laki") {
                            jk = "Laki-Laki";
                            break;
                        } else if (toLowerStr(jk) == "perempuan") {
                            jk = "Perempuan";
                            break;
                        } else {
                            cout << "Input salah! Ketik Laki-Laki atau Perempuan.\n";
                        }
                    }

                    cout << "Umur : ";
                    while (!(cin >> umur)) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Umur harus angka! Masukkan umur: ";
                    }
                    cin.ignore(1000, '\n');

                    insertChild(LC, createChild(anak, jk, umur));
                    cout << "Data anak tersimpan.\n";
                }
                break;

            case 3:
                cout << "Mulai dari (1. Orang Tua / 2. Anak): ";
                while (!(cin >> cara)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Input harus angka (1/2): ";
                }
                cin.ignore(1000, '\n');

                if (cara == 1) {
                    cout << "Nama Ayah : "; getline(cin, ayah); ayah = trim(ayah);
                    cout << "Nama Ibu  : "; getline(cin, ibu);  ibu = trim(ibu);
                    cout << "Nama Anak : "; getline(cin, anak); anak = trim(anak);
                } else if (cara == 2) {
                    cout << "Nama Anak : "; getline(cin, anak); anak = trim(anak);
                    cout << "Nama Ayah : "; getline(cin, ayah); ayah = trim(ayah);
                    cout << "Nama Ibu  : "; getline(cin, ibu);  ibu = trim(ibu);
                } else {
                    cout << "Pilihan tidak valid.\n";
                    break;
                }

                cout << "Status Relasi (1. Kandung / 2. Angkat): ";
                while (!(cin >> pilStatus)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Input harus angka (1/2): ";
                }
                cin.ignore(1000, '\n');

                if (pilStatus == 1) {
                    status = "Kandung";
                } else if (pilStatus == 2) {
                    status = "Angkat";
                } else {
                    cout << "Status relasi tidak valid.\n";
                    break;
                }

                connectParentChild(LP, LC, ayah, ibu, anak, status);
                break;

            case 4:
                cout << "Nama Ayah yang dihapus : "; getline(cin, ayah); ayah = trim(ayah);
                cout << "Nama Ibu yang dihapus  : "; getline(cin, ibu);  ibu = trim(ibu);
                deleteParent(LP, ayah, ibu);
                break;

            case 5:
                cout << "Nama Anak yang dihapus : "; getline(cin, anak); anak = trim(anak);
                deleteChild(LP, LC, anak);
                break;

            case 6:
                printAll(LP, LC);
                break;

            case 7:
                cout << "Nama Ayah : "; getline(cin, ayah); ayah = trim(ayah);
                cout << "Nama Ibu  : "; getline(cin, ibu);  ibu = trim(ibu);
                printChildOfParent(LP, ayah, ibu);
                break;

            case 8:
                cout << "Nama Anak : "; getline(cin, anak); anak = trim(anak);
                printParentOfChild(LP, LC, anak);
                break;

            case 9:
                printMinMaxChildParent(LP);
                break;

            case 0:
                cout << "Keluar program.\n";
                break;

            default:
                cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 0);

    return 0;
}
