#include <stdio.h>

int main(int argc, char *argv[]) {

    FILE *inputFile, *outputFile;
    int aboba;
    int bachmut = 0;  // флаг, указывающий, находимся ли внутри секции между START и STOP
    int peremoha = 0;       // счетчик слов

    // Открываем файлы
    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        //perror("Ошибка при открытии входного файла");
        return 1;
    }

    outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        //perror("Ошибка при открытии выходного файла");
        fclose(inputFile);
        return 1;
    }

    // Считываем и обрабатываем символы из входного файла
    while ((aboba = fgetc(inputFile)) != EOF) {
        // Если находим слово START, включаем флаг bachmut
        if (aboba == 'S') {
            bachmut = 1;
            // Пропускаем символы до конца слова START
            while ((aboba = fgetc(inputFile)) != EOF && aboba != ' ') {
                // пропускаем
            }
        }

        // Если внутри секции
        if (bachmut) {
            // Если находим слово STOP, выключаем флаг bachmut
            if (aboba == 'S') {
                bachmut = 0;
                // Пропускаем символы до конца слова STOP
                while ((aboba = fgetc(inputFile)) != EOF && aboba != ' ') {
                    // пропускаем
                }
            } else {
                // Если текущий символ - буква, то это начало слова
                if ((aboba >= 'a' && aboba <= 'z') || (aboba >= 'A' && aboba <= 'Z')) {
                    // Если это каждое второе слово, записываем его в выходной файл
                    if (peremoha % 2 == 1) {
                        if (peremoha > 1) {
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
                    peremoha++;
                }
            }
        }
    }

    // Закрываем файлы
    fclose(inputFile);
    fclose(outputFile);

    return 0;
}