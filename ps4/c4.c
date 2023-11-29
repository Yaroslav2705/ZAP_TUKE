#include <stdio.h>
#include "c4.h"

void initialize_board(int rows, int cols, char board[rows][cols]) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            board[i][j] = '.';  // Initialize each cell with a space character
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
    if (board[0][col] != ' ') {
        return 0;  // Nemožno vložiť krúžok, stĺpec je plný
    }

    // Umiestnenie krúžka do prvého voľného riadku v stĺpci
    for (int i = rows - 1; i >= 0; --i) {
        if (board[i][col] == ' ') {
            board[i][col] = player_piece;
            return i;  // Vráti číslo riadku, kde bol umiestnený krúžok
        }
    }

    return 0;  // Ak sa krúžok nedá umiestniť, vráti 0
}

int is_board_full(int rows, int cols, const char board[rows][cols]){
    for(int q = 0; q < cols; q++){
        for(int z = 0; z < rows; z++){
            if(board[z][q] != '.'){
                return 1;
            }
        }
    }
    return 0;
}


int check_win(int rows, int cols, const char board[rows][cols], int row, int col, char player_piece) {
    // Проверка горизонтальной линии
    int count = 0;
    for (int c = 0; c < cols; ++c) {
        if (board[row][c] == player_piece) {
            count++;
            if (count == 4) {
                return 1;  // Победа
            }
        } else {
            count = 0;  // Обнуляем счетчик при обнаружении другого символа
        }
    }

    // Проверка вертикальной линии
    count = 0;
    for (int r = 0; r < rows; ++r) {
        if (board[r][col] == player_piece) {
            count++;
            if (count == 4) {
                return 1;  // Победа
            }
        } else {
            count = 0;  // Обнуляем счетчик при обнаружении другого символа
        }
    }

    // Проверка диагонали (лево-верх - право-низ)
    count = 0;
    for (int r = row, c = col; r < rows && c < cols; ++r, ++c) {
        if (board[r][c] == player_piece) {
            count++;
            if (count == 4) {
                return 1;  // Победа
            }
        } else {
            count = 0;  // Обнуляем счетчик при обнаружении другого символа
        }
    }

    // Проверка диагонали (лево-низ - право-верх)
    count = 0;
    for (int r = row, c = col; r >= 0 && c < cols; --r, ++c) {
        if (board[r][c] == player_piece) {
            count++;
            if (count == 4) {
                return 1;  // Победа
            }
        } else {
            count = 0;  // Обнуляем счетчик при обнаружении другого символа
        }
    }

    // Проверка диагонали (право-верх - лево-низ)
    count = 0;
    for (int r = row, c = col; r >= 0 && c >= 0; --r, --c) {
        if (board[r][c] == player_piece) {
            count++;
            if (count == 4) {
                return 1;  // Победа
            }
        } else {
            count = 0;  // Обнуляем счетчик при обнаружении другого символа
        }
    }

    // Проверка диагонали (право-низ - лево-верх)
    count = 0;
    for (int r = row, c = col; r < rows && c >= 0; ++r, --c) {
        if (board[r][c] == player_piece) {
            count++;
            if (count == 4) {
                return 1;  // Победа
            }
        } else {
            count = 0;  // Обнуляем счетчик при обнаружении другого символа
        }
    }

    return 0;  // Победы нет
}