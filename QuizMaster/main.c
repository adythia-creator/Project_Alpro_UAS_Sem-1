
#include <stdio.h>
#include "auth.h"
#include "quiz.h"
#include "history.h"

void dashboard(char email[]) {

    int pilihan;

    printf("\n====================================\n");
    printf("Selamat datang, %s!\n", email);
    printf("====================================\n");

    while (1) {

        printf("\n1. Mulai Kuis\n");
        printf("2. Riwayat Kuis\n");
        printf("3. Logout\n");
        printf("====================================\n");
        printf("Pilih menu: ");

        if (scanf("%d", &pilihan) != 1) {

            printf("\nInput tidak valid!\n");

            int karakter;
            while ((karakter = getchar()) != '\n' && karakter != EOF);

            continue;
        }

        switch (pilihan) {

            case 1:
                mulaiKuis(email);
                break;

            case 2:
                lihatRiwayat(email);
                break;

            case 3:
                printf("\nLogout berhasil!\n");
                return;

            default:
                printf("\nPilihan tidak valid!\n");
        }
    }
}

void tampilkanMenu() {

    printf("\n====================================\n");
    printf("          WELCOME TO QUIZMASTER\n");
    printf("====================================\n");
    printf("1. Login\n");
    printf("2. Register\n");
    printf("3. Keluar\n");
    printf("====================================\n");
    printf("Pilih menu: ");
}

int main() {

    int pilihan;
    char email[100];

    while (1) {

        tampilkanMenu();

        if (scanf("%d", &pilihan) != 1) {

            printf("\nInput tidak valid!\n");

            int karakter;
            while ((karakter = getchar()) != '\n' && karakter != EOF);

            continue;
        }

        switch (pilihan) {

            case 1:
                if (loginUser(email)) {
                    dashboard(email);
                }
                break;

            case 2:
                registerUser();
                break;

            case 3:
                printf("\nTerima kasih telah menggunakan QuizMaster!\n");
                return 0;

            default:
                printf("\nPilihan tidak valid!\n");
        }
    }

    return 0;
}
