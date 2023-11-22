#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "morse.h"

//void text_to_morse(const char text[], char output[]);

//int main(){

//  printf("Enter a word: ");
//char text[50];
//fgets(text, sizeof(text), stdin);
//text[strcspn(text, "\n")] = '\0';


//char output[150];

//text_to_morse(text, output);
//puts(output);

//return 0;
//}

void text_to_morse(const char text[], char output[]){
    const char *alphabet_morse[] = {".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
                                    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
                                    "..-", "...-", ".--", "-..-", "-.--", "--.."};

    const char b[] = " ";

    output[0] = '\0';

    int dlina = strlen(text);

    for(int i = 0; i < dlina; i++){
        char text1 = toupper(text[i]);

        if('A' <= text1 && text1 <= 'Z'){
            int place = text1 - 'A';
            if(i > 0){
                strcat(output, b);
            }
            strcat(output, alphabet_morse[place]);
        } else if(text1 == ' '){
            strcat(output, "    ");
        }
    }
}

void morse_to_text(const char morse[], char output[]) {
    const char *plotkin[] = {".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.."};
    const char *polp[] = {"-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----."};

    char plotkinc[strlen(morse) + 1];
    strcpy(plotkinc, morse);

    const char *plotkinr = " ";
    char *plotkint = strtok(plotkinc, plotkinr);
    int plotkinx = 0;

    do{
        for (int kak = 0; kak < 26; kak++) {
            if (strcmp(plotkint, plotkin[kak]) == 0) {
                output[plotkinx++] = 'A' + kak;
                break;
            }
        }

        for(int plp = 0; plp < 10; plp++){
            if(strcmp(plotkint, polp[plp]) == 0){
                output[plotkinx++] = '0' + plp;
                break;
            }
        }

        plotkint = strtok(NULL, plotkinr);
    } while (plotkint != NULL);

    output[plotkinx] = '\0';

}

int is_morse_code_valid(const char morse[]) {

    int is_valid_morse_char(char morseChar) {
        return (morseChar == '.' || morseChar == '-' || morseChar == ' ');
    }

    const char *morseSet[] = {".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
                              "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
                              "..-", "...-", ".--", "-..-", "-.--", "--.."};

    const char *digitMorseSet[] = {"-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----."};

    // Копируем входную строку во временный буфер
    char morseCopy[strlen(morse) + 1];
    strcpy(morseCopy, morse);

    size_t length = strlen(morseCopy);

    for (size_t i = 0; i < length; ++i) {
        if (!is_valid_morse_char(morseCopy[i])) {
            // Если найден невалидный символ, возвращаем 0
            return 0;
        }
    }

    // Разбиваем код Морзе на слова
    const char *delimiter = " ";
    char *token = strtok(morseCopy, delimiter);

    while (token != NULL) {
        int validWord = 0;

        // Проверяем буквы
        for (int index = 0; index < 26; index++) {
            if (strcmp(token, morseSet[index]) == 0) {
                validWord = 1;
                break;
            }
        }

        // Проверяем цифры
        for (int digit = 0; digit < 10; digit++) {
            if (strcmp(token, digitMorseSet[digit]) == 0) {
                validWord = 1;
                break;
            }
        }

        // Если хотя бы одно слово невалидное, возвращаем 0
        if (!validWord) {
            return 0;
        }

        token = strtok(NULL, delimiter);
    }

    return 1;
}
