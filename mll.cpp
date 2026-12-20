#include "mll.h"
#include <iostream>
using namespace std;

// =====================================================
// 1. LIST SERVER - DOUBLE LINKED LIST
// =====================================================

void createListServer(ListServer &L) {
    L.first = NULL;
    L.last = NULL;
}

adrServer findServer(ListServer &L, string id) {
    adrServer cur = L.first;
    while (cur != NULL) {
        if (cur->info.idServer == id) {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

void insertServer(ListServer &L, InfoServer info) {
    // Langkah 1: Cek agar idServer tidak duplikat
    if (findServer(L, info.idServer) != NULL) {
        cout << "  [!] Server dengan ID " << info.idServer << " sudah terdaftar." << endl;
        return;
    }

    // Langkah 2: Buat node server baru
    adrServer baru = new ElmServer;
    baru->info = info;
    baru->prev = NULL;
    baru->next = NULL;
    baru->firstRelasi = NULL;

    // Langkah 3: Sambungkan node ke akhir Double Linked List
    if (L.first == NULL) {
        L.first = baru;
        L.last = baru;
    } else {
        L.last->next = baru;
        baru->prev = L.last;
        L.last = baru;
    }
    cout << "  [OK] Server " << info.idServer << " berhasil ditambahkan." << endl;
}

void deleteServer(ListServer &L, string id) {
    // Langkah 1: Cari server yang akan dihapus
    adrServer curr = findServer(L, id);
    if (curr == NULL) {
        cout << "  [!] Server " << id << " tidak ditemukan." << endl;
        return;
    }

    // Langkah 2: Hapus semua node relasi milik server ini terlebih dahulu
    adrRelasi r = curr->firstRelasi;
    while (r != NULL) {
        adrRelasi hapus = r;
        r = r->next;
        delete hapus;
    }
    curr->firstRelasi = NULL;

    // Langkah 3: Lepas node server dari rantai Double Linked List
    if (curr->prev != NULL) {
        curr->prev->next = curr->next;
    } else {
        L.first = curr->next;
    }

    if (curr->next != NULL) {
        curr->next->prev = curr->prev;
    } else {
        L.last = curr->prev;
    }

    // Langkah 4: Hapus node server dari memori
    delete curr;
    cout << "  [OK] Server " << id << " beserta seluruh relasinya berhasil dihapus." << endl;
}

void showAllServer(ListServer &L) {
    cout << endl << "  === DAFTAR SEMUA SERVER ===" << endl;
    if (L.first == NULL) {
        cout << "  (Belum ada data server)" << endl;
        return;
    }
    adrServer cur = L.first;
    while (cur != NULL) {
        cout << "  -------------------------------" << endl;
        cout << "  ID Server : " << cur->info.idServer << endl;
        cout << "  Hostname  : " << cur->info.hostname << endl;
        cout << "  IP Address: " << cur->info.ipAddress << endl;
        cout << "  Kapasitas : " << cur->info.kapasitasRamGB << " GB" << endl;
        cout << "  Status    : " << cur->info.status << endl;
        cur = cur->next;
    }
}

// =====================================================
// 2. LIST LAYANAN - SINGLE LINKED LIST
// =====================================================

void createListLayanan(ListLayanan &L) {
    L.first = NULL;
}

adrLayanan findLayanan(ListLayanan &L, string id) {
    adrLayanan cur = L.first;
    while (cur != NULL) {
        if (cur->info.idLayanan == id) {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

void insertLayanan(ListLayanan &L, InfoLayanan info) {
    // Langkah 1: Cek agar idLayanan tidak duplikat
    if (findLayanan(L, info.idLayanan) != NULL) {
        cout << "  [!] Layanan dengan ID " << info.idLayanan << " sudah terdaftar." << endl;
        return;
    }

    // Langkah 2: Buat node layanan baru
    adrLayanan baru = new ElmLayanan;
    baru->info = info;
    baru->next = NULL;

    // Langkah 3: Sambungkan node ke akhir Single Linked List
    if (L.first == NULL) {
        L.first = baru;
    } else {
        adrLayanan cur = L.first;
        while (cur->next != NULL) {
            cur = cur->next;
        }
        cur->next = baru;
    }
    cout << "  [OK] Layanan " << info.idLayanan << " berhasil ditambahkan." << endl;
}

void deleteLayanan(ListLayanan &L, ListServer &S, string id) {
    // Langkah 1: Cari layanan yang akan dihapus
    adrLayanan target = findLayanan(L, id);
    if (target == NULL) {
        cout << "  [!] Layanan " << id << " tidak ditemukan." << endl;
        return;
    }

    // Langkah 2: Hapus relasi layanan ini di setiap server yang memakainya
    adrServer srv = S.first;
    while (srv != NULL) {
        adrRelasi prev = NULL;
        adrRelasi cur = srv->firstRelasi;
        while (cur != NULL) {
            if (cur->child == target) {
                adrRelasi hapus = cur;
                if (prev == NULL) {
                    srv->firstRelasi = cur->next;
                } else {
                    prev->next = cur->next;
                }
                cur = cur->next;
                delete hapus;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        srv = srv->next;
    }

    // Langkah 3: Hapus node layanan dari List Layanan (Single Linked List)
    if (L.first == target) {
        L.first = target->next;
    } else {
        adrLayanan prev = L.first;
        while (prev != NULL && prev->next != target) {
            prev = prev->next;
        }
        if (prev != NULL) {
            prev->next = target->next;
        }
    }

    delete target;
    cout << "  [OK] Layanan " << id << " beserta seluruh relasinya berhasil dihapus." << endl;
}

void showAllLayanan(ListLayanan &L) {
    cout << endl << "  === DAFTAR SEMUA LAYANAN ===" << endl;
    if (L.first == NULL) {
        cout << "  (Belum ada data layanan)" << endl;
        return;
    }
    adrLayanan cur = L.first;
    while (cur != NULL) {
        cout << "  -------------------------------" << endl;
        cout << "  ID Layanan  : " << cur->info.idLayanan << endl;
        cout << "  Nama Layanan: " << cur->info.namaLayanan << endl;
        cout << "  Port        : " << cur->info.port << endl;
        cout << "  Beban RAM   : " << cur->info.bebanRamGB << " GB" << endl;
        cur = cur->next;
    }
}

// =====================================================
// 3. LIST RELASI DI DALAM PARENT
// =====================================================

adrRelasi findRelasi(adrServer srv, string idLayanan) {
    if (srv == NULL) {
        return NULL;
    }
    adrRelasi r = srv->firstRelasi;
    while (r != NULL) {
        if (r->child->info.idLayanan == idLayanan) {
            return r;
        }
        r = r->next;
    }
    return NULL;
}

void insertRelasi(ListServer &S, ListLayanan &P, string idServer, string idLayanan) {
    // Langkah 1: Pastikan server dan layanan tersedia
    adrServer srv = findServer(S, idServer);
    adrLayanan lay = findLayanan(P, idLayanan);

    if (srv == NULL) {
        cout << "  [!] Server " << idServer << " tidak ditemukan." << endl;
        return;
    }
    if (lay == NULL) {
        cout << "  [!] Layanan " << idLayanan << " tidak ditemukan." << endl;
        return;
    }

    // Langkah 2: Pastikan layanan belum terpasang di server ini
    if (findRelasi(srv, idLayanan) != NULL) {
        cout << "  [!] Layanan " << idLayanan << " sudah terpasang di " << idServer << "." << endl;
        return;
    }

    // Langkah 3: Hitung total RAM yang sudah terpakai di server ini
    int totalRam = 0;
    adrRelasi r = srv->firstRelasi;
    while (r != NULL) {
        totalRam = totalRam + r->child->info.bebanRamGB;
        r = r->next;
    }

    // Langkah 4: Cek apakah sisa RAM mencukupi
    int sisaRam = srv->info.kapasitasRamGB - totalRam;
    if (lay->info.bebanRamGB > sisaRam) {
        cout << "  [!] RAM tidak cukup di " << idServer << ". Sisa " << sisaRam
             << " GB, butuh " << lay->info.bebanRamGB << " GB." << endl;
        return;
    }

    // Langkah 5: Buat node relasi baru dan sambungkan ke firstRelasi server
    adrRelasi rBaru = new ElmRelasi;
    rBaru->child = lay;
    rBaru->next = NULL;

    if (srv->firstRelasi == NULL) {
        srv->firstRelasi = rBaru;
    } else {
        r = srv->firstRelasi;
        while (r->next != NULL) {
            r = r->next;
        }
        r->next = rBaru;
    }
    cout << "  [OK] " << idLayanan << " berhasil dipasang di " << idServer << "." << endl;
}

void deleteRelasi(ListServer &S, string idServer, string idLayanan) {
    // Langkah 1: Cari server target
    adrServer srv = findServer(S, idServer);
    if (srv == NULL) {
        cout << "  [!] Server " << idServer << " tidak ditemukan." << endl;
        return;
    }

    // Langkah 2: Cari node relasi yang sesuai pada firstRelasi server
    adrRelasi prev = NULL;
    adrRelasi cur = srv->firstRelasi;
    while (cur != NULL && cur->child->info.idLayanan != idLayanan) {
        prev = cur;
        cur = cur->next;
    }

    if (cur == NULL) {
        cout << "  [!] Layanan " << idLayanan << " tidak terpasang di " << idServer << "." << endl;
        return;
    }

    // Langkah 3: Putuskan pointer dan hapus node relasi
    if (prev == NULL) {
        srv->firstRelasi = cur->next;
    } else {
        prev->next = cur->next;
    }
    delete cur;
    cout << "  [OK] Relasi " << idLayanan << " di " << idServer << " berhasil dihapus." << endl;
}

void editRelasi(ListServer &S, ListLayanan &P, string idServer, string idLama, string idBaru) {
    // Langkah 1: Cari server, relasi lama, dan data layanan baru
    adrServer srv = findServer(S, idServer);
    if (srv == NULL) {
        cout << "  [!] Server " << idServer << " tidak ditemukan." << endl;
        return;
    }
    adrRelasi rLama = findRelasi(srv, idLama);
    if (rLama == NULL) {
        cout << "  [!] Layanan lama " << idLama << " tidak terpasang di " << idServer << "." << endl;
        return;
    }
    adrLayanan layBaru = findLayanan(P, idBaru);
    if (layBaru == NULL) {
        cout << "  [!] Layanan baru " << idBaru << " tidak ditemukan." << endl;
        return;
    }

    // Langkah 2: Pastikan layanan baru belum terpasang di server ini
    if (findRelasi(srv, idBaru) != NULL) {
        cout << "  [!] Layanan " << idBaru << " sudah terpasang di " << idServer << "." << endl;
        return;
    }

    // Langkah 3: Hitung total RAM terpakai saat ini
    int totalRam = 0;
    adrRelasi r = srv->firstRelasi;
    while (r != NULL) {
        totalRam = totalRam + r->child->info.bebanRamGB;
        r = r->next;
    }

    // Langkah 4: Cek kecukupan RAM setelah layanan lama diganti layanan baru
    int ramSetelahGanti = totalRam - rLama->child->info.bebanRamGB + layBaru->info.bebanRamGB;
    if (ramSetelahGanti > srv->info.kapasitasRamGB) {
        cout << "  [!] RAM server tidak mencukupi untuk mengganti ke " << idBaru << "." << endl;
        return;
    }

    // Langkah 5: Ubah pointer child ke layanan baru
    rLama->child = layBaru;
    cout << "  [OK] Relasi di " << idServer << " diubah dari " << idLama << " menjadi " << idBaru << "." << endl;
}

// =====================================================
// 4. MONITORING BERBASIS SERVER
// =====================================================

void showLayananByServer(ListServer &S, string idServer) {
    adrServer srv = findServer(S, idServer);
    if (srv == NULL) {
        cout << "  [!] Server " << idServer << " tidak ditemukan." << endl;
        return;
    }
    cout << endl << "  === LAYANAN DI SERVER " << srv->info.idServer
         << " (" << srv->info.hostname << ") ===" << endl;
    adrRelasi r = srv->firstRelasi;
    if (r == NULL) {
        cout << "  (Tidak ada layanan yang terpasang)" << endl;
        return;
    }
    while (r != NULL) {
        cout << "  - " << r->child->info.idLayanan << " | " << r->child->info.namaLayanan
             << " (Port " << r->child->info.port << ", " << r->child->info.bebanRamGB << " GB)" << endl;
        r = r->next;
    }
}

void showAllServerWithLayanan(ListServer &S) {
    cout << endl << "  === SEMUA SERVER BESERTA LAYANANNYA ===" << endl;
    if (S.first == NULL) {
        cout << "  (Belum ada data server)" << endl;
        return;
    }
    adrServer srv = S.first;
    while (srv != NULL) {
        cout << "  [" << srv->info.idServer << "] " << srv->info.hostname
             << " (RAM " << srv->info.kapasitasRamGB << " GB, " << srv->info.status << ")" << endl;
        adrRelasi r = srv->firstRelasi;
        if (r == NULL) {
            cout << "      -> (tidak ada layanan terpasang)" << endl;
        }
        while (r != NULL) {
            cout << "      -> " << r->child->info.idLayanan << " | " << r->child->info.namaLayanan
                 << " (Port " << r->child->info.port << ", " << r->child->info.bebanRamGB << " GB)" << endl;
            r = r->next;
        }
        srv = srv->next;
    }
}

void countLayananPerServer(ListServer &S) {
    cout << endl << "  === RINGKASAN LAYANAN & KAPASITAS RAM PER SERVER ===" << endl;
    if (S.first == NULL) {
        cout << "  (Belum ada data server)" << endl;
        return;
    }
    adrServer srv = S.first;
    while (srv != NULL) {
        int jumlahLayanan = 0;
        int ramTerpakai = 0;
        adrRelasi r = srv->firstRelasi;
        while (r != NULL) {
            jumlahLayanan = jumlahLayanan + 1;
            ramTerpakai = ramTerpakai + r->child->info.bebanRamGB;
            r = r->next;
        }
        int sisaRam = srv->info.kapasitasRamGB - ramTerpakai;
        cout << "  " << srv->info.idServer << " (" << srv->info.hostname << ") : "
             << jumlahLayanan << " layanan | RAM " << ramTerpakai << "/"
             << srv->info.kapasitasRamGB << " GB (Sisa " << sisaRam << " GB)" << endl;
        srv = srv->next;
    }
}

// =====================================================
// 5. MONITORING BERBASIS LAYANAN
// =====================================================

void showAllLayananWithServer(ListLayanan &P, ListServer &S) {
    cout << endl << "  === SEMUA LAYANAN BESERTA SERVERNYA ===" << endl;
    if (P.first == NULL) {
        cout << "  (Belum ada data layanan)" << endl;
        return;
    }
    adrLayanan lay = P.first;
    while (lay != NULL) {
        cout << "  [" << lay->info.idLayanan << "] " << lay->info.namaLayanan
             << " (" << lay->info.bebanRamGB << " GB)" << endl;
        adrServer srv = S.first;
        bool ditemukan = false;
        while (srv != NULL) {
            if (findRelasi(srv, lay->info.idLayanan) != NULL) {
                cout << "      <- " << srv->info.idServer << " (" << srv->info.hostname << ")" << endl;
                ditemukan = true;
            }
            srv = srv->next;
        }
        if (!ditemukan) {
            cout << "      <- (belum terpasang di server mana pun)" << endl;
        }
        lay = lay->next;
    }
}

void showServerByLayanan(ListServer &S, string idLayanan) {
    cout << endl << "  === SERVER YANG MENJALANKAN " << idLayanan << " ===" << endl;
    adrServer srv = S.first;
    bool ditemukan = false;
    while (srv != NULL) {
        if (findRelasi(srv, idLayanan) != NULL) {
            cout << "  - " << srv->info.idServer << " | " << srv->info.hostname
                 << " (" << srv->info.ipAddress << ")" << endl;
            ditemukan = true;
        }
        srv = srv->next;
    }
    if (!ditemukan) {
        cout << "  (Tidak ada server yang menjalankan layanan ini)" << endl;
    }
}

void countServerByLayanan(ListServer &S, string idLayanan) {
    int jumlahServer = 0;
    adrServer srv = S.first;
    while (srv != NULL) {
        if (findRelasi(srv, idLayanan) != NULL) {
            jumlahServer = jumlahServer + 1;
        }
        srv = srv->next;
    }
    cout << endl << "  Layanan " << idLayanan << " sedang berjalan di "
         << jumlahServer << " server." << endl;
}

void countIdleLayanan(ListLayanan &P, ListServer &S) {
    cout << endl << "  === DAFTAR LAYANAN IDLE (BELUM TERPASANG) ===" << endl;
    if (P.first == NULL) {
        cout << "  (Belum ada data layanan)" << endl;
        return;
    }
    int jumlahIdle = 0;
    adrLayanan lay = P.first;
    while (lay != NULL) {
        bool terpasang = false;
        adrServer srv = S.first;
        while (srv != NULL) {
            if (findRelasi(srv, lay->info.idLayanan) != NULL) {
                terpasang = true;
            }
            srv = srv->next;
        }
        if (!terpasang) {
            cout << "  - " << lay->info.idLayanan << " | " << lay->info.namaLayanan << endl;
            jumlahIdle = jumlahIdle + 1;
        }
        lay = lay->next;
    }
    if (jumlahIdle == 0) {
        cout << "  (Semua layanan sudah terpasang di server)" << endl;
    }
    cout << "  Total layanan idle: " << jumlahIdle << endl;
}

// =====================================================
// 6. DATA CONTOH UNTUK PENGUJIAN / DEMO
// =====================================================

void seedDataDummy(ListServer &S, ListLayanan &P) {
    InfoServer s1 = {"SRV-01", "Node-Jakarta-01", "192.168.10.1", 16, "Online"};
    InfoServer s2 = {"SRV-02", "Node-Bandung-02", "192.168.10.2", 32, "Online"};
    InfoServer s3 = {"SRV-03", "Node-Surabaya-03", "192.168.10.3", 8, "Maintenance"};
    insertServer(S, s1);
    insertServer(S, s2);
    insertServer(S, s3);

    InfoLayanan l1 = {"SVC-01", "Nginx Web Server", 80, 4};
    InfoLayanan l2 = {"SVC-02", "Database", 3306, 8};
    InfoLayanan l3 = {"SVC-03", "Game Server", 25565, 12};
    insertLayanan(P, l1);
    insertLayanan(P, l2);
    insertLayanan(P, l3);

    insertRelasi(S, P, "SRV-01", "SVC-01");
    insertRelasi(S, P, "SRV-01", "SVC-02");
    insertRelasi(S, P, "SRV-02", "SVC-01");
    insertRelasi(S, P, "SRV-02", "SVC-03");
}
