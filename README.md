# Sistem Pencatatan dan Pengelolaan Servis Gadget (C)

Aplikasi berbasis Command Line Interface (CLI) menggunakan bahasa pemrograman C untuk mengelola layanan servis HP dan Laptop, mulai dari katalog layanan, pencatatan transaksi pelanggan, kalkulasi biaya/diskon, cetak struk, pencarian riwayat, hingga penyimpanan database file lokal.

---

## Struktur File & Pembagian Tugas Tim

Setiap anggota **wajib** mengedit file `.c` sesuai nama yang ditentukan di bawah ini dan menyertakan `#include "servis_gadget.h"` di baris paling atas.

| Anggota | Peran | File Tanggung Jawab | Fokus Fitur |
| :--- | :--- | :--- | :--- |
| **Anggota 1** | Lead & Integrator | `servis_gadget.h`, `main.c` | Struktur data (`struct`), prototipe fungsi, menu utama CLI, & integrasi GitHub |
| **Anggota 2** | Modul Katalog Layanan | `layanan.c` | Inisialisasi daftar layanan & tabel harga (filter kategori HP / Laptop) |
| **Anggota 3** | Modul Input Transaksi | `input_transaksi.c` | Input data pelanggan, No. Seri/IMEI, & keranjang layanan (*nested loop*) |
| **Anggota 4** | Modul Biaya & Struk | `kalkulasi_struk.c` | Hitung subtotal, aturan diskon bertingkat, total akhir, & cetak struk |
| **Anggota 5** | Modul Pencarian & Laporan | `pencarian_laporan.c` | Cari riwayat servis (No. Seri/IMEI/Nama) & rekap total pendapatan |
| **Anggota 6** | Modul Database & Docs | `penyimpanan.c`, `README.md` | Simpan (`simpanData`) & muat (`muatData`) ke file `.txt` serta dokumentasi |

---

## Aturan Penting Sebelum Ngoding (Wajib Dibaca Tim)

1. **Jangan Mengubah `servis_gadget.h` Sembarangan:** File header ini adalah kontrak bersama. Jika butuh penambahan variabel di `struct` atau parameter fungsi, diskusikan dulu dengan Lead (Anggota 1).
2. **Nama Fungsi & Parameter Harus Sama Persis:** Jangan mengubah nama fungsi atau tipe parameter yang sudah tertulis di file `.c` kalian masing-masing.
3. **Jangan Membuat `int main()` Baru:** Fungsi `main()` hanya ada di `main.c`.
4. **Gunakan `bersihkanBuffer()`:** Jika memakai `scanf` sebelum `fgets`, panggil `bersihkanBuffer()` agar input teks tidak terlewati.

---

## Cara Kompilasi & Menjalankan Program

Pastikan seluruh file `.c` berada dalam satu folder yang sama, lalu buka terminal dan jalankan perintah berikut untuk menggabungkan semua modul:

```bash
gcc main.c layanan.c input_transaksi.c kalkulasi_struk.c pencarian_laporan.c penyimpanan.c -o servis_gadget
```

Untuk menjalankan program hasil kompilasi:
* **Windows:**
  ```bash
  ./servis_gadget.exe
  ```
* **Linux / macOS:**
  ```bash
  ./servis_gadget
  ```

---

## Alur Kerja Git & GitHub Tim

1. **Clone Repositori** (dilakukan sekali di awal):
   ```bash
   git clone https://github.com/azuraa-sena/sistem-servis-gadget.git
   cd sistem-servis-gadget
   ```
2. **Buat Branch Sendiri** sebelum mulai menulis kode (jangan langsung *push* ke `main`):
   ```bash
   git checkout -b fitur-anggota-2
   ```
3. **Simpan & Upload Perubahan** ke branch kalian:
   ```bash
   git add .
   git commit -m "Menambahkan fitur katalog layanan"
   git push origin fitur-anggota-2
   ```
4. **Pull Request (PR):** Buka halaman GitHub repositori ini, klik **Compare & pull request** dari branch kalian menuju branch `main` agar Lead dapat mengecek dan menggabungkan kode.