#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include "hangman.h"
#include <string.h>
#include <ctype.h>
#include <time.h>

//int is_word_guessed(const char secret[], const char letters_guessed[]);
//void get_guessed_word(const char secret[], const char letters_guessed[], char guessed_word[]);

int get_word(char secret[]){
    // check if file exists first and is readable
    FILE *fp = fopen(WORDLIST_FILENAME, "rb");
    if( fp == NULL ){
        fprintf(stderr, "No such file or directory: %s\n", WORDLIST_FILENAME);
        return 1;
    }

    // get the filesize first
    struct stat st;
    stat(WORDLIST_FILENAME, &st);
    long int size = st.st_size;

    do{
        // generate random number between 0 and filesize
        long int random = (rand() % size) + 1;
        // seek to the random position of file
        fseek(fp, random, SEEK_SET);
        // get next word in row ;)
        int result = fscanf(fp, "%*s %20s", secret);
        if( result != EOF )
            break;
    }while(1);

    fclose(fp);

    return 0;
}

int is_word_guessed(const char secret[], const char letters_guessed[]){
        int a;
        int sec = strlen(secret);
        for (a = 0; a < sec; a++){
            int c = 0;
            int b;
            int let = strlen(letters_guessed);
            for (b = 0; b < let; b++){
                if(letters_guessed[b] == secret[a]){
                    c = 1;
                    break;
                }
            }
            if(!c){
                return 0;
            }
        }

        return 1;
}

void get_guessed_word(const char secret[], const char letters_guessed[], char guessed_word[]){
    int a;
    int sec = strlen(secret);
    for(a = 0; a < sec; a++){
        int c = 0;
        int b;
        int let = strlen(letters_guessed);
        for(b = 0; b < let; b++){
            if(letters_guessed[b] == secret[a]){
                c = 1;
                break;
            }
        }
        if(c){
            guessed_word[a] = secret[a];
        } else {
            guessed_word[a] = '_';
        }
    }
    guessed_word[strlen(secret)] = '\0';}

void get_available_letters(const char letters_guessed[], char available_letters[]) {
    int a_size = 26;
    for (int i = 0; i < a_size; i++) {
        available_letters[i] = 'a' + i;
    }
    available_letters[a_size] = '\0'; 

    int a = strlen(letters_guessed);
    int i;
    for (i = 0; i < a; ++i) {
        int j;
        for (j = 0; j < a_size; ++j) {
            if (letters_guessed[i] == available_letters[j]) {
                int k;
                for (k = j; k < a_size; ++k) {
                    available_letters[k] = available_letters[k + 1];
                }
                --a_size; 
                --j; 
                }}}}

void hangman(const char secret[]) {
    int polodyak_g = 8;  // Fixed number of guesses
    char polodyak_c[26] = {'\0'};
    char polodyak_w[21]; // Assuming the maximum word length is 20

    printf("Welcome to the game, Hangman!\n");
    printf("I am thinking of a word that is %lu letters long.\n", strlen(secret));
    printf("-------------\n");

    while (polodyak_g > 0) {
        printf("You have %d guesses left.\n", polodyak_g);

        // Display available letters
        char polodyak_l[27];
        get_available_letters(polodyak_c, polodyak_l);
        printf("Available letters: %s\n", polodyak_l);

        // Prompt user for a guess
        char polodyak[3]; // Assuming the user will enter a single letter or the entire word
        printf("Please guess a letter: ");
        scanf("%2s", polodyak);  // Limit input to 2 characters (1 letter + null terminator)

        // Check if the input is a single letter or the entire word
        if (strlen(polodyak) == 1 && isalpha(polodyak[0])) {
            char letter = tolower(polodyak[0]);

            // Check if the letter has already been guessed
            if (strchr(polodyak_c, letter) != NULL) {
                printf("Oops! You've already guessed that letter: %s\n", polodyak_w);
                continue;
            }

            // Update the guessed word
            polodyak_c[strlen(polodyak_c)] = letter;
            get_guessed_word(secret, polodyak_c, polodyak_w);

            // Check if the letter is in the secret word
            if (is_word_guessed(secret, polodyak_c)) {
                printf("Congratulations, you won!\n");
                return;
            } else {
                printf("Good guess: %s\n", polodyak_w);
            }
        } else if (strlen(polodyak) == strlen(secret) && isalpha(polodyak[0])) {
            // Check if the entire word is guessed
            if (strcmp(polodyak, secret) == 0) {
                printf("Congratulations, you won!\n");
                return;
            } else {
                printf("Sorry, bad guess. The word was %s.\n", secret);
                return;
            }
        } else {
            printf("Oops! '%s' is not a valid letter: %s\n", polodyak, polodyak_w);
            continue;  // Skip the rest of the loop if an invalid character is entered
        }

        // Decrement the number of guesses only if the guessed letter is incorrect
        if (!is_word_guessed(secret, polodyak_c)) {
            polodyak_g--;
        }
    }

    printf("Sorry, you ran out of guesses. The word was %s.\n", secret);
}