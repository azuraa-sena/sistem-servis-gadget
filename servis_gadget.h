#ifndef SERVIS_GADGET_H
#define SERVIS_GADGET_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LAYANAN 20
#define MAX_ITEM_KERANJANG 10
#define MAX_TRANSAKSI 100
#define NAMA_FILE_DB "database_servis.txt"

// Struct 1: Katalog Layanan (Anggota 2)
typedef struct {
    int id_layanan;
    char kategori[15];      // "HP" atau "Laptop"
    char nama_layanan[60];
    double harga;
} Layanan;

// Struct 2: Data Pelanggan, Keranjang & Biaya (Anggota 3, 4, 5, 6)
typedef struct {
    int id_transaksi;
    char nama_pelanggan[50];
    char no_hp[20];
    char jenis_gadget[15];  // "HP" atau "Laptop"
    char no_seri_imei[35];  // Pengganti plat nomor kendaraan
    
    // Keranjang layanan yang dipilih dalam 1 transaksi
    Layanan item_layanan[MAX_ITEM_KERANJANG];
    int jumlah_item;
    
    // Rincian biaya (diisi oleh modul Anggota 4)
    double subtotal;
    double diskon;
    double total_akhir;
} Transaksi;

// =========================================================================
// PROTOTIPE FUNGSI SELURUH TIM
// =========================================================================

// --- Anggota 1: Utilitas Menu (main.c) ---
void bersihkanBuffer();
void tampilkanMenuUtama();

// --- Anggota 2: Modul Katalog Layanan (layanan.c) ---
void inisialisasiKatalog(Layanan *katalog, int *jumlahLayanan);
void tampilkanKatalogLayanan(const Layanan *katalog, int jumlahLayanan);

// --- Anggota 3: Modul Input Pelanggan & Keranjang (input_transaksi.c) ---
void inputTransaksiBaru(Transaksi *daftarTrx, int *jumlahData, const Layanan *katalog, int jumlahLayanan);

// --- Anggota 4: Modul Kalkulasi Biaya, Diskon & Struk (kalkulasi_struk.c) ---
void hitungBiayaDanDiskon(Transaksi *trx);
void cetakStrukTransaksi(const Transaksi *trx);

// --- Anggota 5: Modul Pencarian & Laporan (pencarian_laporan.c) ---
void cariRiwayatServis(const Transaksi *daftarTrx, int jumlahData);
void tampilkanLaporanPendapatan(const Transaksi *daftarTrx, int jumlahData);

// --- Anggota 6: Modul File Handling (penyimpanan.c) ---
void simpanData(const Transaksi *daftarTrx, int jumlahData);
void muatData(Transaksi *daftarTrx, int *jumlahData);

#endif