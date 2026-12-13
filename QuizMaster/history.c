
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "history.h"

void simpanRiwayat(char email[], char kategori[],
                   int benar, int salah, int skor) {

    FILE *file = fopen("data/history.txt", "a");

    if (file == NULL) {
        printf("\nGagal menyimpan riwayat kuis!\n");
        return;
    }

    time_t waktuSekarang = time(NULL);
    struct tm *waktu = localtime(&waktuSekarang);

    char tanggal[30];

    strftime(tanggal, sizeof(tanggal),
             "%d-%m-%Y %H:%M", waktu);

    fprintf(file, "%s|%s|%s|%d|%d|%d\n",
            email, tanggal, kategori,
            benar, salah, skor);

    fclose(file);

    printf("\nRiwayat kuis berhasil disimpan!\n");
}

void lihatRiwayat(char email[]) {

    FILE *file = fopen("data/history.txt", "r");

    char baris[500];
    char emailData[100];
    char tanggal[30];
    char kategori[100];

    int benar, salah, skor;
    int nomor = 1;

    printf("\n====================================\n");
    printf("             RIWAYAT KUIS\n");
    printf("====================================\n");

    if (file == NULL) {

        printf("\nBelum ada riwayat kuis.\n");

    } else {

        while (fgets(baris, sizeof(baris), file) != NULL) {

            int hasil = sscanf(
                baris,
                "%99[^|]|%29[^|]|%99[^|]|%d|%d|%d",
                emailData,
                tanggal,
                kategori,
                &benar,
                &salah,
                &skor
            );

            if (hasil == 6 && strcmp(emailData, email) == 0) {

                printf("\nRiwayat ke-%d\n", nomor);
                printf("Tanggal       : %s\n", tanggal);
                printf("Kategori      : %s\n", kategori);
                printf("Jawaban benar : %d\n", benar);
                printf("Jawaban salah : %d\n", salah);
                printf("Skor          : %d / 100\n", skor);

                printf("------------------------------------\n");

                nomor++;
            }
        }

        fclose(file);

        if (nomor == 1) {
            printf("\nKamu belum memiliki riwayat kuis.\n");
        }
    }

    int pilihan;

    while (1) {

        printf("\n1. Kembali\n");
        printf("------------------------------------\n");
        printf("Pilih menu: ");

        if (scanf("%d", &pilihan) != 1) {

            printf("\nInput tidak valid! Masukkan angka 1.\n");

            int karakter;
            while ((karakter = getchar()) != '\n' && karakter != EOF);

            continue;
        }

        if (pilihan == 1) {
            break;
        }

        printf("\nPilihan tidak valid! Silakan pilih 1.\n");
    }
}
