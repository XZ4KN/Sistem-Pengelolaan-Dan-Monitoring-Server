#ifndef MLL_H
#define MLL_H

#include <string>
using namespace std;

// =====================================================
// STRUKTUR DATA
// =====================================================

struct InfoServer {
    string idServer;
    string hostname;
    string ipAddress;
    int kapasitasRamGB;
    string status;
};

struct InfoLayanan {
    string idLayanan;
    string namaLayanan;
    int port;
    int bebanRamGB;
};

// Pointer standar praktikum Struktur Data
typedef struct ElmServer *adrServer;
typedef struct ElmLayanan *adrLayanan;
typedef struct ElmRelasi *adrRelasi;

// ElmRelasi menyimpan pointer langsung ke elemen Layanan (Child)
struct ElmRelasi {
    adrLayanan child;
    adrRelasi next;
};

// ElmServer sebagai node Double Linked List (Parent)
struct ElmServer {
    InfoServer info;
    adrServer prev;
    adrServer next;
    adrRelasi firstRelasi;
};

// ElmLayanan sebagai node Single Linked List (Child)
struct ElmLayanan {
    InfoLayanan info;
    adrLayanan next;
};

// List Server = Double Linked List (memiliki pointer first dan last)
struct ListServer {
    adrServer first;
    adrServer last;
};

// List Layanan = Single Linked List (memiliki pointer first)
struct ListLayanan {
    adrLayanan first;
};

// =====================================================
// DEKLARASI FUNGSI & PROSEDUR (19 FUNGSI LENGKAP)
// =====================================================

// --- Bagian List Server ---
void createListServer(ListServer &L);
adrServer findServer(ListServer &L, string id);
void insertServer(ListServer &L, InfoServer info);
void deleteServer(ListServer &L, string id);
void showAllServer(ListServer &L);

// --- Bagian List Layanan ---
void createListLayanan(ListLayanan &L);
adrLayanan findLayanan(ListLayanan &L, string id);
void insertLayanan(ListLayanan &L, InfoLayanan info);
void deleteLayanan(ListLayanan &L, ListServer &S, string id);
void showAllLayanan(ListLayanan &L);

// --- Bagian List Relasi ---
adrRelasi findRelasi(adrServer srv, string idLayanan);
void insertRelasi(ListServer &S, ListLayanan &P, string idServer, string idLayanan);
void deleteRelasi(ListServer &S, string idServer, string idLayanan);
void editRelasi(ListServer &S, ListLayanan &P, string idServer, string idLama, string idBaru);

// --- Bagian Monitoring Berbasis Server ---
void showLayananByServer(ListServer &S, string idServer);
void showAllServerWithLayanan(ListServer &S);
void countLayananPerServer(ListServer &S);

// --- Bagian Monitoring Berbasis Layanan ---
void showAllLayananWithServer(ListLayanan &P, ListServer &S);
void showServerByLayanan(ListServer &S, string idLayanan);
void countServerByLayanan(ListServer &S, string idLayanan);
void countIdleLayanan(ListLayanan &P, ListServer &S);

// --- Data Contoh untuk Pengujian / Demo ---
void seedDataDummy(ListServer &S, ListLayanan &P);

#endif
