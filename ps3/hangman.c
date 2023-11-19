#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include "hangman.h"
#include <string.h>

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
