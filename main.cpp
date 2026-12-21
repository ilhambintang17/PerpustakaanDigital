#include "mll_perpustakaan.h"

void isiDataAwal(ListAnggota &LA, ListBuku &LB, adrNode &root, ListRelasi &LR) {
}

void tampilMenu() {
}

int main() {
    ListAnggota LA;
    ListBuku LB;
    ListRelasi LR;
    adrNode root = nullptr;

    createListAnggota(LA);
    createListBuku(LB);
    createListRelasi(LR);
    isiDataAwal(LA, LB, root, LR);

    int pilihan = -1;
    while (pilihan != 0) {
        tampilMenu();
        cin >> pilihan;
    }

    return 0;
}
