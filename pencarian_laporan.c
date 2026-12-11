#include "servis_gadget.h"

// Fungsi pembantu rekursif untuk menghitung total akumulasi pendapatan
double hitungTotalRekursif(const Transaksi *daftarTrx, int n) {
    if (n <= 0) {
        return 0.0;
    }
    return daftarTrx[n - 1].total_akhir + hitungTotalRekursif(daftarTrx, n - 1);
}

// i. Fungsi mencari riwayat servis berdasarkan No. Seri / IMEI atau Nama Pelanggan
void cariRiwayatServis(const Transaksi *daftarTrx, int jumlahData) {
    if (jumlahData <= 0) {
        printf("\nBelum ada data transaksi yang tersimpan.\n");
        return;
    }

    char keyword[100];
    printf("\nMasukkan No. Seri / IMEI atau Nama Pelanggan: ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = '\0';

    int ditemukan = 0;
    for (int i = 0; i < jumlahData; i++) {
        // Cek kecocokan persis pada No. Seri/IMEI (strcmp) atau sebagian pada Nama (strstr)
        if (strcmp(daftarTrx[i].no_seri_imei, keyword) == 0 ||
            strstr(daftarTrx[i].nama_pelanggan, keyword) != NULL) {
            printf("\n--- Riwayat Servis Ditemukan ---\n");
            cetakStrukTransaksi(&daftarTrx[i]);
            ditemukan = 1;
        }
    }

    if (!ditemukan) {
        printf("\nData riwayat servis dengan kata kunci \"%s\" tidak ditemukan.\n", keyword);
    }
}

// ii. Fungsi menampilkan laporan total seluruh transaksi & akumulasi pendapatan
void tampilkanLaporanPendapatan(const Transaksi *daftarTrx, int jumlahData) {
    printf("\n==================== LAPORAN PENDAPATAN SERVIS ====================\n");
    if (jumlahData <= 0) {
        printf("Belum ada transaksi yang tercatat.\n");
        printf("===================================================================\n\n");
        return;
    }

    for (int i = 0; i < jumlahData; i++) {
        printf("#%-4d | %-20s | %-15s | Rp %.0f\n",
               daftarTrx[i].id_transaksi,
               daftarTrx[i].nama_pelanggan,
               daftarTrx[i].no_seri_imei,
               daftarTrx[i].total_akhir);
    }

    double totalPendapatan = hitungTotalRekursif(daftarTrx, jumlahData);

    printf("-------------------------------------------------------------------\n");
    printf("Total Transaksi        : %d transaksi\n", jumlahData);
    printf("Total Akumulasi Pendapatan : Rp %.0f\n", totalPendapatan);
    printf("===================================================================\n\n");
}
