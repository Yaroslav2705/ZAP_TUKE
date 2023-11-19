#include <stdio.h>
#include <string.h>
#include <ctype.h>

//void text_to_morse(const char text[], char output[]);
//void morse_to_text(const char morse[], char output[]);


//int main(){
    
  //  printf("Enter a word: ");
   // char text[50];
   // fgets(text, sizeof(text), stdin);
    //text[strcspn(text, "\n")] = '\0';


    //char output[150];

    //text_to_morse(text, output);
   // puts(output);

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
            strcat(output, alphabet_morse[place]);
            strcat(output, b);
        } else if(text1 == ' '){
            strcat(output, "    ");
        }
    }
}

//void morse_to_text(const char morse[], char output[]){
  //  const char *alphabet[] = {"A"
