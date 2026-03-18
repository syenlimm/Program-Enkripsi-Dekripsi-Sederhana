#include <stdio.h>
#include <string.h>
#include <ctype.h>

void bersihkanKunci(char *kunci) {
    for (int i = 0; kunci[i]; i++) {
        kunci[i] = toupper(kunci[i]);
        if (!isalpha(kunci[i])) kunci[i] = 'A';
    }
}

void enkripsi(char *teks, char *kunci) {
    int len_k = strlen(kunci);
    int j = 0;
    for (int i = 0; teks[i]; i++) {
        if (isalpha(teks[i])) {
            char base = isupper(teks[i]) ? 'A' : 'a';
            teks[i] = base + (teks[i] - base + (kunci[j % len_k] - 'A')) % 26;
            j++;
        }
    }
}

void dekripsi(char *teks, char *kunci) {
    int len_k = strlen(kunci);
    int j = 0;
    for (int i = 0; teks[i]; i++) {
        if (isalpha(teks[i])) {
            char base = isupper(teks[i]) ? 'A' : 'a';
            teks[i] = base + (teks[i] - base - (kunci[j % len_k] - 'A') + 26) % 26;
            j++;
        }
    }
}

int main() {
    char teks[500], kunci[100];
    int pilihan;

    printf("=== VIGENÈRE CIPHER ===\n");
    printf("1. Enkripsi\n2. Dekripsi\nPilih: ");
    scanf("%d", &pilihan);
    getchar();  // bersihkan newline

    printf("Masukkan teks     : ");
    fgets(teks, sizeof(teks), stdin);
    teks[strcspn(teks, "\n")] = 0;

    printf("Masukkan kunci    : ");
    fgets(kunci, sizeof(kunci), stdin);
    kunci[strcspn(kunci, "\n")] = 0;

    bersihkanKunci(kunci);

    if (pilihan == 1) {
        enkripsi(teks, kunci);
        printf("\nHasil enkripsi    : %s\n", teks);
    } else if (pilihan == 2) {
        dekripsi(teks, kunci);
        printf("\nHasil dekripsi    : %s\n", teks);
    } else {
        printf("Pilihan tidak valid.\n");
    }

    return 0;
}