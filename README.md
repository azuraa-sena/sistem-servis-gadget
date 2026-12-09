# Sistem Pencatatan dan Pengelolaan Servis Gadget (C)

Aplikasi berbasis Command Line Interface (CLI) menggunakan bahasa pemrograman C untuk mengelola layanan servis HP dan Laptop. Sistem ini mencakup manajemen katalog layanan, pencatatan transaksi pelanggan, kalkulasi biaya & diskon bertingkat, pencetakan struk, pencarian riwayat servis, hingga penyimpanan database permanen menggunakan file handling.

---

## Arsitektur & Alur Kerja Program

Seluruh modul terhubung melalui satu kontrak header bernama **`servis_gadget.h`** dan dikendalikan oleh **`main.c`**:
1. Saat program dijalankan, `main.c` memanggil **`inisialisasiKatalog()`** (Anggota 2) untuk menyiapkan daftar layanan dan **`muatData()`** (Anggota 6) untuk mengambil riwayat transaksi lama dari file `database_servis.txt`.
2. Saat kasir/admin memilih menu transaksi baru, `main.c` menjalankan **`inputTransaksiBaru()`** (Anggota 3).
3. Jika transaksi baru berhasil dibuat, `main.c` otomatis meneruskan data tersebut ke **`hitungBiayaDanDiskon()`** dan **`cetakStrukTransaksi()`** (Anggota 4), lalu menyimpannya lewat **`simpanData()`** (Anggota 6).
4. Menu pencarian riwayat dan rekap pendapatan diproses oleh modul Anggota 5 (**`cariRiwayatServis()`** & **`tampilkanLaporanPendapatan()`**).

---

## Panduan Detail Tugas Setiap Anggota

Setiap anggota **wajib** menulis kode hanya di file `.c` masing-masing yang sudah tersedia di repositori ini. Jangan membuat `int main()` baru dan jangan mengubah isi `servis_gadget.h` tanpa diskusi dengan Lead.

### 1. Anggota 1 — Lead & Integrator (`servis_gadget.h`, `main.c`)
* **Tanggung Jawab:** Merancang struktur data pusat (`Layanan` dan `Transaksi`), menyediakan menu utama CLI (`do-while` & `switch-case`), menghubungkan pointer antar-modul, serta mengelola *Pull Request* di GitHub.
* **Status:** Kerangka utama sudah selesai dan siap digunakan oleh seluruh tim.

---

### 2. Anggota 2 — Modul Katalog Layanan (`layanan.c`)
* **Fungsi yang Dikerjakan:**
  1. `void inisialisasiKatalog(Layanan *katalog, int *jumlahLayanan)`
  2. `void tampilkanKatalogLayanan(const Layanan *katalog, int jumlahLayanan)`
* **Detail Tugas:**
  * Pada `inisialisasiKatalog`, isi array `katalog` secara *hardcode* dengan minimal 6–10 jenis layanan servis (campuran kategori `"HP"` dan `"Laptop"`), lengkap dengan `id_layanan`, `kategori`, `nama_layanan`, dan `harga`, lalu perbarui nilai `*jumlahLayanan`.
  * Pada `tampilkanKatalogLayanan`, buat opsi tampilan (misalnya: tampilkan semua, khusus HP, atau khusus Laptop menggunakan `if-else` / `strcmp`), lalu cetak daftar layanan dalam bentuk tabel yang rapi menggunakan perulangan.
* **Materi Wajib:** Array of Struct, Function, Percabangan (filter kategori HP/Laptop), dan Perulangan.

---

### 3. Anggota 3 — Modul Input Pelanggan & Keranjang Servis (`input_transaksi.c`)
* **Fungsi yang Dikerjakan:**
  1. `void inputTransaksiBaru(Transaksi *daftarTrx, int *jumlahData, const Layanan *katalog, int jumlahLayanan)`
