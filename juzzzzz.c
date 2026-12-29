#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

// warna ANSI
#define HIJAU  "\033[1;32m"
#define KUNING "\033[1;33m"
#define MERAH  "\033[1;31m"
#define NORMAL "\033[0m"

#define MAKS 100
#define PIN_ADMIN "1234"   // ganti PIN admin di sini
#define MAKS_BUAH 5   // maksimal buah dalam 1 jus campur
#define FILE_DATA "pesanan.txt"
#define FILE_RIWAYAT "riwayat.txt"
#define FILE_STOK "stok.txt"

typedef struct {
    int id;            // makin kecil = makin awal pesan
    char nama[40];
    char buah[100];    // jus campur dipisah '+', mis. alpukat+mangga
    int jumlah;
    int lunas;         // 0 = belum, 1 = lunas
    int selesai;       // 0 = belum, 1 = selesai
    long long waktu;   // waktu order (detik sejak 1970)
} Pesanan;

Pesanan data[MAKS];
int n = 0;

// ---------- DESAIN ---------- //
void garis(void) {
    printf(HIJAU "+==========================================+\n" NORMAL);
}

void judul(const char *teks) {           // teks ditaruh di tengah kotak
    int lebar = 42, kiri = (lebar - (int)strlen(teks)) / 2;
    printf(HIJAU "|" KUNING "%*s%-*s" HIJAU "|\n" NORMAL, kiri, "", lebar - kiri, teks);
}

void banner(void) {
    printf("\n");
    garis();
    judul("T E M E N A N   S E H A T");
    garis();
}

// ---------- INPUT ---------- //
void bacaTeks(const char *pesan, char *hasil, int ukuran) {
    char *p;
    char buf[100];
    do {
        printf("%s", pesan);
        if (!fgets(buf, sizeof buf, stdin)) exit(0);
        if (!strchr(buf, '\n')) {            // buang sisa input
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        }
        buf[strcspn(buf, "\r\n")] = '\0';
        for (p = buf; *p; p++)
            if (*p == '|') *p = ' ';         // '|' dipakai sebagai pemisah file
    } while (buf[0] == '\0');
    snprintf(hasil, ukuran, "%s", buf);
}

int bacaAngka(const char *pesan, int min, int max) {
    char buf[20], sisa;
    int x;
    while (1) {
        bacaTeks(pesan, buf, sizeof buf);
        if (sscanf(buf, "%d %c", &x, &sisa) == 1 && x >= min && x <= max) return x;
        printf("Masukkan angka %d - %d.\n", min, max);
    }
}

void kecilkan(char *s) {
    for (; *s; s++) *s = tolower((unsigned char)*s);
}

// Menu buah (urut abjad).
const char *MENU[] = {"alpukat", "apel", "jambu", "jeruk", "mangga",
                      "melon", "naga", "pisang", "semangka", "stroberi"};
#define JML_MENU ((int)(sizeof MENU / sizeof MENU[0]))

int habis[JML_MENU];   // 1 = stok habis

// ---------- STOK ---------- //
int cariBuah(const char *nama) {
    int i;
    for (i = 0; i < JML_MENU; i++)
        if (strcmp(MENU[i], nama) == 0) return i;
    return -1;
}

void muatStok(void) {                 // file berisi nama buah yang habis
    FILE *f = fopen(FILE_STOK, "r");
    if (!f) return;
    char nama[20];
    while (fscanf(f, "%19s", nama) == 1) {
        int i = cariBuah(nama);
        if (i >= 0) habis[i] = 1;
    }
    fclose(f);
}

void simpanStok(void) {
    int i;
    FILE *f = fopen(FILE_STOK, "w");
    if (!f) { printf("Gagal menyimpan stok!\n"); return; }
    for (i = 0; i < JML_MENU; i++)
        if (habis[i]) fprintf(f, "%s\n", MENU[i]);
    fclose(f);
}

void tampilMenu(void) {
    int i;
    printf("\n");
    garis();
    judul("MENU BUAH");
    garis();
    for (i = 0; i < JML_MENU; i++)
        printf(HIJAU "|" NORMAL "   %-24s %s%-12s" NORMAL "  " HIJAU "|\n" NORMAL,
               MENU[i], habis[i] ? MERAH : HIJAU, habis[i] ? "HABIS" : "tersedia");
    garis();
}

void aturStok(void) {
    char nama[20];
    tampilMenu();
    bacaTeks("Nama buah yang mau diubah stoknya: ", nama, sizeof nama);
    kecilkan(nama);
    int i = cariBuah(nama);
    if (i < 0) { printf("Buah tidak ada di menu.\n"); return; }
    habis[i] = !habis[i];
    simpanStok();
    printf("%s sekarang %s.\n", MENU[i], habis[i] ? "HABIS" : "tersedia");
}

