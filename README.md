# Sistem Manajemen Servis Gadget (CLI)

## 1. Anggota Kelompok
* **Anggota 1 (Lead & Integrator):** Muhammad Radhin Pasha — 261402029
* **Anggota 2 (Modul Katalog Layanan):** Raesa Azkiya — 261402035
* **Anggota 3 (Modul Input Transaksi & Keranjang):** Marvel Aldino Yong — 261402088
* **Anggota 4 (Modul Kalkulasi Biaya & Cetak Struk):** Falih Alfisyahri Alfian — 261402014
* **Anggota 5 (Modul Pencarian Riwayat & Laporan):** Gaby Septiana Panjaitan — 261402106
* **Anggota 6 (Modul Database File Handling & Dokumentasi):** Indah Nadya Putri Nasution — 261402008

---

## 2. Deskripsi & Skenario Program
**Sistem Manajemen Servis Gadget** adalah aplikasi berbasis *Command Line Interface* (CLI) yang ditulis dalam bahasa C untuk membantu operasional tempat servis elektronik (HP dan Laptop).

### Masalah Nyata yang Diselesaikan
Pencatatan transaksi servis secara manual di buku atau nota kertas sering menimbulkan risiko nota hilang, kesalahan perhitungan total biaya untuk pelanggan yang mengambil lebih dari satu jenis perbaikan, serta kesulitan mencari riwayat servis lama berdasarkan nomor seri/IMEI perangkat maupun nama pelanggan.

### Cara Kerja Umum Program
Program bekerja sebagai sistem kasir dan pencatatan servis terpadu dengan arsitektur modular (dipecah menjadi 1 file *header* `.h` dan 6 file sumber `.c`). Saat dijalankan, program otomatis memuat riwayat transaksi sebelumnya dari file database lokal (`database_servis.txt`), menyediakan menu interaktif untuk melihat katalog layanan, membuat transaksi multi-layanan dalam satu keranjang, menghitung diskon otomatis, mencetak struk pembayaran, mencari riwayat transaksi, hingga melihat total pendapatan dan menyimpan seluruh perubahan kembali ke file teks.

---

## 3. Alur Program
Berikut adalah langkah-langkah alur eksekusi program dari awal dijalankan hingga selesai:

1. **Mulai & Inisialisasi Sistem (`main.c`)**
   * Program mendeklarasikan array pusat untuk menampung daftar katalog layanan dan riwayat transaksi.
   * Program memanggil `inisialisasiKatalog()` untuk mengisi daftar paket servis HP dan Laptop beserta tarifnya ke dalam memori.
   * Program memanggil `muatData()` untuk membaca file `database_servis.txt`. Jika file ditemukan, seluruh riwayat transaksi sebelumnya dimuat ke array `daftarTransaksi`; jika belum ada, program mulai dengan `0` data.
2. **Menampilkan Menu Utama (`main.c`)**
   * Program masuk ke dalam perulangan menu utama dan menampilkan 6 pilihan menu (`[1]` Katalog Layanan, `[2]` Input Transaksi Baru, `[3]` Cari Riwayat Servis, `[4]` Laporan Rekapitulasi, `[5]` Simpan Manual, `[0]` Simpan & Keluar).
3. **Eksekusi Fitur Berdasarkan Pilihan Pengguna**
   * **Jika memilih Menu 1:** Program memanggil `tampilkanKatalog()` untuk menampilkan tabel daftar layanan HP dan Laptop beserta ID dan harganya.
   * **Jika memilih Menu 2:** Program memanggil `tambahTransaksi()`. Kasir menginput data pelanggan (nama, nomor HP, jenis gadget, nomor seri/IMEI) dan memilih satu atau lebih layanan servis ke dalam keranjang. Setelah selesai memilih layanan, program otomatis memanggil `hitungBiayaDanDiskon()` untuk menghitung subtotal, diskon, dan total akhir, lalu memanggil `cetakStrukTransaksi()` untuk mencetak struk ke layar.
   * **Jika memilih Menu 3:** Program memanggil `cariTransaksi()`. Kasir memasukkan kata kunci (Nama Pelanggan atau Nomor Seri/IMEI), lalu program menelusuri array transaksi dan menampilkan detail transaksi yang cocok.
   * **Jika memilih Menu 4:** Program memanggil `tampilkanLaporan()` untuk menghitung dan menampilkan jumlah seluruh transaksi serta total akumulasi pendapatan.
   * **Jika memilih Menu 5:** Program memanggil `simpanData()` untuk langsung menulis ulang seluruh data transaksi dari memori ke file `database_servis.txt`.
