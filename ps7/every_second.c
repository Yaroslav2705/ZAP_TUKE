#include <stdio.h>

int main() {
    FILE *inputFile = fopen("input.txt", "r");
    FILE *outputFile = fopen("output.txt", "w");

    if (inputFile == NULL || outputFile == NULL) {
        perror("Error opening files");
        return 1;
    }

    int aboba;
    int bachmut = 0;
    int svo = 0;

    while ((aboba = fgetc(inputFile)) != EOF) {
        if (aboba == ' ' || aboba == '\n' || aboba == '\t') {
            if (svo) {
                bachmut++;
                if (bachmut % 2 == 0) {
                    fputc(aboba, outputFile);
                }
            }
        } else {
            if (aboba == 'S') {
                aboba = fgetc(inputFile);
                if (aboba == 'T') {
                    aboba = fgetc(inputFile);
                    if (aboba == 'A') {
                        aboba = fgetc(inputFile);
                        if (aboba == 'R') {
                            aboba = fgetc(inputFile);
                            if (aboba == 'T') {
                                svo = 1;
                                bachmut = 0;
                            }
                        }
                    }
                }
            } else if (svo && aboba == 'S') {
                aboba = fgetc(inputFile);
                if (aboba == 'T') {
                    aboba = fgetc(inputFile);
                    if (aboba == 'O') {
                        aboba = fgetc(inputFile);
                        if (aboba == 'P') {
                            svo = 0;
                            break;
                        }
                    }
                }
            }
            fputc(aboba, outputFile);
        }
    }

    fclose(inputFile);
    fclose(outputFile);

    
    return 0;
}
