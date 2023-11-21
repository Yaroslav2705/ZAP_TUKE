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
    const char *alphabet_morse[] = {".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
                                    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
                                    "..-", "...-", ".--", "-..-", "-.--", "--.."};

    int a = 0;
    int b = 0;

    while (morse[b] != '\0') {
        if (morse[b] == ' ') {
            output[a++] = ' ';
            b++; // пропускаем пробел в строке Morse
        } else {
            for (int i = 0; i < 26; i++) {
                if (strcmp(alphabet_morse[i], morse + b) == 0) {
                    output[a++] = 'a' + i; // используем строчные буквы
                    b += strlen(alphabet_morse[i]);
                    break;
                }
            }
        }
    }

    output[a] = '\0';
}

int is_morse_code_valid(const char morse[]) {
    int a(char b) {
    return (b == '.' || b == '-');
}
    while (*morse != '\0') {
        if (*morse == ' ' || *morse == '\0') {
            ++morse; 
        } else if (!a(*morse)) {
            return 0; 
        }

        while (*morse != ' ' && *morse != '\0' && a(*morse)) {
            ++morse;
        }
    }

    return 1; 
}
