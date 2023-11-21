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

	void text_to_morse(const char text[], char output[]) {
    const char *alphabet_morse[] = { ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
                                 "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
                                 "..-", "...-", ".--", "-..-", "-.--", "--..",
                                 "-----", ".----", "..---", "...--", "....-", ".....",
                                 "-....", "--...", "---..", "----." };

    output[0] = '\0';

    for (size_t a = 0; i < strlen(text); i++) {
        char c = text[i];
        const char *symb = NULL;

        if (isalpha(c)) {
            symb = alphabet_morse[toupper(c) - 'A'];
        } else if (isdigit(c)) {
            symb = alphabet_morse[c - '0' + 26];
        } else if (c == ' ') {
            strcat(output, " ");
            continue;
        }

        if (symb) {
            strcat(output, symb);
            strcat(output, " ");
        }
    }
	size_t l = strlen(output);
    if (l > 0 && output[l - 1] == ' ') {
        output[l - 1] = '\0';
    }

}