* **Detail Tugas:**
  * Cek terlebih dahulu apakah `*jumlahData < MAX_TRANSAKSI`.
  * Isi `id_transaksi` otomatis (misal `*jumlahData + 1`), lalu minta input `nama_pelanggan`, `no_hp`, `jenis_gadget` (`"HP"` atau `"Laptop"`), dan `no_seri_imei` (sebagai identitas unik perangkat).
  * Tampilkan daftar layanan yang sesuai dengan `jenis_gadget` pelanggan, lalu gunakan **perulangan (nested loop)** agar pelanggan bisa memilih **satu atau lebih layanan** (maksimal `MAX_ITEM_KERANJANG`).
  * Simpan layanan yang dipilih ke dalam array `daftarTrx[*jumlahData].item_layanan[...]` dan catat total itemnya ke `jumlah_item`.
  * Di akhir fungsi, naikkan jumlah transaksi dengan `(*jumlahData)++`.
* **Materi Wajib:** Struct, Array, Pointer (`*jumlahData`), dan Nested Loop (loop transaksi & loop pemilihan banyak layanan).

---

### 4. Anggota 4 — Modul Kalkulasi Biaya, Diskon & Struk (`kalkulasi_struk.c`)
* **Fungsi yang Dikerjakan:**
  1. `void hitungBiayaDanDiskon(Transaksi *trx)`
  2. `void cetakStrukTransaksi(const Transaksi *trx)`
* **Detail Tugas:**
  * Pada `hitungBiayaDanDiskon`: jumlahkan seluruh `harga` dari `trx->item_layanan[0 ... trx->jumlah_item - 1]` dan simpan ke `trx->subtotal`.
  * Terapkan aturan diskon menggunakan **percabangan `if-else` bertingkat** (contoh: jika `subtotal >= 500000` diskon 10%, jika `subtotal >= 250000` diskon 5%, selain itu 0%). Simpan nominal potongan ke `trx->diskon`, lalu hitung `trx->total_akhir = trx->subtotal - trx->diskon`.
  * Pada `cetakStrukTransaksi`: tampilkan nota/struk transaksi secara rapi ke layar berisi ID transaksi, data pelanggan, No. Seri/IMEI, rincian layanan yang diambil, subtotal, diskon, dan total akhir yang harus dibayar.
* **Materi Wajib:** Function, Percabangan (`if-else` bertingkat), dan Pointer (`trx->...`).

---

### 5. Anggota 5 — Modul Pencarian Riwayat & Laporan Pendapatan (`pencarian_laporan.c`)
* **Fungsi yang Dikerjakan:**
  1. `void cariRiwayatServis(const Transaksi *daftarTrx, int jumlahData)`
  2. `void tampilkanLaporanPendapatan(const Transaksi *daftarTrx, int jumlahData)`
* **Detail Tugas:**
  * Pada `cariRiwayatServis`: minta input kata kunci pencarian berupa **Nomor Seri / IMEI** (atau Nama Pelanggan), lalu telusuri array `daftarTrx` menggunakan perulangan dan `strcmp` / `strstr`. Jika ditemukan, tampilkan detail riwayat servis beserta total biayanya; jika tidak ada, tampilkan pesan data tidak ditemukan.
  * Pada `tampilkanLaporanPendapatan`: tampilkan total seluruh transaksi yang tercatat beserta total akumulasi pendapatan (`total_akhir` dari semua transaksi). **Sangat disarankan** membuat fungsi pembantu rekursif (misal `double hitungTotalRekursif(const Transaksi *daftarTrx, int n)`) untuk menghitung total pendapatan.
* **Materi Wajib:** Function, Perulangan, Percabangan (`strcmp`), dan Recursive Function.

---

### 6. Anggota 6 — Modul Database File Handling & Dokumentasi (`penyimpanan.c`, `README.md`)
* **Fungsi yang Dikerjakan:**
  1. `void simpanData(const Transaksi *daftarTrx, int jumlahData)`
  2. `void muatData(Transaksi *daftarTrx, int *jumlahData)`
* **Detail Tugas:**
  * Gunakan konstanta `NAMA_FILE_DB` (`"database_servis.txt"`) yang sudah didefinisikan di `servis_gadget.h`.
  * Pada `simpanData`: buka file dengan `fopen(NAMA_FILE_DB, "w")` (atau mode binary `"wb"` dengan `fwrite`), tuliskan seluruh data `daftarTrx` termasuk daftar item layanan di dalamnya, lalu tutup file dengan `fclose()`.
  * Pada `muatData`: buka file dengan `fopen(NAMA_FILE_DB, "r")` (atau `"rb"` dengan `fread`). Jika file belum ada (`FILE *fp == NULL`), cukup biarkan `*jumlahData = 0` tanpa membuat program error. Jika file ada, muat seluruh data kembali ke array `daftarTrx` dan perbarui `*jumlahData`.
  * Setelah seluruh modul anggota selesai digabungkan, perbarui bagian bawah `README.md` ini dengan contoh *output* program jika diperlukan.
