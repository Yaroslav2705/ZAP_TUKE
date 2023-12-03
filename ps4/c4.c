#include <stdio.h>
#include <ncurses.h>
#include "c4.h"

// Function to get the color pair based on the symbol
short get_colr(char symbol) {
    switch (symbol) {
        case 'X':
            return 1;
        case 'O':
            return 2;
        //case '#':
          //  return 3;
        default:
            return 0;
    }
}

// Function to initialize colors for the game
void initializ_colors() {
    start_color();
    init_pair(1, COLOR_BLUE, COLOR_WHITE);
    init_pair(2, COLOR_RED, COLOR_WHITE);
    init_pair(3, COLOR_GREEN, COLOR_BLACK);
}

// Function to initialize the game board with empty cells
void initialize_board(int rows, int cols, char board[rows][cols]) {
    for (int kak = 0; kak < rows; ++kak) {
        for (int kok = 0; kok < cols; ++kok) {
            board[kak][kok] = '.';  // Initialize each cell with a space character
        }
    }
}

// Function to print the game board
void print_board(int rows, int cols, const char board[rows][cols]) {
    // Print the rows
    clear();
    initializ_colors();
    

    start_color();
    init_pair(4, COLOR_BLACK, COLOR_WHITE);

    attron(COLOR_PAIR(4));
    for (int i = 0; i < rows; ++i) {
        printw(" |");
        for (int j = 0; j < cols; ++j) {
            short color_pair = get_colr(board[i][j]);
            attron(COLOR_PAIR(color_pair));
            printw(" %c ", board[i][j]);
            attroff(COLOR_PAIR(color_pair));
            attron(COLOR_PAIR(4));
            printw("|", board[i][j]);
        }
        printw("\n");
    }

    printw("  ");
    for (int i = 0; i < rows; ++i) {
        printw("----");
    }
    printw("\n");

    // Print the bottom border and numbering
    printw("  ");
    for (int j = 1; j <= cols; ++j) {
        printw(" %d  ", j);
    }
    printw("\n");
    attroff(COLOR_PAIR(4));
    refresh();
}

// Function to check if a move is valid
int is_valid_move(int rows, int cols, const char board[rows][cols], int col) {
    --col;

    // Check if the column is within the bounds of the game board
    if (col < 0 || col >= cols) {
        return 0;
    }

    // Check if the column is not completely filled
    if(board[0][col] != '.'){
        return 0;
    }

    return 1;
}

// Function to drop a game piece into the specified column
int drop_piece(int rows, int cols, char board[rows][cols], int col, char player_piece) {
    // Check if the column is full
    --col;
    if (board[0][col] != '.') {
        return 0;  // Cannot place a piece, the column is full
    }

    // Place the piece in the first available row in the column
    for (int i = rows - 1; i >= 0; --i) {
        if (board[i][col] == '.') {
            board[i][col] = player_piece;
            return i;  // Return the row where the piece was placed
        }
    }

    return 0;  // If the piece cannot be placed, return 0
}

// Function to check if a player has won
int check_win(int rows, int cols, const char board[rows][cols], int row, int col, char player_piece) {
    // Check for a horizontal line
    int cat = 0;
    for (int lol = 0; lol < cols; ++lol) {
        if (board[row][lol] == player_piece) {
            cat++;
            if (cat == 4) {
                return 1;  // Win
            }
        } else {
            cat = 0;  // Reset the counter when a different symbol is encountered
        }
    }

    // Check for a vertical line
    cat = 0;
    for (int sas = 0; sas < rows; ++sas) {
        if (board[sas][col] == player_piece) {
            cat++;
            if (cat == 4) {
                return 1;  // Win
            }
        } else {
            cat = 0;  // Reset the counter when a different symbol is encountered
        }
    }

    // Check for a diagonal (left-up - right-down)
    cat = 0;
    for (int sas = row, wsw = col; sas < rows && wsw < cols; ++sas, ++wsw) {
        if (board[sas][wsw] == player_piece) {
            cat++;
            if (cat == 4) {
                return 1;  // Win
            }
        } else {
            cat = 0;  // Reset the counter when a different symbol is encountered
        }
    }

    // Check for a diagonal (left-down - right-up)
    cat = 0;
    for (int wqw = row, sas = col; wqw >= 0 && sas < cols; --wqw, ++sas) {
        if (board[wqw][sas] == player_piece) {
            cat++;
            if (cat == 4) {
                return 1;  // Win
            }
        } else {
            cat = 0;  // Reset the counter when a different symbol is encountered
        }
    }

    // Check for a diagonal (right-up - left-down)
    cat = 0;
    for (int wqw = row, sas = col; wqw >= 0 && sas >= 0; --wqw, --sas) {
        if (board[wqw][sas] == player_piece) {
            cat++;
            if (cat == 4) {
                return 1;  // Win
            }
        } else {
            cat = 0;  // Reset the counter when a different symbol is encountered
        }
    }

    // Check for a diagonal (right-down - left-up)
    cat = 0;
    for (int wqw = row, sas = col; wqw < rows && sas >= 0; ++wqw, --sas) {
        if (board[wqw][sas] == player_piece) {
            cat++;
            if (cat == 4) {
                return 1;  // Win
            }
        } else {
            cat = 0;  // Reset the counter when a different symbol is encountered
        }
    }

    return 0;  // No win
}

// Function to check if the game board is full
int is_board_full(int rows, int cols, const char board[rows][cols]){
    for(int waq = 0; waq < cols; waq++){
        for(int svo = 0; svo < rows; svo++){
            if(board[svo][waq] == '.'){
                return 0;
            }
        }
    }
    return 1;
}

// Main Connect 4 game function
void c4() {
    const int rows = 5;
    const int cols = 5;
    char board[rows][cols];
    int player_turn = 1; // Player 1 starts

    initscr();  // Initialize the ncurses library
    raw();      // Disable line buffering
    keypad(stdscr, TRUE);  // Enable special keys

    initialize_board(rows, cols, board);

    while (1) {
        print_board(rows, cols, board);

        int col;
        do {
            printw("Player %d, enter a column (1-%d): ", player_turn, cols);
            refresh();  // Refresh the screen
            scanw("%d", &col);
            clear();
            print_board(rows, cols, board);
        } while (!is_valid_move(rows, cols, board, col));

        int row = drop_piece(rows, cols, board, col, (player_turn == 1) ? 'X' : 'O');

        if (check_win(rows, cols, board, row, col - 1, (player_turn == 1) ? 'X' : 'O')) {
            print_board(rows, cols, board);
            attron(COLOR_PAIR(3) | A_BOLD);
            printw("Player %d wins!\n", player_turn);
            attroff(COLOR_PAIR(3) | A_BOLD);
            refresh();  // Refresh the screen
            break;
        }

        if (is_board_full(rows, cols, board)) {
            print_board(rows, cols, board);
            printw("The game is a draw!\n");
            refresh();  // Refresh the screen
            break;
        }

        // Switch to the other player's turn
        player_turn = (player_turn == 1) ? 2 : 1;
    }

    getch();  // Wait for user input before exiting
    endwin();  // End the ncurses session
}
