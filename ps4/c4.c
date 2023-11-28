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
    // Проверяем, что столбец находится в пределах игрового поля
    if (col < 0 || col >= cols) {
        return 0;
    }

    // Проверяем, что столбец не полностью заполнен
    return board[0][col] == ' ';
}

int drop_piece(int rows, int cols, char board[rows][cols], int col, char player_piece) {
    // Проверяем, что ход допустим
    if (!is_valid_move(rows, cols, board, col)) {
        return 0;  // Ход недопустим
    }

    // Находим первую пустую ячейку в столбце и помещаем туда фишку игрока
    for (int i = rows - 1; i >= 0; --i) {
        if (board[i][col] == ' ') {
            board[i][col] = player_piece;
            return i + 1;  // Возвращаем номер строки, куда была помещена фишка (1-индексация)
        }
    }

    return 0;  // В случае, если столбец полностью заполнен (что не должно произойти при правильной проверке)
}