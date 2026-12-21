#ifndef MLL_PERPUSTAKAAN_H
#define MLL_PERPUSTAKAAN_H

#include <iostream>
#include <string>

using namespace std;

const int LAMA_PINJAM = 7;
const int DENDA_PER_HARI = 1000;
const int KUOTA_MAHASISWA = 3;
const int KUOTA_DOSEN = 5;

struct InfoAnggota {
    string idAnggota;
    string nama;
    string jenisAnggota;
};

typedef struct ElmAnggota *adrAnggota;

struct ElmAnggota {
    InfoAnggota info;
    adrAnggota next;
};

struct ListAnggota {
    adrAnggota first;
};

struct InfoBuku {
    string kodeBuku;
    string judul;
    string penulis;
    int jumlahEksemplar;
    int totalDipinjam;
};

typedef struct ElmBuku *adrBuku;

struct ElmBuku {
    InfoBuku info;
    adrBuku next;
};

struct ListBuku {
    adrBuku first;
};

typedef struct NodeBST *adrNode;

struct NodeBST {
    string kodeBuku;
    adrBuku buku;
    adrNode left;
    adrNode right;
};

typedef struct ElmRelasi *adrRelasi;

struct ElmRelasi {
    adrAnggota toAnggota;
    adrBuku toBuku;
    int tglPinjam;
    int tglKembali;
    bool sudahDiperpanjang;
    adrRelasi next;
};

struct ListRelasi {
    adrRelasi first;
};

void createListAnggota(ListAnggota &L);
adrAnggota alokasiAnggota(InfoAnggota x);
void insertFirstAnggota(ListAnggota &L, adrAnggota P);
adrAnggota findAnggota(ListAnggota L, string idAnggota);
void deleteAnggota(ListAnggota &L, ListRelasi &LR, string idAnggota, adrAnggota &P);
void printAllAnggota(ListAnggota L);
void printAnggotaBesertaBuku(ListAnggota LA, ListRelasi LR);
void showAnggotaTerlambat(ListAnggota LA, ListRelasi LR, int tglHariIni);
void perpanjangPinjaman(ListRelasi &LR, string idAnggota, string kodeBuku);

void createListBuku(ListBuku &L);
adrBuku alokasiBuku(InfoBuku x);
void insertLastBuku(ListBuku &L, adrBuku P);
void deleteBuku(ListBuku &L, ListRelasi &LR, adrNode &root, string kodeBuku, adrBuku &P);
void printAllBuku(ListBuku L);
void showBukuTerpopuler(ListBuku L);
void rekomendasiPenulis(ListBuku L, adrBuku B);
adrNode alokasiNode(adrBuku B);
void insertBST(adrNode &root, adrNode P);
adrNode searchBST(adrNode root, string kodeBuku);
void deleteNodeBST(adrNode &root, string kodeBuku);
void inorderBST(adrNode root);
void preorderBST(adrNode root);
void postorderBST(adrNode root);
adrNode minBST(adrNode root);
adrNode maxBST(adrNode root);
int tinggiBST(adrNode root);
int countNodeBST(adrNode root);

void createListRelasi(ListRelasi &L);
adrRelasi alokasiRelasi(adrAnggota A, adrBuku B, int tglPinjam);
void insertFirstRelasi(ListRelasi &L, adrRelasi P);
void deleteRelasi(ListRelasi &L, adrRelasi P);
adrRelasi findRelasi(ListRelasi L, string idAnggota, string kodeBuku);
int countPinjamanAnggota(ListRelasi L, adrAnggota A);
int countPeminjamBuku(ListRelasi L, adrBuku B);
void printBukuBesertaAnggota(ListBuku LB, ListRelasi LR);
void pinjamBuku(ListAnggota LA, adrNode root, ListRelasi &LR,
                string idAnggota, string kodeBuku, int tglPinjam);
int kembalikanBuku(ListRelasi &LR, string idAnggota, string kodeBuku, int tglDikembalikan);
void printAllRelasi(ListRelasi L);

#endif
