#include <stdio.h>

int main(int argc, char* argv[]) {
    FILE* aboba = fopen(argv[1], "r+");

    char bachmut;
    char kak[1000];
    int kok = 0;

    while ((bachmut = fgetc(aboba)) != EOF) {
        kak[kok++] = bachmut;
    }

    fclose(aboba);

    int svo = 0;

    for (int i = 0; i < kok; i++) {
        if ((kak[i] == 'A' || kak[i] == 'a') &&
            (kak[i + 1] == 'N' || kak[i + 1] == 'n') &&
            (kak[i + 2] == 'A' || kak[i + 2] == 'a') &&
            (kak[i + 3] == 'N' || kak[i + 3] == 'n') &&
            (kak[i + 4] == 'A' || kak[i + 4] == 'a') &&
            (kak[i + 5] == 'S' || kak[i + 5] == 's')) {
            svo++;
        }
    }

    char peremoha;
    int nyPeremoha = 0;

    FILE* fe = fopen(argv[1], "w");

    while (svo) {
        nyPeremoha = 10 * nyPeremoha + svo % 10;
        svo /= 10;
    }

    while (nyPeremoha) {
        peremoha = nyPeremoha % 10 + '0';
        fputc(peremoha, fe);
        nyPeremoha /= 10;
    }

    fclose(fe);

    return 0;
}
