
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "quiz.h"
#include "history.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#define MAKS_SOAL 100
#define JUMLAH_SOAL 5

typedef struct {
    char kategori[30];
    char pertanyaan[200];
    char pilihan[5][100];
    char kunci;
} Soal;

int bacaSoal(Soal daftarSoal[]) {

    FILE *file = fopen("data/questions.txt", "r");

    if (file == NULL) {
        printf("Gagal membuka file questions.txt!\n");
        return 0;
    }

    char baris[800];
    int jumlah = 0;

    while (fgets(baris, sizeof(baris), file) != NULL &&
           jumlah < MAKS_SOAL) {

        int hasil = sscanf(
            baris,
            "%29[^|]|%199[^|]|%99[^|]|%99[^|]|%99[^|]|%99[^|]|%99[^|]|%c",
            daftarSoal[jumlah].kategori,
            daftarSoal[jumlah].pertanyaan,
            daftarSoal[jumlah].pilihan[0],
            daftarSoal[jumlah].pilihan[1],
            daftarSoal[jumlah].pilihan[2],
            daftarSoal[jumlah].pilihan[3],
            daftarSoal[jumlah].pilihan[4],
            &daftarSoal[jumlah].kunci
        );

        if (hasil == 8) {
            jumlah++;
        }
    }

    fclose(file);
    return jumlah;
}

void acakSoal(Soal daftarSoal[], int jumlah) {

    for (int i = jumlah - 1; i > 0; i--) {

        int j = rand() % (i + 1);

        Soal sementara = daftarSoal[i];
        daftarSoal[i] = daftarSoal[j];
        daftarSoal[j] = sementara;
    }
}

void hitungMundur() {

    printf("\nKuis akan dimulai...\n");

    for (int i = 3; i >= 1; i--) {

        printf("%d...\n", i);

        #ifdef _WIN32
        Sleep(1000);
        #else
        sleep(1);
        #endif
    }

    printf("MULAI!\n\n");
}

void mulaiKuis(char email[]) {

    Soal semuaSoal[MAKS_SOAL];
    Soal soalTerpilih[MAKS_SOAL];

    int jumlahSemua = bacaSoal(semuaSoal);

    if (jumlahSemua == 0) {
        printf("\nBelum ada soal yang tersedia!\n");
        return;
    }

    char pilihanKategori[20];

    printf("\n====================================\n");
    printf("          PILIH MATERI KUIS\n");
    printf("====================================\n");
    printf("1. Numerik\n");
    printf("2. Literasi\n");
    printf("3. Pengetahuan Umum\n");
    printf("------------------------------------\n");
    printf("Kamu boleh memilih lebih dari satu.\n");
    printf("Contoh: 1,3\n");
    printf("Pilihan: ");

    scanf("%19s", pilihanKategori);

    int pilihNumerik = strchr(pilihanKategori, '1') != NULL;
    int pilihLiterasi = strchr(pilihanKategori, '2') != NULL;
    int pilihUmum = strchr(pilihanKategori, '3') != NULL;

    int valid = 1;

    for (int i = 0; pilihanKategori[i] != '\0'; i++) {

        if (pilihanKategori[i] != '1' &&
            pilihanKategori[i] != '2' &&
            pilihanKategori[i] != '3' &&
            pilihanKategori[i] != ',') {

            valid = 0;
        }
    }

    if (!valid ||
        (!pilihNumerik && !pilihLiterasi && !pilihUmum)) {

        printf("\nPilihan kategori tidak valid!\n");
        return;
    }

    int jumlahTerpilih = 0;

    for (int i = 0; i < jumlahSemua; i++) {

        if ((pilihNumerik &&
             strcmp(semuaSoal[i].kategori, "Numerik") == 0) ||

            (pilihLiterasi &&
             strcmp(semuaSoal[i].kategori, "Literasi") == 0) ||

            (pilihUmum &&
             strcmp(semuaSoal[i].kategori, "Pengetahuan Umum") == 0)) {

            soalTerpilih[jumlahTerpilih] = semuaSoal[i];
            jumlahTerpilih++;
        }
    }

    if (jumlahTerpilih < JUMLAH_SOAL) {

        printf("\nSoal tidak cukup untuk memulai kuis!\n");
        printf("Minimal tersedia 5 soal dari kategori pilihanmu.\n");
        return;
    }

    char kategoriDipilih[100] = "";

    if (pilihNumerik) {
        strcat(kategoriDipilih, "Numerik");
    }

    if (pilihLiterasi) {
        if (kategoriDipilih[0] != '\0') {
            strcat(kategoriDipilih, ", ");
        }
        strcat(kategoriDipilih, "Literasi");
    }

    if (pilihUmum) {
        if (kategoriDipilih[0] != '\0') {
            strcat(kategoriDipilih, ", ");
        }
        strcat(kategoriDipilih, "Pengetahuan Umum");
    }

    srand((unsigned int)time(NULL));

    acakSoal(soalTerpilih, jumlahTerpilih);

    int benar = 0;
    int salah = 0;
    char jawaban;

    hitungMundur();

    for (int i = 0; i < JUMLAH_SOAL; i++) {

        printf("\n====================================\n");
        printf("Soal %d dari %d\n", i + 1, JUMLAH_SOAL);
        printf("Kategori: %s\n", soalTerpilih[i].kategori);
        printf("------------------------------------\n");

        printf("%s\n\n", soalTerpilih[i].pertanyaan);

        for (int j = 0; j < 5; j++) {
            printf("%c. %s\n", 'A' + j,
                   soalTerpilih[i].pilihan[j]);
        }

        while (1) {

            printf("\nJawabanmu (A-E): ");
            scanf(" %c", &jawaban);

            if (jawaban >= 'a' && jawaban <= 'e') {
                jawaban -= 32;
            }

            if (jawaban >= 'A' && jawaban <= 'E') {
                break;
            }

            printf("Jawaban tidak valid! Masukkan A sampai E.\n");
        }

        if (jawaban == soalTerpilih[i].kunci) {

            printf("Benar! +20 poin.\n");
            benar++;

        } else {

            printf("Kurang tepat! Jawaban benar: %c.\n",
                   soalTerpilih[i].kunci);
            salah++;
        }
    }

    int skor = benar * 20;

    printf("\n====================================\n");
    printf("             HASIL KUIS\n");
    printf("====================================\n");
    printf("Jumlah soal     : %d\n", JUMLAH_SOAL);
    printf("Jawaban benar   : %d\n", benar);
    printf("Jawaban salah   : %d\n", salah);
    printf("------------------------------------\n");
    printf("TOTAL SKOR      : %d / 100\n", skor);
    printf("====================================\n");

    simpanRiwayat(email, kategoriDipilih, benar, salah, skor);
}
