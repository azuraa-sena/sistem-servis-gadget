#include "servis_gadget.h"

void inputTransaksiBaru(Transaksi *daftarTrx, int *jumlahData, const Layanan *katalog, int jumlahLayanan) {
    if (*jumlahData >= MAX_TRANSAKSI) {
        printf("\n[!] Kapasitas transaksi sudah penuh (maksimal %d).\n", MAX_TRANSAKSI);
        return;
    }

    int tambahTransaksi = 1;

    // Outer loop: mencatat satu atau beberapa transaksi
    while (tambahTransaksi == 1 && *jumlahData < MAX_TRANSAKSI) {
        Transaksi *trx = &daftarTrx[*jumlahData];
        trx->id_transaksi = *jumlahData + 1;
        trx->jumlah_item = 0;
        trx->subtotal = 0.0;
        trx->diskon = 0.0;
        trx->total_akhir = 0.0;

        printf("\n=====================================================================\n");
        printf("                  INPUT TRANSAKSI SERVIS (#%d)                      \n", trx->id_transaksi);
        printf("=====================================================================\n");

        bersihkanBuffer();
        printf("Nama Pelanggan          : ");
        fgets(trx->nama_pelanggan, sizeof(trx->nama_pelanggan), stdin);
        trx->nama_pelanggan[strcspn(trx->nama_pelanggan, "\n")] = '\0';

        printf("Nomor HP                : ");
        scanf(" %19s", trx->no_hp);

        printf("Jenis Gadget (HP/Laptop): ");
        scanf(" %14s", trx->jenis_gadget);

        printf("Nomor Seri / IMEI       : ");
        scanf(" %34s", trx->no_seri_imei);
        bersihkanBuffer();

        int pilihLayanan = 1;

        // Inner loop (Nested Loop): memilih satu atau beberapa layanan dalam 1 transaksi
        while (pilihLayanan == 1 && trx->jumlah_item < MAX_ITEM_KERANJANG) {
            printf("\n--- Daftar Layanan Tersedia ---\n");
            printf("+------+----------+----------------------------------------+--------------+\n");
            printf("| ID   | Kategori | Nama Layanan                           | Harga (Rp)   |\n");
            printf("+------+----------+----------------------------------------+--------------+\n");

            for (int i = 0; i < jumlahLayanan; i++) {
                printf("| %-4d | %-8s | %-38s | %12.0f |\n",
                       katalog[i].id_layanan,
                       katalog[i].kategori,
                       katalog[i].nama_layanan,
                       katalog[i].harga);
            }
            printf("+------+----------+----------------------------------------+--------------+\n");

            int idDicari;
            int ketemu = 0;

            printf("Pilih ID Layanan (Item ke-%d): ", trx->jumlah_item + 1);
            if (scanf("%d", &idDicari) != 1) {
                bersihkanBuffer();
                printf("[!] Input harus berupa angka.\n");
                continue;
            }
            bersihkanBuffer();

            for (int i = 0; i < jumlahLayanan; i++) {
                if (katalog[i].id_layanan == idDicari) {
                    trx->item_layanan[trx->jumlah_item] = katalog[i];
                    trx->subtotal += katalog[i].harga;
                    trx->jumlah_item++;
                    ketemu = 1;
                    printf("[OK] '%s' masuk keranjang (Subtotal sementara: Rp %.0f)\n",
                           katalog[i].nama_layanan, trx->subtotal);
                    break;
                }
            }

            if (!ketemu) {
                printf("[!] ID layanan %d tidak ditemukan.\n", idDicari);
            }

            if (trx->jumlah_item < MAX_ITEM_KERANJANG) {
                printf("Tambah layanan lagi pada transaksi ini? (1 = Ya, 0 = Selesai): ");
                if (scanf("%d", &pilihLayanan) != 1) {
                    bersihkanBuffer();
                    pilihLayanan = 0;
                } else {
                    bersihkanBuffer();
                }
            } else {
                printf("[!] Batas maksimal %d layanan per transaksi tercapai.\n", MAX_ITEM_KERANJANG);
                pilihLayanan = 0;
            }
        }

        // Hitung diskon & total akhir, lalu cetak struk via fungsi Anggota 4
        hitungBiayaDanDiskon(trx);
        cetakStrukTransaksi(trx);

        // Update jumlah transaksi utama melalui pointer
        (*jumlahData)++;

        if (*jumlahData < MAX_TRANSAKSI) {
            printf("\nInput transaksi pelanggan lain? (1 = Ya, 0 = Kembali ke Menu): ");
            if (scanf("%d", &tambahTransaksi) != 1) {
                bersihkanBuffer();
                tambahTransaksi = 0;
            } else {
                bersihkanBuffer();
            }
        } else {
            tambahTransaksi = 0;
        }
    }
}
