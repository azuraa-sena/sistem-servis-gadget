#include "servis_gadget.h"

// Fungsi untuk menyimpan seluruh data transaksi ke file teks (database_servis.txt)
void simpanData(const Transaksi *daftarTrx, int jumlahData) {
    FILE *fp = fopen(NAMA_FILE_DB, "w");
    if (fp == NULL) {
        printf("\n[ERROR] Gagal membuka file '%s' untuk menyimpan data!\n", NAMA_FILE_DB);
        return;
    }

    // Baris pertama: simpan total transaksi yang ada
    fprintf(fp, "%d\n", jumlahData);

    // Perulangan untuk setiap data transaksi
    for (int i = 0; i < jumlahData; i++) {
        // Simpan header data transaksi (dipisahkan dengan tanda '|')
        fprintf(fp, "%d|%s|%s|%s|%s|%d|%.2lf|%.2lf|%.2lf\n",
                daftarTrx[i].id_transaksi,
                daftarTrx[i].nama_pelanggan,
                daftarTrx[i].no_hp,
                daftarTrx[i].jenis_gadget,
                daftarTrx[i].no_seri_imei,
                daftarTrx[i].jumlah_item,
                daftarTrx[i].subtotal,
                daftarTrx[i].diskon,
                daftarTrx[i].total_akhir);

        // Perulangan untuk menyimpan setiap item layanan di dalam transaksi tersebut
        for (int j = 0; j < daftarTrx[i].jumlah_item; j++) {
            fprintf(fp, "%d|%s|%s|%.2lf\n",
                    daftarTrx[i].item_layanan[j].id_layanan,
                    daftarTrx[i].item_layanan[j].kategori,
                    daftarTrx[i].item_layanan[j].nama_layanan,
                    daftarTrx[i].item_layanan[j].harga);
        }
    }

    fclose(fp);
    printf("\n[INFO] Berhasil menyimpan %d data transaksi ke '%s'.\n", jumlahData, NAMA_FILE_DB);
}

// Fungsi untuk memuat data transaksi dari file saat program pertama kali dijalankan
void muatData(Transaksi *daftarTrx, int *jumlahData) {
    FILE *fp = fopen(NAMA_FILE_DB, "r");
    
    // Jika file belum ada (program baru pertama kali dijalankan), set jumlahData = 0
    if (fp == NULL) {
        *jumlahData = 0;
        return;
    }

    // Baca jumlah transaksi pada baris pertama
    if (fscanf(fp, "%d\n", jumlahData) != 1) {
        *jumlahData = 0;
        fclose(fp);
        return;
    }

    // Batasi agar tidak melebihi kapasitas maksimal array
    if (*jumlahData > MAX_TRANSAKSI) {
        *jumlahData = MAX_TRANSAKSI;
    }

    // Perulangan untuk membaca setiap data transaksi
    for (int i = 0; i < *jumlahData; i++) {
        fscanf(fp, "%d|%49[^|]|%19[^|]|%14[^|]|%34[^|]|%d|%lf|%lf|%lf\n",
               &daftarTrx[i].id_transaksi,
               daftarTrx[i].nama_pelanggan,
               daftarTrx[i].no_hp,
               daftarTrx[i].jenis_gadget,
               daftarTrx[i].no_seri_imei,
               &daftarTrx[i].jumlah_item,
               &daftarTrx[i].subtotal,
               &daftarTrx[i].diskon,
               &daftarTrx[i].total_akhir);

        // Batasi jumlah item keranjang agar aman
        if (daftarTrx[i].jumlah_item > MAX_ITEM_KERANJANG) {
            daftarTrx[i].jumlah_item = MAX_ITEM_KERANJANG;
        }

        // Perulangan untuk membaca setiap item layanan pada transaksi ke-i
        for (int j = 0; j < daftarTrx[i].jumlah_item; j++) {
            fscanf(fp, "%d|%14[^|]|%59[^|]|%lf\n",
                   &daftarTrx[i].item_layanan[j].id_layanan,
                   daftarTrx[i].item_layanan[j].kategori,
                   daftarTrx[i].item_layanan[j].nama_layanan,
                   &daftarTrx[i].item_layanan[j].harga);
        }
    }

    fclose(fp);
}