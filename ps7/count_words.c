#include <stdio.h>

int main(int argc, char* argv[]) {
    FILE* aboba = fopen(argv[1], "r+");

    char bachmut = fgetc(aboba);
    char kak[1000];
    int svo = 0;

    while (bachmut != EOF) {
        kak[svo] = bachmut;
        svo++;
        bachmut = fgetc(aboba);
    }

    fclose(aboba);

    int peremoha = 0;

    for (int i = 0; i < svo; i++) {
        if ((kak[i] == 'A' || kak[i] == 'a') &&
            (kak[i + 1] == 'N' || kak[i + 1] == 'n') &&
            (kak[i + 2] == 'A' || kak[i + 2] == 'a') &&
            (kak[i + 3] == 'N' || kak[i + 3] == 'n') &&
            (kak[i + 4] == 'A' || kak[i + 4] == 'a') &&
            (kak[i + 5] == 'S' || kak[i + 5] == 's')) {
            peremoha++;
        }
    }

    char kok;
    int nyPeremoha = 0;

    FILE* iop = fopen(argv[1], "w");

    if (peremoha != 10) {
        while (peremoha) {
            nyPeremoha = 10 * nyPeremoha + peremoha % 10;
            peremoha /= 10;
        }
    }

    if (nyPeremoha < 10) {
        kok = '0' + nyPeremoha;
        fputc(kok, iop);
    } else if (peremoha > 10) {
        while (nyPeremoha) {
            kok = nyPeremoha % 10 + '0';
            fputc(kok, iop);
            nyPeremoha /= 10;
        }
    } else if(peremoha == 10){
        fputc('1', iop);
        fputc('0', iop);
    }

    fclose(iop);

    return 0;
}