// Ketik "mangga" atau "mangga alpukat" untuk campur.
// Mengembalikan 0 jika dibatalkan
int inputBuah(char *hasil, int ukuran) {
    char *t;
    int i;
    tampilMenu();
    while (1) {
        char buf[100];
        int dipilih[JML_MENU], banyak = 0, salah = 0;
        memset(dipilih, 0, sizeof dipilih);
        bacaTeks("Tulis buahnya (atau batal): ", buf, sizeof buf);
        kecilkan(buf);
        if (strcmp(buf, "batal") == 0) return 0;
        for (t = strtok(buf, " ,+"); t; t = strtok(NULL, " ,+")) {
            int i = cariBuah(t);
            if (i < 0) { printf("'%s' tidak ada di menu.\n", t); salah = 1; }
            else if (habis[i]) { printf("Maaf, stok %s habis.\n", t); salah = 1; }
            else if (!dipilih[i]) { dipilih[i] = 1; banyak++; }
        }
        if (salah) continue;
        if (banyak == 0 || banyak > MAKS_BUAH) {
            printf("Pilih 1 - %d buah.\n", MAKS_BUAH);
            continue;
        }
        hasil[0] = '\0';
        for (i = 0; i < JML_MENU; i++) {
            if (!dipilih[i]) continue;
            if (hasil[0]) strncat(hasil, "+", ukuran - strlen(hasil) - 1);
            strncat(hasil, MENU[i], ukuran - strlen(hasil) - 1);
        }
        return 1;
    }
}

// ---------- FILE PROCESSING ---------- //
void simpan(void) {
    int i;
    FILE *f = fopen(FILE_DATA, "w");
    if (!f) { printf("Gagal menyimpan data!\n"); return; }
    for (i = 0; i < n; i++)
        fprintf(f, "%d|%s|%s|%d|%d|%d|%lld\n", data[i].id, data[i].nama, data[i].buah,
                data[i].jumlah, data[i].lunas, data[i].selesai, data[i].waktu);
    fclose(f);
}

void muat(void) {
    FILE *f = fopen(FILE_DATA, "r");
    if (!f) return;                          // belum ada data
    Pesanan p;
    while (n < MAKS && fscanf(f, "%d|%39[^|]|%99[^|]|%d|%d|%d|%lld", &p.id, p.nama,
                              p.buah, &p.jumlah, &p.lunas, &p.selesai, &p.waktu) == 7)
        data[n++] = p;
    fclose(f);
}

void catatRiwayat(Pesanan p) {
    FILE *f = fopen(FILE_RIWAYAT, "a");
    if (!f) return;
    fprintf(f, "%d|%s|%s|%d\n", p.id, p.nama, p.buah, p.jumlah);
    fclose(f);
}

// ---------- TAMPILAN ---------- //
void header(void) {
    printf("\n" KUNING "%-4s %-15s %-20s %-24s %-6s %-6s %s\n", "ID", "Waktu order", "Nama", "Buah", "Gelas", "Bayar", "Status");
    printf(HIJAU "------------------------------------------------------------------------------------\n" NORMAL);
}

void baris(Pesanan p) {
    char jam[16];
    time_t t = (time_t)p.waktu;
    strftime(jam, sizeof jam, "%d/%m %H:%M:%S", localtime(&t));
    printf("%-4d %-15s %-20s %-24s %-6d %-6s %s\n", p.id, jam, p.nama, p.buah, p.jumlah,
           p.lunas ? "Lunas" : "Belum", p.selesai ? "Selesai" : "Proses");
}

void lihatSemua(void) {
    int i;
    if (n == 0) { printf("Belum ada pesanan.\n"); return; }
    header();
    for (i = 0; i < n; i++) baris(data[i]);
}

// ---------- SEARCHING ---------- //
int cariIndex(int id) {
    int i;
    for (i = 0; i < n; i++)
        if (data[i].id == id) return i;
    return -1;
}

void cariPesanan(void) {
    int i;
    int pilih = bacaAngka("Cari berdasarkan 1.ID 2.Nama 3.Buah: ", 1, 3);
    char kunci[40], isi[100];
    int ketemu = 0;
    bacaTeks("Kata kunci: ", kunci, sizeof kunci);
    kecilkan(kunci);
    header();
    for (i = 0; i < n; i++) {
        if (pilih == 1) snprintf(isi, sizeof isi, "%d", data[i].id);
        else snprintf(isi, sizeof isi, "%s", pilih == 2 ? data[i].nama : data[i].buah);
        kecilkan(isi);
        // ID harus sama persis, nama/buah boleh sebagian
        if (pilih == 1 ? strcmp(isi, kunci) == 0 : strstr(isi, kunci) != NULL) {
            baris(data[i]);
            ketemu++;
        }
    }
    if (!ketemu) printf("Tidak ditemukan.\n");
}

