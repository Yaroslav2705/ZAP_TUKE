#include <stdio.h>

int main(int argc, char* argv[]) {
    FILE* aboba = fopen(argv[1], "r+");

    if (aboba == NULL) {
        //perror("Ошибка при открытии файла");
        return 1;
    }

    char bachmut;
    char kak[1000];
    int kok = 0;

    while ((bachmut = fgetc(aboba)) != EOF) {
        kak[kok++] = bachmut;
    }

    fclose(aboba);

    int svo = 0;
    int peremoha = 0;

    for (int i = 0; i < kok; i++) {
        if ((kak[i] == 'A' || kak[i] == 'a') &&
            (kak[i + 1] == 'N' || kak[i + 1] == 'n') &&
            (kak[i + 2] == 'A' || kak[i + 2] == 'a') &&
            (kak[i + 3] == 'N' || kak[i + 3] == 'n') &&
            (kak[i + 4] == 'A' || kak[i + 4] == 'a') &&
            (kak[i + 5] == 'S' || kak[i + 5] == 's')) {
            svo++;
            if (svo == 10) {
                peremoha++;
                svo = 0;
            }
        }
    }

    FILE* iop = fopen(argv[1], "w");

    if (svo > 0) {
        while (svo > 0) {
            if(peremoha > 0){
                char hnh = '0' + peremoha % 10;
                fputc(hnh, iop);
                peremoha /= 10;
            }
            char nhn = '0' + svo % 10;
            fputc(nhn, iop);
            svo /= 10;
        }
    } else {
        fputc('0', iop);
    }

    fclose(iop);

    return 0;
}
