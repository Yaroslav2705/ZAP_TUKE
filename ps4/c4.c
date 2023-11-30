#include <stdio.h>
#include "c4.h"

void initialize_board(int rows, int cols, char board[rows][cols]) {
    for (int kak = 0; kak < rows; ++kak) {
        for (int kok = 0; kok < cols; ++kok) {
            board[kak][kok] = '.';  // Initialize each cell with a space character
        }
    }
}

int is_valid_move(int rows, int cols, const char board[rows][cols], int col) {

    --col;

    // Проверяем, что столбец находится в пределах игрового поля
    if (col < 0 || col >= cols) {
        return 0;
    }

    // Проверяем, что столбец не полностью заполнен
    if(board[0][col] != '.'){
        return 0;
    }

    return 1;

}

int drop_piece(int rows, int cols, char board[rows][cols], int col, char player_piece) {
    // Kontrola, či stĺpec nie je plný
    --col;
    if (board[0][col] != '.') {
        return 0;  // Nemožno vložiť krúžok, stĺpec je plný
    }

    // Umiestnenie krúžka do prvého voľného riadku v stĺpci
    for (int i = rows - 1; i >= 0; --i) {
        if (board[i][col] == '.') {
            board[i][col] = player_piece;
            return i;  // Vráti číslo riadku, kde bol umiestnený krúžok
        }
    }

    return 0;  // Ak sa krúžok nedá umiestniť, vráti 0
}

int is_board_full(int rows, int cols, const char board[rows][cols]){
    for(int waq = 0; waq < cols; waq++){
        for(int svo = 0; svo < rows; svo++){
            if(board[svo][waq] != '.'){
                return 1;
            }
        }
    }
    return 0;
}


int check_win(int rows, int cols, const char board[rows][cols], int row, int col, char player_piece) {
    // Проверка горизонтальной линии
    int cat = 0;
    for (int lol = 0; lol < cols; ++lol) {
        if (board[row][lol] == player_piece) {
            cat++;
            if (cat == 4) {
                return 1;  // Победа
            }
        } else {
            cat = 0;  // Обнуляем счетчик при обнаружении другого символа
        }
    }

    // Проверка вертикальной линии
    cat = 0;
    for (int sas = 0; sas < rows; ++sas) {
        if (board[sas][col] == player_piece) {
            cat++;
            if (cat == 4) {
                return 1;  // Победа
            }
        } else {
            cat = 0;  // Обнуляем счетчик при обнаружении другого символа
        }
    }

    // Проверка диагонали (лево-верх - право-низ)
    cat = 0;
    for (int sas = row, wsw = col; sas < rows && wsw < cols; ++sas, ++wsw) {
        if (board[sas][wsw] == player_piece) {
            cat++;
            if (cat == 4) {
                return 1;  // Победа
            }
        } else {
            cat = 0;  // Обнуляем счетчик при обнаружении другого символа
        }
    }

    // Проверка диагонали (лево-низ - право-верх)
    cat = 0;
    for (int wqw = row, sas = col; wqw >= 0 && sas < cols; --wqw, ++sas) {
        if (board[wqw][sas] == player_piece) {
            cat++;
            if (cat == 4) {
                return 1;  // Победа
            }
        } else {
            cat = 0;  // Обнуляем счетчик при обнаружении другого символа
        }
    }

    // Проверка диагонали (право-верх - лево-низ)
    cat = 0;
    for (int wqw = row, sas = col; wqw >= 0 && sas >= 0; --wqw, --sas) {
        if (board[wqw][sas] == player_piece) {
            cat++;
            if (cat == 4) {
                return 1;  // Победа
            }
        } else {
            cat = 0;  // Обнуляем счетчик при обнаружении другого символа
        }
    }

    // Проверка диагонали (право-низ - лево-верх)
    cat = 0;
    for (int wqw = row, sas = col; wqw < rows && sas >= 0; ++wqw, --sas) {
        if (board[wqw][sas] == player_piece) {
            cat++;
            if (cat == 4) {
                return 1;  // Победа
            }
        } else {
            cat = 0;  // Обнуляем счетчик при обнаружении другого символа
        }
    }

    return 0;  // Победы нет
}