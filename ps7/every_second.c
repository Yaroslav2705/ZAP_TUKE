#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input file> <output file>\n", argv[0]);
        return 1;
    }

    FILE *inputFile, *outputFile;
    int aboba;             // переменная для символа
    int bachmut = 0;       // флаг, указывающий, находимся ли внутри секции между START и STOP
    int svo = 0;           // счетчик слов

    // Открываем файлы
    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        perror("Error opening input file");
        return 1;
    }

    outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        perror("Error opening output file");
        return 1;
    }

    // Считываем и обрабатываем символы из входного файла
    while ((aboba = fgetc(inputFile)) != EOF) {
        // Если находим слово START, включаем флаг bachmut
        if (aboba == 'S') {
            // Проверяем, следует ли за 'S' слово "TART" и не является ли 'S' частью другого слова
            int isStart = 1;
            for (int i = 1; i < 4; i++) {
                int nextCh = fgetc(inputFile);
                if (nextCh != 'T' || (i == 3 && (nextCh == ' ' || nextCh == '\n'))) {
                    isStart = 0;
                    break;
                }
            }

            if (isStart) {
                bachmut = 1;
                // Пропускаем символы до конца слова START
                while ((aboba = fgetc(inputFile)) != EOF && aboba != ' ') {
                    // пропускаем
                }
            } else {
                // Это было не слово START, возвращаем символы обратно в поток
                fseek(inputFile, -4, SEEK_CUR);
            }
        }

        // Если внутри секции
        if (bachmut) {
            // Если находим слово STOP, выключаем флаг bachmut
            if (aboba == 'S') {
                // Проверяем, следует ли за 'S' слово "TOP" и не является ли 'S' частью другого слова
                int isStop = 1;
                for (int i = 1; i < 3; i++) {
                    int nextCh = fgetc(inputFile);
                    if (nextCh != 'T' || (i == 2 && (nextCh == ' ' || nextCh == '\n'))) {
                        isStop = 0;
                        break;
                    }
                }

                if (isStop) {
                    bachmut = 0;
                    // Пропускаем символы до конца слова STOP
                    while ((aboba = fgetc(inputFile)) != EOF && aboba != ' ') {
                        // пропускаем
                    }
                } else {
                    // Это было не слово STOP, возвращаем символы обратно в поток
                    fseek(inputFile, -3, SEEK_CUR);
                }
            } else {
                // Если текущий символ - буква, то это начало слова
                if ((aboba >= 'a' && aboba <= 'z') || (aboba >= 'A' && aboba <= 'Z')) {
                    // Если это каждое второе слово, записываем его в выходной файл
                    if (svo % 2 == 1) {
                        if (svo > 1) {
                            fputc(' ', outputFile);  // добавляем пробел между словами, кроме первого слова
                        }
                        fputc(aboba, outputFile);
                        while ((aboba = fgetc(inputFile)) != EOF && (aboba == ' ' || aboba == '\n')) {
                            // пропускаем дополнительные пробелы и символы новой строки
                        }
                        while (aboba != EOF && aboba != ' ' && aboba != '\n') {
                            // записываем оставшиеся символы слова
                            fputc(aboba, outputFile);
                            aboba = fgetc(inputFile);
                        }
                    } else {
                        // Пропускаем слово
                        while ((aboba = fgetc(inputFile)) != EOF && aboba != ' ' && aboba != '\n') {
                            // пропускаем
                        }
                    }
                    svo++;
                }
            }
        }
    }

    // Закрываем файлы
    fclose(inputFile);
    fclose(outputFile);

    return 0;
}
