#include "servis_gadget.h"

void bersihkanBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void tampilkanMenuUtama() {
    printf("\n======================================================\n");
    printf("      SISTEM PENCATATAN & PENGELOLAAN SERVIS GADGET   \n");
    printf("======================================================\n");
    printf("1. Lihat Katalog Layanan Servis (HP & Laptop)\n");
    printf("2. Input Transaksi Servis Baru & Cetak Struk\n");
    printf("3. Cari Riwayat Servis (No. Seri / IMEI / Nama)\n");
    printf("4. Laporan Rekap & Total Pendapatan\n");
    printf("5. Simpan Data Manual ke Database\n");
    printf("0. Simpan & Keluar Program\n");
    printf("------------------------------------------------------\n");
    printf("Pilih menu [0-5]: ");
}

int main() {
    Layanan katalog[MAX_LAYANAN];
    int jumlahLayanan = 0;

    Transaksi daftarTransaksi[MAX_TRANSAKSI];
    int jumlahData = 0;

    int pilihan;

    // 1. Siapkan katalog layanan bawaan (Anggota 2) & muat riwayat dari file (Anggota 6)
    inisialisasiKatalog(katalog, &jumlahLayanan);
    muatData(daftarTransaksi, &jumlahData);

    // 2. Perulangan Menu Utama
    do {
        tampilkanMenuUtama();
        if (scanf("%d", &pilihan) != 1) {
            printf("\n[!] Input salah. Harap masukkan angka 0-5.\n");
            bersihkanBuffer();
            pilihan = -1;
            continue;
        }
        bersihkanBuffer();

        switch (pilihan) {
            case 1:
                tampilkanKatalogLayanan(katalog, jumlahLayanan);
                break;

            case 2: {
                int jumlahSebelum = jumlahData;
                // Mengirim pointer array transaksi & alamat jumlahData (Anggota 3)
                inputTransaksiBaru(daftarTransaksi, &jumlahData, katalog, jumlahLayanan);
                
                // Jika transaksi berhasil ditambahkan, hitung biaya, cetak struk (Anggota 4) & simpan (Anggota 6)
                if (jumlahData > jumlahSebelum) {
                    int idxBaru = jumlahData - 1;
                    hitungBiayaDanDiskon(&daftarTransaksi[idxBaru]);
                    cetakStrukTransaksi(&daftarTransaksi[idxBaru]);
                    simpanData(daftarTransaksi, jumlahData);
                }
                break;
            }

            case 3:
                cariRiwayatServis(daftarTransaksi, jumlahData);
                break;

            case 4:
                tampilkanLaporanPendapatan(daftarTransaksi, jumlahData);
                break;

            case 5:
                simpanData(daftarTransaksi, jumlahData);
                printf("\n[v] Data berhasil disimpan ke %s.\n", NAMA_FILE_DB);
                break;

            case 0:
                simpanData(daftarTransaksi, jumlahData);
                printf("\n[v] Semua data tersimpan. Menutup program...\n");
                break;

            default:
                printf("\n[!] Menu tidak tersedia. Silakan pilih 0-5.\n");
        }
    } while (pilihan != 0);

    return 0;
}