// ---------- PRIORITAS ANTREAN & BATCH PRODUCTION ---------- //

// Memeriksa apakah suatu resep menggunakan buah tertentu.
// Resep disimpan seperti: apel+alpukat+mangga
int memakaiBuah(const char *resep, const char *buah) {
    char salinan[100];
    char *token;

    snprintf(salinan, sizeof salinan, "%s", resep);
    token = strtok(salinan, "+");

    while (token != NULL) {
        if (strcmp(token, buah) == 0) return 1;
        token = strtok(NULL, "+");
    }
    return 0;
}

// Antrean memakai FIFO: waktu paling awal diproses lebih dahulu.
// Jika waktunya sama, ID yang lebih kecil didahulukan.
int harusTukarFIFO(Pesanan a, Pesanan b) {
    if (a.waktu != b.waktu) return a.waktu > b.waktu;
    return a.id > b.id;
}

void lihatAntrean(void) {
    int i, j, m = 0;
    Pesanan q[MAKS];

    // Hanya pesanan yang sudah lunas dan belum selesai.
    for (i = 0; i < n; i++) {
        if (data[i].lunas && !data[i].selesai) {
            q[m++] = data[i];
        }
    }

    if (m == 0) {
        printf("Antrean produksi kosong. Pastikan ada pesanan yang sudah lunas.\n");
        return;
    }

    // Urutkan berdasarkan FIFO tanpa mengubah data asli.
    for (i = 0; i < m - 1; i++) {
        for (j = 0; j < m - 1 - i; j++) {
            if (harusTukarFIFO(q[j], q[j + 1])) {
                Pesanan sementara = q[j];
                q[j] = q[j + 1];
                q[j + 1] = sementara;
            }
        }
    }

    printf("\nANTREAN PRODUKSI (FIFO)\n");
    printf("Pesanan paling lama yang sudah lunas berada di urutan pertama.\n");
    header();
    for (i = 0; i < m; i++) baris(q[i]);
}

// Menghitung kebutuhan bahan dari semua pesanan yang siap diproduksi.
// Satu gelas resep apel+alpukat dihitung sebagai 1 porsi apel
// dan 1 porsi alpukat. Hasil jus setiap pelanggan tetap dibuat terpisah.
void lihatBatchBahan(void) {
    int i, j, k;
    int total[JML_MENU];
    int jumlahPesanan = 0;
    int totalGelas = 0;
    int adaBahan = 0;

    for (i = 0; i < JML_MENU; i++) total[i] = 0;

    for (i = 0; i < n; i++) {
        if (data[i].lunas && !data[i].selesai) {
            jumlahPesanan++;
            totalGelas += data[i].jumlah;

            for (j = 0; j < JML_MENU; j++) {
                if (memakaiBuah(data[i].buah, MENU[j])) {
                    total[j] += data[i].jumlah;
                }
            }
        }
    }

    printf("\n");
    garis();
    judul("REKAP BATCH BAHAN");
    garis();

    if (jumlahPesanan == 0) {
        printf("Belum ada pesanan lunas yang menunggu produksi.\n");
        return;
    }

    printf("Jumlah pesanan siap produksi : %d\n", jumlahPesanan);
    printf("Total gelas yang harus dibuat: %d\n", totalGelas);
    printf("\n%-15s %-18s %s\n", "NAMA BUAH", "KEBUTUHAN PORSI", "STATUS STOK");
    printf("--------------------------------------------------\n");

    for (i = 0; i < JML_MENU; i++) {
        if (total[i] > 0) {
            printf("%-15s %-18d %s\n",
                   MENU[i], total[i], habis[i] ? "HABIS" : "Tersedia");
            adaBahan = 1;
        }
    }

    if (!adaBahan) printf("Tidak ada bahan yang tercatat.\n");

    printf("\nDETAIL PESANAN PER BAHAN\n");
    printf("--------------------------------------------------\n");

    for (i = 0; i < JML_MENU; i++) {
        if (total[i] > 0) {
            printf("%s: ", MENU[i]);
            k = 0;

            for (j = 0; j < n; j++) {
                if (data[j].lunas && !data[j].selesai &&
                    memakaiBuah(data[j].buah, MENU[i])) {
                    if (k > 0) printf(", ");
                    printf("ID %d (%d gelas)", data[j].id, data[j].jumlah);
                    k++;
                }
            }
            printf("\n");
        }
    }

    printf("\nCATATAN: Rekap ini untuk persiapan bahan bersama.\n");
    printf("Setiap pesanan tetap dibuat sesuai resep dan ID masing-masing.\n");
}

