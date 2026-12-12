#include "servis_gadget.h"

void hitungBiayaDanDiskon(Transaksi *trx) {
    if (trx == NULL) {
        return;
    }

    // 1. Jumlahkan seluruh harga dari trx->item_layanan[0 ... trx->jumlah_item - 1]
    trx->subtotal = 0.0;
    for (int i = 0; i < trx->jumlah_item; i++) {
        trx->subtotal += trx->item_layanan[i].harga;
    }

    // 2. Terapkan aturan diskon menggunakan percabangan if-else bertingkat
    if (trx->subtotal >= 500000.0) {
        trx->diskon = trx->subtotal * 0.10;
    } else if (trx->subtotal >= 250000.0) {
        trx->diskon = trx->subtotal * 0.05;
    } else {
        trx->diskon = 0.0;
    }

    // 3. Hitung total akhir yang harus dibayar
    trx->total_akhir = trx->subtotal - trx->diskon;
}

void cetakStrukTransaksi(const Transaksi *trx) {
    if (trx == NULL) {
        return;
    }

    printf("\n=====================================================================\n");
    printf("                       STRUK PEMBAYARAN SERVIS                       \n");
    printf("=====================================================================\n");
    printf("ID Transaksi   : #%d\n", trx->id_transaksi);
    printf("Nama Pelanggan : %s\n", trx->nama_pelanggan);
    printf("Nomor HP       : %s\n", trx->no_hp);
    printf("Jenis Gadget   : %s\n", trx->jenis_gadget);
    printf("No. Seri / IMEI: %s\n", trx->no_seri_imei);
    printf("---------------------------------------------------------------------\n");
    printf("Rincian Layanan:\n");

    if (trx->jumlah_item == 0) {
        printf("  (Tidak ada layanan yang dipilih)\n");
    } else {
        for (int i = 0; i < trx->jumlah_item; i++) {
            printf("  %d. [%-6s] %-38s Rp %10.0f\n",
                   i + 1,
                   trx->item_layanan[i].kategori,
                   trx->item_layanan[i].nama_layanan,
                   trx->item_layanan[i].harga);
        }
    }

    printf("---------------------------------------------------------------------\n");
    printf("Subtotal       : Rp %12.0f\n", trx->subtotal);
    printf("Diskon         : Rp %12.0f\n", trx->diskon);
    printf("TOTAL BAYAR    : Rp %12.0f\n", trx->total_akhir);
    printf("=====================================================================\n");
    printf("         Terima kasih telah mempercayakan servis gadget Anda!        \n");
    printf("=====================================================================\n\n");
}
