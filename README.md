# sistem-antrean-jus-kantin

Program CLI berbasis bahasa C untuk mengelola antrean pesanan jus di kantin kampus.

## Ringkasan

Penjual jus kantin sering menerima banyak pesanan sekaligus dengan jenis buah yang berbeda. Program ini mencatat pesanan mahasiswa, memisahkan pesanan yang sudah dibayar ke dalam antrean produksi, dan mengurutkan pembuatan berdasarkan buah yang paling banyak dipesan agar jus dengan buah yang sama dapat dibuat sekaligus.

## Alur Sistem

1. Pembeli memesan jenis buah dan jumlah gelas.
2. Pesanan hanya masuk ke antrean produksi setelah status pembayaran lunas.
3. Penjual dapat mengurutkan antrean berdasarkan jumlah permintaan buah terbanyak atau berdasarkan waktu pesan paling awal.
4. Pesanan yang selesai dibuat diperbarui statusnya dan dicatat ke riwayat.

## Rencana Fitur

- Pengelolaan pesanan (tambah, lihat antrean, ubah status bayar atau selesai, dan batalkan pesanan).
- Pengurutan antrean berdasarkan jumlah permintaan buah terbanyak dan waktu pemesanan.
- Pencarian pesanan berdasarkan ID, nama pembeli, atau jenis buah.
- Penyimpanan dan pembacaan data pesanan serta riwayat menggunakan file lokal.
- Pengelolaan data di memori menggunakan `struct` dan array of `struct`.

## Struktur Proyek

```text
sistem-antrean-jus-kantin/
├── src/
│   └── main.c
├── .gitignore
└── README.md
```

## Build dan Menjalankan Program

Membutuhkan compiler C seperti `gcc` (MinGW di Windows atau GCC di Linux/macOS).

```bash
gcc src/main.c -o antrean-jus
```

Jalankan binary hasil kompilasi:

```bash
# Windows
antrean-jus.exe

# Linux / macOS
./antrean-jus
```

## Status Pengembangan

Repository saat ini berisi kerangka awal proyek. Implementasi fitur inti dikerjakan secara bertahap oleh anggota tim melalui commit masing-masing.

## Tim

- [@seandychang9](https://github.com/seandychang9)
- [@CelvinAprilian-cloud](https://github.com/CelvinAprilian-cloud/CelvinAprilian-cloud)