// ---------- CREATE, UPDATE, DELETE ---------- //
void tambah(void) {
    int i;
    if (n >= MAKS) { printf("Data penuh.\n"); return; }
    Pesanan p;
    p.id = 1;
    for (i = 0; i < n; i++)
        if (data[i].id >= p.id) p.id = data[i].id + 1;
    bacaTeks("Nama pembeli: ", p.nama, sizeof p.nama);
    if (!inputBuah(p.buah, sizeof p.buah)) return;
    p.jumlah = bacaAngka("Jumlah gelas: ", 1, 50);
    p.lunas = 0;                             // dikonfirmasi admin
    p.selesai = 0;
    p.waktu = (long long)time(NULL);         // otomatis saat pesan
    data[n++] = p;
    simpan();
    printf("Pesanan tersimpan dengan ID %d. Silakan scan QRIS di kasir.\n", p.id);
}

void ubahStatus(void) {
    int i = cariIndex(bacaAngka("ID pesanan: ", 1, 1000000));
    if (i < 0) { printf("ID tidak ditemukan.\n"); return; }
    if (data[i].selesai) { printf("Pesanan sudah selesai.\n"); return; }
    if (bacaAngka("1.Tandai lunas 2.Tandai selesai: ", 1, 2) == 1) {
        data[i].lunas = 1;
    } else {
        if (!data[i].lunas) { printf("Belum lunas, tidak bisa diselesaikan.\n"); return; }
        data[i].selesai = 1;
        catatRiwayat(data[i]);
    }
    simpan();
    printf("Status diperbarui.\n");
}

void batalkan(void) {
    int i = cariIndex(bacaAngka("ID pesanan: ", 1, 1000000));
    if (i < 0) { printf("ID tidak ditemukan.\n"); return; }
    if (data[i].selesai) { printf("Pesanan selesai tidak bisa dibatalkan.\n"); return; }
    for (; i < n - 1; i++) data[i] = data[i + 1];
    n--;
    simpan();
    printf("Pesanan dibatalkan.\n");
}

// ---------- MENU ---------- //
void item(const char *teks) {
    printf(HIJAU "|" NORMAL "   %-39s" HIJAU "|\n" NORMAL, teks);
}

int loginAdmin(void) {
    int sisa;
    char pin[20];
    for (sisa = 3; sisa > 0; sisa--) {
        bacaTeks("PIN admin: ", pin, sizeof pin);
        if (strcmp(pin, PIN_ADMIN) == 0) return 1;
        printf(MERAH "PIN salah. Sisa percobaan: %d\n" NORMAL, sisa - 1);
    }
    return 0;
}

void menuPembeli(void) {
    int pilih;
    do {
        banner();
        item("1. Pesan jus");
        item("2. Lihat antrean produksi");
        item("3. Cari pesanan");
        item("0. Kembali");
        garis();
        pilih = bacaAngka("Pilih: ", 0, 3);
        switch (pilih) {
            case 1: tambah(); break;
            case 2: lihatAntrean(); break;
            case 3: cariPesanan(); break;
        }
    } while (pilih != 0);
}

void menuAdmin(void) {
    int pilih;
    do {
        banner();
        item("1. Lihat semua pesanan");
        item("2. Lihat antrean produksi (FIFO)");
        item("3. Rekap batch bahan");
        item("4. Ubah status (lunas / selesai)");
        item("5. Batalkan pesanan");
        item("6. Cari pesanan");
        item("7. Atur stok buah");
        item("0. Logout");
        garis();
        pilih = bacaAngka("Pilih: ", 0, 7);
        switch (pilih) {
            case 1: lihatSemua(); break;
            case 2: lihatAntrean(); break;
            case 3: lihatBatchBahan(); break;
            case 4: ubahStatus(); break;
            case 5: batalkan(); break;
            case 6: cariPesanan(); break;
            case 7: aturStok(); break;
        }
    } while (pilih != 0);
}

int main(void) {
    int pilih;
#ifdef _WIN32
    system("");                 
#endif
    muat();
    muatStok();
    do {
        banner();
        item("1. Pembeli");
        item("2. Admin");
        item("0. Keluar");
        garis();
        pilih = bacaAngka("Masuk sebagai: ", 0, 2);
        if (pilih == 1) menuPembeli();
        else if (pilih == 2 && loginAdmin()) menuAdmin();
    } while (pilih != 0);
    printf(KUNING "\nTerima kasih sudah mampir di Temenan Sehat!\n" NORMAL);
    return 0;
}
