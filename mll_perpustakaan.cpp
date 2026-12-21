#include "mll_perpustakaan.h"

void createListAnggota(ListAnggota &L) {
}

adrAnggota alokasiAnggota(InfoAnggota x) {
    return nullptr;
}

void insertFirstAnggota(ListAnggota &L, adrAnggota P) {
}

adrAnggota findAnggota(ListAnggota L, string idAnggota) {
    return nullptr;
}

void deleteAnggota(ListAnggota &L, ListRelasi &LR, string idAnggota, adrAnggota &P) {
}

void printAllAnggota(ListAnggota L) {
}

void printAnggotaBesertaBuku(ListAnggota LA, ListRelasi LR) {
}

void showAnggotaTerlambat(ListAnggota LA, ListRelasi LR, int tglHariIni) {
}

void perpanjangPinjaman(ListRelasi &LR, string idAnggota, string kodeBuku) {
}

void createListBuku(ListBuku &L) {
}

adrBuku alokasiBuku(InfoBuku x) {
    return nullptr;
}

void insertLastBuku(ListBuku &L, adrBuku P) {
}

void deleteBuku(ListBuku &L, ListRelasi &LR, adrNode &root, string kodeBuku, adrBuku &P) {
}

void printAllBuku(ListBuku L) {
}

void showBukuTerpopuler(ListBuku L) {
}

void rekomendasiPenulis(ListBuku L, adrBuku B) {
}

adrNode alokasiNode(adrBuku B) {
    return nullptr;
}

void insertBST(adrNode &root, adrNode P) {
}

adrNode searchBST(adrNode root, string kodeBuku) {
    return nullptr;
}

void deleteNodeBST(adrNode &root, string kodeBuku) {
}

void inorderBST(adrNode root) {
}

void preorderBST(adrNode root) {
}

void postorderBST(adrNode root) {
}

adrNode minBST(adrNode root) {
    return nullptr;
}

adrNode maxBST(adrNode root) {
    return nullptr;
}

int tinggiBST(adrNode root) {
    return 0;
}

int countNodeBST(adrNode root) {
    return 0;
}

void createListRelasi(ListRelasi &L) {
}

adrRelasi alokasiRelasi(adrAnggota A, adrBuku B, int tglPinjam) {
    return nullptr;
}

void insertFirstRelasi(ListRelasi &L, adrRelasi P) {
}

void deleteRelasi(ListRelasi &L, adrRelasi P) {
}

adrRelasi findRelasi(ListRelasi L, string idAnggota, string kodeBuku) {
    return nullptr;
}

int countPinjamanAnggota(ListRelasi L, adrAnggota A) {
    return 0;
}

int countPeminjamBuku(ListRelasi L, adrBuku B) {
    return 0;
}

void printBukuBesertaAnggota(ListBuku LB, ListRelasi LR) {
}

void pinjamBuku(ListAnggota LA, adrNode root, ListRelasi &LR,
                string idAnggota, string kodeBuku, int tglPinjam) {
}

int kembalikanBuku(ListRelasi &LR, string idAnggota, string kodeBuku, int tglDikembalikan) {
    return -1;
}

void printAllRelasi(ListRelasi L) {
}
