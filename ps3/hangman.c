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
    printf("Welcome to the game, Hangman!\n");
    int word_length = strlen(secret);
    printf("I am thinking of a word that is %d letters long.\n", word_length);

    int max_attempts = 8;
    int attempts_left = max_attempts;

    char letters_guessed[27] = "";
    char guessed_word[word_length + 1];  // Add one for null terminator
    char available_letters[27];

    get_available_letters(letters_guessed, available_letters);

    while (attempts_left > 0) {
        printf("-------------\n");
        printf("You have %d guesses left.\n", attempts_left);
        printf("Available letters: %s\n", available_letters);

        char guess[2];
        printf("Please guess a letter: ");
        scanf("%s", guess);

        if (strlen(guess) == 1 && isalpha(guess[0])) {
            guess[0] = tolower(guess[0]);

            if (strchr(letters_guessed, guess[0]) != NULL) {
                printf("Oops! You've already guessed that letter: %s\n", guessed_word);
            } else {
                strcat(letters_guessed, guess);

                if (is_word_guessed(secret, letters_guessed)) {
                    get_guessed_word(secret, letters_guessed, guessed_word);
                    printf("Good guess: %s\n", guessed_word);
                    printf("Congratulations, you won!\n");
                    return;
                } else if (strchr(secret, guess[0]) != NULL) {
                    printf("Good guess: ");
                    get_guessed_word(secret, letters_guessed, guessed_word);
                    printf("%s\n", guessed_word);
                } else {
                    printf("Oops! That letter is not in my word: ");
                    attempts_left--;
                    get_guessed_word(secret, letters_guessed, guessed_word);
                    printf("%s\n", guessed_word);
                }

                get_available_letters(letters_guessed, available_letters);
            }
        } else if (strlen(guess) == word_length && isalpha(guess[0])) {
            if (strcmp(secret, guess) == 0) {
                printf("Congratulations, you won!\n");
                return;
            } else {
                printf("Sorry, bad guess. The word was %s.\n", secret);
                return;
            }
        } else {
            printf("Oops! '%s' is not a valid letter: %s\n", guess, guessed_word);
        }
    }

    printf("Sorry, you ran out of guesses. The word was %s.\n", secret);
}