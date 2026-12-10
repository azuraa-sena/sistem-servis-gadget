#include "servis_gadget.h"

void inisialisasiKatalog(Layanan *katalog, int *jumlahLayanan) {
    // 1. Daftar Layanan Servis HP (ID 101 - 104)
    katalog[0].id_layanan = 101;
    strcpy(katalog[0].kategori, "HP");
    strcpy(katalog[0].nama_layanan, "Ganti LCD / Layar Sentuh HP");
    katalog[0].harga = 350000;

    katalog[1].id_layanan = 102;
    strcpy(katalog[1].kategori, "HP");
    strcpy(katalog[1].nama_layanan, "Ganti Baterai Original HP");
    katalog[1].harga = 180000;

    katalog[2].id_layanan = 103;
    strcpy(katalog[2].kategori, "HP");
    strcpy(katalog[2].nama_layanan, "Perbaikan Konektor Charger HP");
    katalog[2].harga = 120000;

    katalog[3].id_layanan = 104;
    strcpy(katalog[3].kategori, "HP");
    strcpy(katalog[3].nama_layanan, "Flashing / Install Ulang OS HP");
    katalog[3].harga = 100000;

    // 2. Daftar Layanan Servis Laptop (ID 201 - 204)
    katalog[4].id_layanan = 201;
    strcpy(katalog[4].kategori, "Laptop");
    strcpy(katalog[4].nama_layanan, "Install Ulang Windows + Aplikasi");
    katalog[4].harga = 150000;

    katalog[5].id_layanan = 202;
    strcpy(katalog[5].kategori, "Laptop");
    strcpy(katalog[5].nama_layanan, "Cleaning Kipas & Ganti Thermal Paste");
    katalog[5].harga = 125000;

    katalog[6].id_layanan = 203;
    strcpy(katalog[6].kategori, "Laptop");
    strcpy(katalog[6].nama_layanan, "Ganti Keyboard / Baterai Laptop");
    katalog[6].harga = 450000;

    katalog[7].id_layanan = 204;
    strcpy(katalog[7].kategori, "Laptop");
    strcpy(katalog[7].nama_layanan, "Upgrade SSD + Migrasi Data");
    katalog[7].harga = 550000;

    // Memperbarui jumlah layanan melalui pointer
    *jumlahLayanan = 8;
}

void tampilkanKatalogLayanan(const Layanan *katalog, int jumlahLayanan) {
    int pilihanFilter;
    int i;
    int ditemukan = 0;

    printf("\n=====================================================================\n");
    printf("                     KATALOG LAYANAN SERVIS GADGET                   \n");
    printf("=====================================================================\n");
    printf("Pilih kategori tampilan:\n");
    printf("1. Tampilkan Semua Layanan\n");
    printf("2. Khusus Servis HP\n");
    printf("3. Khusus Servis Laptop\n");
    printf("Masukkan pilihan (1-3): ");

    if (scanf("%d", &pilihanFilter) != 1) {
        bersihkanBuffer();
        printf("\n[!] Input tidak valid. Menampilkan semua layanan...\n");
        pilihanFilter = 1;
    } else {
        bersihkanBuffer();
    }

    if (pilihanFilter < 1 || pilihanFilter > 3) {
        printf("\n[!] Pilihan di luar jangkauan. Menampilkan semua layanan...\n");
        pilihanFilter = 1;
    }

    printf("\n+------+----------+----------------------------------------+--------------+\n");
    printf("| ID   | Kategori | Nama Layanan                           | Harga (Rp)   |\n");
    printf("+------+----------+----------------------------------------+--------------+\n");

    for (i = 0; i < jumlahLayanan; i++) {
        int tampilkan = 0;

        if (pilihanFilter == 1) {
            tampilkan = 1;
        } else if (pilihanFilter == 2 && strcmp(katalog[i].kategori, "HP") == 0) {
            tampilkan = 1;
        } else if (pilihanFilter == 3 && strcmp(katalog[i].kategori, "Laptop") == 0) {
            tampilkan = 1;
        }

        if (tampilkan == 1) {
            printf("| %-4d | %-8s | %-38s | %12.0f |\n",
                   katalog[i].id_layanan,
                   katalog[i].kategori,
                   katalog[i].nama_layanan,
                   katalog[i].harga);
            ditemukan++;
        }
    }

    if (ditemukan == 0) {
        printf("|                  Belum ada data layanan pada kategori ini.          |\n");
    }

    printf("+------+----------+----------------------------------------+--------------+\n");
}