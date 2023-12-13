#include <stdio.h>

int main() {
    FILE *inputFile = fopen("input.txt", "r");
    FILE *outputFile = fopen("output.txt", "w");

    if (inputFile == NULL || outputFile == NULL) {
        printf("Error opening files.\n");
        return 1;
    }

    int aboba;
    int bachmut = 0;
    int svo = 0;
    int skip = 1;  // Изначально пропускаем запись

    while ((aboba = fgetc(inputFile)) != EOF) {
        if (svo) {
            if (aboba == 'S') {
                aboba = fgetc(inputFile);
                if (aboba == 'T') {
                    aboba = fgetc(inputFile);
                    if (aboba == 'O') {
                        aboba = fgetc(inputFile);
                        if (aboba == 'P') {
                            svo = 0;
                            bachmut = 0;
                            skip = 1;
                        } else {
                            fputc(aboba, outputFile);
                        }
                    } else {
                        fputc(aboba, outputFile);
                    }
                } else {
                    fputc(aboba, outputFile);
                }
            } else {
                fputc(aboba, outputFile);
            }
        } else if (aboba == 'S') {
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
                            skip = 0;  // Начинаем запись после START
                            continue;  // Пропускаем пробелы после START
                        }
                    }
                }
            }
        } else if (aboba == ' ' || aboba == '\n' || aboba == '\t') {
            if (skip) {
                continue;  // Пропускаем пробелы перед START и после STOP
            }

            if (bachmut % 2 == 1) {
                fputc(' ', outputFile);
            }
            bachmut++;
        } else if (aboba == ',' || aboba == '.') {
            // Пропускаем знаки препинания
        } else {
            if (!skip) {
                fputc(aboba, outputFile);
            }
            bachmut++;
        }
    }

    fclose(inputFile);
    fclose(outputFile);

    printf("Operation completed successfully.\n");
    return 0;
}