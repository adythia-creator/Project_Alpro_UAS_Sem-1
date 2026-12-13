#include <stdio.h>
#include <string.h>
#include "auth.h"

// Memeriksa format email
int validEmail(char email[]) {
    int panjang = strlen(email);

    if (panjang <= 10) {
        return 0;
    }

    if (strcmp(email + panjang - 10, "@gmail.com") != 0) {
        return 0;
    }

    for (int i = 0; i < panjang - 10; i++) {
        if (!((email[i] >= 'a' && email[i] <= 'z') ||
              (email[i] >= '0' && email[i] <= '9') ||
              email[i] == '.')) {
            return 0;
        }

        if (email[i] == '.' &&
            (i == 0 || i == panjang - 11 || email[i - 1] == '.')) {
            return 0;
        }
    }

    return 1;
}

// Memeriksa email yang sudah terdaftar
int emailTerdaftar(char email[]) {
    char savedEmail[100];
    char savedPassword[100];

    FILE *file = fopen("data/users.txt", "r");

    if (file == NULL) {
        return 0;
    }

    while (fscanf(file, "%99[^|]|%99[^\n]\n",
                  savedEmail, savedPassword) == 2) {

        if (strcmp(email, savedEmail) == 0) {
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}

// REGISTER
void registerUser() {
    char email[100];
    char password[100];

    printf("\n===== REGISTER QUIZMASTER =====\n");

    while (1) {
        printf("Masukkan email: ");
        scanf("%99s", email);

        if (!validEmail(email)) {
            printf("Email tidak valid! Gunakan format nama@gmail.com dengan huruf kecil.\n\n");
            continue;
        }

        if (emailTerdaftar(email)) {
            printf("Email sudah digunakan! Silakan gunakan email lain.\n\n");
            continue;
        }

        break;
    }

    while (1) {
        printf("Masukkan password: ");
        scanf("%99s", password);

        if (strlen(password) < 5) {
            printf("Password minimal 5 karakter!\n\n");
            continue;
        }

        if (strchr(password, '|') != NULL) {
            printf("Password tidak boleh menggunakan simbol |.\n\n");
            continue;
        }

        break;
    }

    FILE *file = fopen("data/users.txt", "a");

    if (file == NULL) {
        printf("Gagal membuka file!\n");
        return;
    }

    fprintf(file, "%s|%s\n", email, password);
    fclose(file);

    printf("\nRegistrasi berhasil!\n");
}

// LOGIN
int loginUser(char email[]) {
    char password[100];
    char savedEmail[100];
    char savedPassword[100];

    int ditemukan;

    printf("\n===== LOGIN QUIZMASTER =====\n");

    while (1) {
        printf("Masukkan email: ");
        scanf("%99s", email);

        if (!validEmail(email)) {
            printf("Format email salah! Gunakan nama@gmail.com dengan huruf kecil.\n\n");
            continue;
        }

        if (!emailTerdaftar(email)) {
            printf("Email belum terdaftar! Silakan masukkan kembali.\n\n");
            continue;
        }

        break;
    }

    while (1) {
        printf("Masukkan password: ");
        scanf("%99s", password);

        FILE *file = fopen("data/users.txt", "r");

        if (file == NULL) {
            printf("Gagal membuka data akun!\n");
            return 0;
        }

        ditemukan = 0;

        while (fscanf(file, "%99[^|]|%99[^\n]\n",
                      savedEmail, savedPassword) == 2) {

            if (strcmp(email, savedEmail) == 0 &&
                strcmp(password, savedPassword) == 0) {
                ditemukan = 1;
                break;
            }
        }

        fclose(file);

        if (ditemukan) {
            printf("\nLogin berhasil!\n");
            return 1;
        } else {
            printf("Password salah! Silakan masukkan kembali.\n\n");
        }
    }
}