* **Materi Wajib:** File Handling (`fopen`, `fprintf`/`fwrite`, `fscanf`/`fread`, `fclose`), Pointer (`FILE *`), dan Perulangan.

---

## Struktur Data Referensi (`servis_gadget.h`)

Gunakan nama variabel *struct* berikut agar tidak terjadi error saat kompilasi:

```c
typedef struct {
    int id_layanan;
    char kategori[15];      // "HP" atau "Laptop"
    char nama_layanan[60];
    double harga;
} Layanan;

typedef struct {
    int id_transaksi;
    char nama_pelanggan[50];
    char no_hp[20];
    char jenis_gadget[15];  // "HP" atau "Laptop"
    char no_seri_imei[35];
    Layanan item_layanan[MAX_ITEM_KERANJANG];
    int jumlah_item;
    double subtotal;
    double diskon;
    double total_akhir;
} Transaksi;
```

---

## Panduan Langkah demi Langkah untuk Anggota Tim (Clone sampai Pull Request)

### 1. Terima Undangan GitHub
* Cek email yang terdaftar di GitHub kalian (atau klik ikon lonceng notifikasi di pojok kanan atas GitHub), lalu klik **Accept invitation** dari `azuraa-sena` agar kalian memiliki akses *push*.

### 2. Siapkan Folder & Clone Repositori ke Laptop
* Buka **File Explorer**, masuk ke folder tempat menyimpan proyek kuliah, lalu klik kanan di area kosong → pilih **Open in Terminal** (atau buka terminal di VS Code dengan `Ctrl + ` `).
* Jalankan perintah berikut satu per satu:
  ```bash
  git clone [https://github.com/azuraa-sena/sistem-servis-gadget.git](https://github.com/azuraa-sena/sistem-servis-gadget.git)
  cd sistem-servis-gadget
  code .
  ```
  *(Perintah `code .` akan langsung membuka folder proyek ini di VS Code).*

### 3. Buat Branch Sendiri (Jangan Ngoding Langsung di `main`)
Sebelum mulai mengedit kode, buat *branch* baru sesuai nomor anggota kalian di terminal VS Code:
```bash
git checkout -b fitur-anggota-2
```
*(Ganti angka `2` sesuai nomor anggota kalian, misalnya `fitur-anggota-3`, `fitur-anggota-4`, dst.).*

### 4. Kerjakan Modul & Aturan Wajib
* Edit **hanya file `.c` milik kalian masing-masing** yang sudah tersedia di folder proyek.
* **Jangan mengubah isi `servis_gadget.h`** tanpa diskusi dengan Lead.
* **Jangan membuat `int main()` baru** (fungsi `main()` hanya ada di `main.c`).
* Gunakan fungsi `bersihkanBuffer()` jika memakai `scanf` sebelum `fgets` agar input teks tidak terlewati.

### 5. Tes Kompilasi & Jalankan Program
Pastikan kode kalian tidak error saat digabung dengan seluruh modul lain:
```bash
gcc -Wall -Wextra main.c layanan.c input_transaksi.c kalkulasi_struk.c pencarian_laporan.c penyimpanan.c -o servis_gadget
```
Untuk menjalankan program:
* **Windows:** `./servis_gadget.exe`
* **Linux / macOS:** `./servis_gadget`

### 6. Upload Hasil Kerja & Buat Pull Request (PR)
Setelah kode lolos tes jalan, unggah ke *branch* kalian lewat terminal:
```bash
git add .
git commit -m "Selesai mengerjakan modul anggota X"
git push origin fitur-anggota-2
```
*(Sesuaikan nama branch dengan milik kalian)*. Terakhir, buka halaman GitHub repositori ini di browser, klik tombol hijau **Compare & pull request**, lalu klik **Create pull request** agar Lead dapat mengecek dan menggabungkannya ke `main`.