4. **Selesai & Keluar Program (`Menu 0`)**
   * Saat pengguna memilih `0`, program otomatis memanggil `simpanData()` terlebih dahulu agar tidak ada transaksi terbaru yang hilang, kemudian keluar dari perulangan menu dan mengakhiri program.

---

## 4. Struktur Data & Variabel Utama

### Konstanta Global (`servis_gadget.h`)
* `MAX_LAYANAN` (`20`): Batas maksimal jumlah jenis layanan servis yang dapat disimpan dalam katalog.
* `MAX_TRANSAKSI` (`100`): Batas maksimal jumlah riwayat transaksi yang dapat ditampung di memori.
* `MAX_ITEM_KERANJANG` (`10`): Batas maksimal jumlah item layanan dalam satu transaksi pelanggan.
* `NAMA_FILE_DB` (`"database_servis.txt"`): Nama file database lokal tempat penyimpanan permanen riwayat transaksi.

### Struktur Data (`struct` di `servis_gadget.h`)
1. **`Layanan`** — Menyimpan data satuan jenis perbaikan gadget:
   * `id_layanan` (`int`): Kode unik layanan (contoh: `101` untuk HP, `201` untuk Laptop).
   * `kategori` (`char[20]`): Kategori perangkat (`"HP"` atau `"Laptop"`).
   * `nama_layanan` (`char[60]`): Deskripsi jenis perbaikan (contoh: `"Ganti LCD / Layar Sentuh HP"`).
   * `harga` (`double`): Tarif biaya layanan dalam Rupiah.
2. **`Transaksi`** — Menyimpan data lengkap satu transaksi pelanggan (*nested struct*):
   * `id_transaksi` (`int`): Nomor urut unik transaksi.
   * `nama_pelanggan` (`char[50]`): Nama lengkap pelanggan.
   * `no_hp` (`char[20]`): Nomor telepon pelanggan yang dapat dihubungi.
   * `jenis_gadget` (`char[20]`): Tipe perangkat yang diservis (`HP` atau `Laptop`).
   * `no_seri_imei` (`char[30]`): Nomor IMEI (HP) atau *Serial Number* (Laptop).
   * `item_layanan` (`Layanan[MAX_ITEM_KERANJANG]`): Array *struct* berisi daftar layanan yang diambil pelanggan dalam satu transaksi.
   * `jumlah_item` (`int`): Banyaknya layanan yang masuk ke keranjang transaksi tersebut.
   * `subtotal` (`double`): Total biaya sebelum potongan diskon.
   * `diskon` (`double`): Nominal potongan harga yang didapat pelanggan.
   * `total_akhir` (`double`): Total biaya bersih yang harus dibayar pelanggan.

### Variabel Utama (`main.c`)
* `katalog[MAX_LAYANAN]` (`Layanan`): Array utama penyimpan seluruh daftar layanan servis yang tersedia.
* `jumlahLayanan` (`int`): Menyimpan jumlah aktual layanan yang aktif di dalam array `katalog`.
* `daftarTransaksi[MAX_TRANSAKSI]` (`Transaksi`): Array utama penyimpan seluruh riwayat transaksi pelanggan selama program berjalan.
* `jumlahData` (`int`): Menyimpan jumlah aktual transaksi yang tersimpan di dalam array `daftarTransaksi`.
* `pilihan` (`int`): Menyimpan input nomor menu yang dipilih pengguna pada menu utama.

---

## 5. Daftar Fungsi & Prosedur
Seluruh deklarasi prototipe fungsi dikelompokkan dalam satu file header pusat **`servis_gadget.h`** dan diimplementasikan secara terpisah ke dalam 6 file sumber `.c`:

### File `main.c` (Pengendali Utama)
* `int main()` — Fungsi utama yang menginisialisasi array pusat, memanggil fungsi pemuatan database awal, menampilkan menu utama secara berulang, dan mengarahkan eksekusi ke modul terkait.

