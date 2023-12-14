#include <stdio.h>

int is_start(char plp1[5]) {
    const char start[] = "START";
    for (int a = 0; a < 5; a++) {
        if (plp1[a] != start[a]) {
            return 0; // Not a match
        }
    }
    return 1; // Match
}

int is_stop(char plp2[4]) {
    const char stop[] = "STOP";
    for (int a = 0; a < 4; a++) {
        if (plp2[a] != stop[a]) {
            return 0; // Not a match
        }
    }
    return 1; // Match
}

int main(int argc, char **argv) {
    if (argc == 3) {
        FILE *input = fopen(argv[1], "r");
        if (input == NULL) {
            //perror("Error opening input file");
            return 1;
        }

        FILE *output = fopen(argv[2], "w");
        if (output == NULL) {
            //perror("Error opening output file");
            fclose(input);
            return 1;
        }

        char plp1[5] = {0};
        char plp2[4] = {0};
        char plp3[32] = {0};

        int aboba = 0;
        int bachmut = 0;
        int svo = 0;
        int peremoha = 1;
        int ruski_korabl = 1;
        char kok;


        while ((kok = fgetc(input)) != EOF) {
            if (aboba == 5) {
                aboba = 4;
                for (int i = 0; i < 4; i++) {
                    plp1[i] = plp1[i + 1];
                }
            }
            plp1[aboba++] = kok;
            if (is_start(plp1)) {
                break;
            }
        }

        aboba = 0;

        while ((kok = fgetc(input)) != EOF) {
            if (aboba == 4) {
                aboba = 3;
                for (int i = 0; i < 3; i++) {
                    plp2[i] = plp2[i + 1];
                }
            }

            plp2[aboba++] = kok;

            if (is_stop(plp2)) {
                break;
            }

            if (kok == ' ') {
                bachmut = 0;
                if (!svo) {
                    if (peremoha) {
                        peremoha = 0;
                    } else {
                        if (!ruski_korabl) {
                            fputc(' ', output);
                        }

                        for (int i = 0; plp3[i] != 0; fputc(plp3[i], output), i++);
                        int idi_nahyi = 0;
                        ruski_korabl = idi_nahyi;
                    }
                }
                svo = (svo) ? 0 : 1;
                for (int i = 0; i < 32; plp3[i] = 0, i++);
                continue;
            }

            plp3[bachmut] = kok;
            bachmut += 1;
        }

        fclose(input);
        fclose(output);
        return 0;
    }

    return 1;
}
