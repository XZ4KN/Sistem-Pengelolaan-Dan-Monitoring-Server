#include "mll.h"
#include <iostream>
#include <limits>
using namespace std;

// Helper untuk membaca input angka dengan aman agar tidak infinite loop saat user input huruf
int inputAngka(const string &prompt) {
    int nilai;
    while (true) {
        cout << prompt;
        if (cin >> nilai) {
            return nilai;
        } else {
            cout << "  [!] Input harus berupa angka. Silakan coba lagi." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

void tampilkanMenuUtama() {
    cout << endl << "========================================" << endl;
    cout << " SISTEM PENGELOLAAN & MONITORING SERVER" << endl;
    cout << "========================================" << endl;
    cout << " 1. Manajemen Data Server" << endl;
    cout << " 2. Manajemen Data Layanan" << endl;
    cout << " 3. Manajemen Relasi / Deployment" << endl;
    cout << " 4. Monitoring & Laporan" << endl;
    cout << " 0. Keluar" << endl;
}

int main() {
    ListServer S;
    ListLayanan P;

    // 1. Inisialisasi kedua list dalam kondisi kosong
    createListServer(S);
    createListLayanan(P);

    // 2. Mengisi data contoh agar langsung siap didemonstrasikan
    cout << "Inisialisasi data dummy untuk demo..." << endl;
    seedDataDummy(S, P);

    int pilih;
    do {
        tampilkanMenuUtama();
        pilih = inputAngka("Pilihan: ");

        if (pilih == 1) {
            cout << endl << "--- MENU MANAJEMEN SERVER ---" << endl;
            cout << " 1. Tambah Server" << endl;
            cout << " 2. Cari Server" << endl;
            cout << " 3. Hapus Server" << endl;
            cout << " 4. Tampilkan Semua Server" << endl;
            int sub = inputAngka("Pilih: ");

            if (sub == 1) {
                InfoServer x;
                cout << "ID Server      : "; cin >> x.idServer;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Hostname       : "; getline(cin, x.hostname);
                cout << "IP Address     : "; cin >> x.ipAddress;
                x.kapasitasRamGB = inputAngka("Kapasitas RAM  : ");
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Status         : "; getline(cin, x.status);
                insertServer(S, x);
            } else if (sub == 2) {
                string id;
                cout << "ID Server: "; cin >> id;
                adrServer s = findServer(S, id);
                if (s != NULL) {
                    cout << "  [OK] Server ditemukan: " << s->info.hostname
                         << " (" << s->info.ipAddress << ")" << endl;
                } else {
                    cout << "  [!] Server tidak ditemukan." << endl;
                }
            } else if (sub == 3) {
                string id;
                cout << "ID Server: "; cin >> id;
                deleteServer(S, id);
            } else if (sub == 4) {
                showAllServer(S);
            }

        } else if (pilih == 2) {
            cout << endl << "--- MENU MANAJEMEN LAYANAN ---" << endl;
            cout << " 1. Tambah Layanan" << endl;
            cout << " 2. Cari Layanan" << endl;
            cout << " 3. Hapus Layanan" << endl;
            cout << " 4. Tampilkan Semua Layanan" << endl;
            int sub = inputAngka("Pilih: ");

            if (sub == 1) {
                InfoLayanan x;
                cout << "ID Layanan     : "; cin >> x.idLayanan;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Nama Layanan   : "; getline(cin, x.namaLayanan);
                x.port = inputAngka("Port           : ");
                x.bebanRamGB = inputAngka("Beban RAM (GB) : ");
                insertLayanan(P, x);
            } else if (sub == 2) {
                string id;
                cout << "ID Layanan: "; cin >> id;
                adrLayanan l = findLayanan(P, id);
                if (l != NULL) {
                    cout << "  [OK] Layanan ditemukan: " << l->info.namaLayanan
                         << " (Port " << l->info.port << ")" << endl;
                } else {
                    cout << "  [!] Layanan tidak ditemukan." << endl;
                }
            } else if (sub == 3) {
                string id;
                cout << "ID Layanan: "; cin >> id;
                deleteLayanan(P, S, id);
            } else if (sub == 4) {
                showAllLayanan(P);
            }

        } else if (pilih == 3) {
            cout << endl << "--- MENU MANAJEMEN RELASI ---" << endl;
            cout << " 1. Pasang Layanan ke Server (Insert Relasi)" << endl;
            cout << " 2. Cek Status Relasi (Find Relasi)" << endl;
            cout << " 3. Lepas Layanan dari Server (Delete Relasi)" << endl;
            cout << " 4. Ganti Layanan di Server (Edit Relasi)" << endl;
            int sub = inputAngka("Pilih: ");

            if (sub == 1) {
                string idS, idL;
                cout << "ID Server : "; cin >> idS;
                cout << "ID Layanan: "; cin >> idL;
                insertRelasi(S, P, idS, idL);
            } else if (sub == 2) {
                string idS, idL;
                cout << "ID Server : "; cin >> idS;
                cout << "ID Layanan: "; cin >> idL;
                adrServer s = findServer(S, idS);
                if (s != NULL && findRelasi(s, idL) != NULL) {
                    cout << "  [OK] Layanan " << idL << " aktif di " << idS << "." << endl;
                } else {
                    cout << "  [!] Relasi tidak ditemukan." << endl;
                }
            } else if (sub == 3) {
                string idS, idL;
                cout << "ID Server : "; cin >> idS;
                cout << "ID Layanan: "; cin >> idL;
                deleteRelasi(S, idS, idL);
            } else if (sub == 4) {
                string idS, idLama, idBaru;
                cout << "ID Server      : "; cin >> idS;
                cout << "ID Layanan Lama: "; cin >> idLama;
                cout << "ID Layanan Baru: "; cin >> idBaru;
                editRelasi(S, P, idS, idLama, idBaru);
            }

        } else if (pilih == 4) {
            cout << endl << "--- MENU MONITORING & LAPORAN ---" << endl;
            cout << " 1. Layanan di Server Tertentu" << endl;
            cout << " 2. Semua Server Beserta Layanannya" << endl;
            cout << " 3. Semua Layanan Beserta Servernya" << endl;
            cout << " 4. Server yang Menjalankan Layanan Tertentu" << endl;
            cout << " 5. Hitung Jumlah Layanan & RAM per Server" << endl;
            cout << " 6. Hitung Jumlah Server per Layanan" << endl;
            cout << " 7. Cek Layanan Idle / Belum Terpasang" << endl;
            int sub = inputAngka("Pilih: ");

            if (sub == 1) {
                string idS;
                cout << "ID Server: "; cin >> idS;
                showLayananByServer(S, idS);
            } else if (sub == 2) {
                showAllServerWithLayanan(S);
            } else if (sub == 3) {
                showAllLayananWithServer(P, S);
            } else if (sub == 4) {
                string idL;
                cout << "ID Layanan: "; cin >> idL;
                showServerByLayanan(S, idL);
            } else if (sub == 5) {
                countLayananPerServer(S);
            } else if (sub == 6) {
                string idL;
                cout << "ID Layanan: "; cin >> idL;
                countServerByLayanan(S, idL);
            } else if (sub == 7) {
                countIdleLayanan(P, S);
            }

        } else if (pilih == 0) {
            cout << "Program selesai." << endl;
        } else {
            cout << "  [!] Pilihan menu tidak valid." << endl;
        }
    } while (pilih != 0);

    return 0;
}