### File `layanan.c` (Modul Katalog Layanan)
* `void inisialisasiKatalog(Layanan *katalog, int *jumlahLayanan)` — Mengisi data awal katalog layanan servis HP dan Laptop ke dalam array `katalog` serta memperbarui nilai `jumlahLayanan`.
* `void tampilkanKatalog(const Layanan *katalog, int jumlahLayanan)` — Menampilkan seluruh daftar layanan servis yang tersedia dalam format tabel rapi ke layar.

### File `input_transaksi.c` (Modul Input & Keranjang)
* `void tambahTransaksi(Transaksi *daftarTrx, int *jumlahData, const Layanan *katalog, int jumlahLayanan)` — Menangani proses input identitas pelanggan, pemilihan beberapa layanan ke dalam array `item_layanan`, serta memicu perhitungan biaya dan pencetakan struk.

### File `kalkulasi_struk.c` (Modul Kalkulasi & Struk)
* `void hitungBiayaDanDiskon(Transaksi *trx)` — Menjumlahkan harga seluruh item dalam keranjang menjadi `subtotal`, menghitung besaran `diskon`, dan menetapkan `total_akhir`.
* `void cetakStrukTransaksi(const Transaksi *trx)` — Mencetak tampilan struk pembayaran lengkap yang memuat identitas pelanggan, rincian item servis, subtotal, diskon, dan total bayar.

### File `pencarian_laporan.c` (Modul Pencarian & Laporan)
* `void cariTransaksi(const Transaksi *daftarTrx, int jumlahData)` — Mencari dan menampilkan riwayat transaksi berdasarkan kecocokan Nama Pelanggan atau Nomor Seri/IMEI perangkat.
* `void tampilkanLaporan(const Transaksi *daftarTrx, int jumlahData)` — Menghitung dan menampilkan rekapitulasi jumlah transaksi yang tercatat beserta total pendapatan keseluruhan.

### File `penyimpanan.c` (Modul File Handling)
* `void simpanData(const Transaksi *daftarTrx, int jumlahData)` — Menyimpan seluruh data transaksi beserta rincian item layanannya dari memori ke file `database_servis.txt`.
* `void muatData(Transaksi *daftarTrx, int *jumlahData)` — Membaca kembali data transaksi yang tersimpan di dalam file `database_servis.txt` ke memori saat program pertama kali dijalankan.

---

## 6. Implementasi Teknis Tambahan
* **File Handling (`penyimpanan.c`):** Diterapkan pada fungsi `simpanData()` menggunakan `fopen(..., "w")`, `fprintf()`, dan `fclose()` untuk menulis data transaksi ke `database_servis.txt`, serta pada fungsi `muatData()` menggunakan `fopen(..., "r")`, `fscanf()`, `fgets()`, dan `fclose()` agar data bersifat persisten meskipun program ditutup.
* **Pointer & Pass-by-Reference (`main.c` & seluruh modul `.c`):** Array utama `katalog` dan `daftarTransaksi` dideklarasikan di `main.c` lalu dikirim ke modul-modul lain melalui parameter pointer (`Layanan *`, `Transaksi *`, dan `int *jumlahData`). Parameter bertipe `const` digunakan pada fungsi baca-saja (seperti `tampilkanKatalog`, `cetakStrukTransaksi`, `cariTransaksi`, `tampilkanLaporan`, dan `simpanData`) untuk mencegah perubahan data yang tidak disengaja, sementara pointer file `FILE *` digunakan pada modul penyimpanan.
* **Nested Loop / Perulangan Bersarang (`penyimpanan.c`, `pencarian_laporan.c`, `input_transaksi.c`):** Diterapkan saat memproses data transaksi yang memiliki banyak item layanan di dalamnya—misalnya pada `simpanData()` dan `muatData()` di mana perulangan luar (`for` / `while`) menelusuri setiap `Transaksi`, sedangkan perulangan dalam (`for j`) menelusuri setiap elemen `item_layanan[j]` di dalam transaksi tersebut.

---
## 7. Cara Menjalankan Program
Buka terminal (Command Prompt, PowerShell, atau Terminal VS Code) di dalam folder proyek `sistem-servis-gadget`, lalu kompilasi seluruh file `.c` menjadi satu aplikasi dengan perintah:

```bash
gcc -Wall -Wextra main.c layanan.c input_transaksi.c kalkulasi_struk.c pencarian_laporan.c penyimpanan.c -o servis_gadget

Di Windows (PowerShell / CMD):
./servis_gadget.exe

Di Linux / macOS:
./servis_gadget