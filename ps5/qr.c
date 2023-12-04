#include <stdio.h>
#include <stdbool.h>
#include <string.h>

void encode_char(const char character, bool bits[8]) {
    for (int i = 7; i >= 0; --i) {
        bits[i] = (character >> (7 - i)) & 1;
    }
}

char decode_byte(const bool bits[8]) {
    char itog = 0;
    for (int i = 0; i < 8; ++i) {
        itog = (itog << 1) | bits[i];
    }
    return itog;
}

void encode_string(const char string[], bool bytes[strlen(string) + 1][8]) {
    for (int i = 0; i < strlen(string); ++i) {
        for (int j = 7; j >= 0; --j) {
            bytes[i][j] = (string[i] >> j) & 1;
        }
    }

    // Закодируем символ окончания строки '\0'
    for (int j = 7; j >= 0; --j) {
        bytes[strlen(string)][j] = ('\0' >> j) & 1;
    }
}

void decode_bytes(const int rows, bool bytes[rows][8], char string[rows]) {
    for (int i = 0; i < rows; ++i) {
        char prosto = 0;
        for (int j = 0; j < 8; ++j) {
            prosto = (prosto << 1) | bytes[i][j];
        }
        string[i] = prosto;
    }
}

void bytes_to_blocks(const int cols, const int offset, bool blocks[offset * 8][cols], const int rows, bool bytes[rows][8]) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < 8; ++j) {
            int ryad = (i / cols) * 8 + j;
            int colonka = i % cols;
            blocks[ryad][colonka] = bytes[i][j];
        }
    }
}


void blocks_to_bytes(const int cols, const int offset, bool blocks[offset * 8][cols], const int rows, bool bytes[rows][8]) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < 8; ++j) {
            int ryadok = (i / 8) * offset + j;
            int colonka = i % offset;
            bytes[i][j] = blocks[ryadok][colonka];
        }
    }
}

int main(){

    return 0;
}