#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include "ballsortpuzzle.h"

// Function to get the color pair based on the symbol
short get_color(char symbol) {
    switch (symbol) {
        case '!':
            return 1;
        case '"':
            return 2;
        case '#':
            return 3;
        default:
            return 0;
    }
}

// Function to initialize colors for the game
void initialize_colors() {
    start_color();
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_BLUE, COLOR_BLACK);
}

// Function to display the game field
void game_field(const int rows, const int columns, char field[rows][columns]) {
    clear();
    initialize_colors();

    for (int kak = 0; kak < rows; ++kak) {
        // Display the row
        mvprintw(1 + kak, 0, "%2d|", kak + 1);
        for (int kok = 0; kok < columns; ++kok) {
            char symbol = field[kak][kok];

            // Check for an empty space
            if (symbol != ' ') {
                short color = get_color(symbol);

                // Enable symbol color and bold attribute
                attron(COLOR_PAIR(color) | A_BOLD);

                // Display the colored square
                mvprintw(1 + kak, 4 + 4 * kok, "¦");

                // Turn off symbol color and bold attribute
                attroff(COLOR_PAIR(color) | A_BOLD);
            } else {
                // If the space is empty, display a space and the separator symbol
                mvprintw(1 + kak, 4 + 4 * kok, " ");
            }

            mvprintw(1 + kak, 6 + 4 * kok, "|");
        }

        printw("\n");
    }

    // Display the remaining part of the field
    printw("   --- ---");
    for (int q = 0; q + 2 < columns; q++) {
        printw(" ---");
    }
    printw("\n");

    printw("   ");
    for (int j = 1; j <= columns; ++j) {
        printw(" %d  ", j);
    }
    printw("\n");

    refresh();
}

// Function to generate the initial game field
void generator(const int rows, const int columns, char field[rows][columns]) {
    srand(time(NULL));

    // Check for the case when rows or columns <= 2
    if (rows <= 2 || columns <= 2) {
        return;
    }

    // Choose two columns for the empty spaces
    int empty1 = rand() % columns;
    int empty2;
    do {
        empty2 = rand() % columns;
    } while (empty2 == empty1);

    // Determine the number of symbol types
    int num_symbols = columns - 2;

    // Generate symbols for each type
    char symbols[num_symbols];
    for (int kak = 0; kak < num_symbols; kak++) {
        symbols[kak] = '!' + kak; // Start with the symbol '!' and increase the ASCII code as the index increases
    }

    // Shuffle the array of symbols to get a random order
    for (int kak = num_symbols - 1; kak > 0; --kak) {
        int kok = rand() % (kak + 1);
        char temp = symbols[kak];
        symbols[kak] = symbols[kok];
        symbols[kok] = temp;
    }

    // Set symbols for the remaining columns
    int typeIndex = 0;
    for (int pol = 0; pol < columns; pol++) {
        // Check if the column is one of the empty ones
        if (pol == empty1 || pol == empty2) {
            // If it's an empty column, set all rows to spaces
            for (int bulya = 0; bulya < rows; bulya++) {
                field[bulya][pol] = ' ';
            }
        } else {
            // If it's not an empty column, set symbols for each row
            for (int bulya = 0; bulya < rows; bulya++) {
                field[bulya][pol] = symbols[typeIndex];
                typeIndex = (typeIndex + 1) % num_symbols;
            }
        }
    }
}

// Function to check if the game is won
bool check(const int rows, const int columns, char field[rows][columns]) {
    for (int pol = 0; pol < columns; ++pol) {
        for (int bulya = 1; bulya < rows; ++bulya) {
            if (field[bulya][pol] != field[0][pol]) {
                return false;  // Found a mismatched pair of symbols
            }
        }
    }
    return true;  // All symbols in each column are the same
}

// Function to handle the movement down in the game
void down_possible(const int rows, const int columns, char field[rows][columns], int x, int y) {
    // Step 1: Check array bounds
    if (x < 1 || x > columns || y < 1 || y > columns) {
        attron(COLOR_PAIR(1) | A_BOLD); // Red color, bold text
        mvprintw(13, 0, "MUST BE SAME");
        attroff(COLOR_PAIR(1) | A_BOLD);
        refresh();
        napms(1000);
        return;  
    }

    // Step 2: Check that x and y are not the same
    if (x == y) {
        attron(COLOR_PAIR(1) | A_BOLD); // Red color, bold text
        mvprintw(13, 0, "MUST BE SAME");
        attroff(COLOR_PAIR(1) | A_BOLD);
        refresh();
        napms(1000);
        return;  
    }

    // Step 3: Check for a space in the destination column
    if (field[rows - 1][x - 1] == ' '){
        attron(COLOR_PAIR(1) | A_BOLD); // Red color, bold text
        mvprintw(13, 0, "MUST BE SAME");
        attroff(COLOR_PAIR(1) | A_BOLD);
        refresh();
        napms(1000);
        return;  
    }

    // Step 4: Check that the source column is not empty
    if (field[0][y - 1] != ' '){
        attron(COLOR_PAIR(1) | A_BOLD); // Red color, bold text
        mvprintw(13, 0, "MUST BE SAME");
        attroff(COLOR_PAIR(1) | A_BOLD);
        refresh();
        napms(1000);
        return;  
    }

    int top_nonempty_row, bottom_empty_row;

    // Step 5: Find the top non-empty row in column x
    for (int kak = 0; kak < rows; ++kak) {
        if (field[kak][x - 1] != ' ') {
            top_nonempty_row = kak;
            break;
        }
    }

    // Step 6: Find the bottom empty row in column y
    for (int kak = rows - 1; kak >= 0; --kak) {
        if (field[kak][y - 1] == ' ') {
            bottom_empty_row = kak;
            break;
        }
    }

    // Step 7: Check that the found rows are valid
    if (top_nonempty_row == -1 || bottom_empty_row == -1) {
        attron(COLOR_PAIR(1) | A_BOLD); // Red color, bold text
        mvprintw(13, 0, "MUST BE SAME");
        attroff(COLOR_PAIR(1) | A_BOLD);
        refresh();
        napms(1000);
        return;  
    }

    // Step 8: Move the symbol
    if (field[top_nonempty_row][x - 1] == field[bottom_empty_row + 1][y - 1] || field[rows - 1][y - 1] == ' ') {
        char symbol = field[top_nonempty_row][x - 1];
        field[bottom_empty_row][y - 1] = symbol;
        field[top_nonempty_row][x - 1] = ' ';
    } else if (field[bottom_empty_row][x - 1] != field[top_nonempty_row - 1][y - 1]) {
        attron(COLOR_PAIR(1) | A_BOLD); // Red color, bold text
        mvprintw(13, 0, "MUST BE SAME");
        attroff(COLOR_PAIR(1) | A_BOLD);
        refresh();
        napms(1000);
        return;  
    }
}

// Main function for the Ball Sort Puzzle game
void ball_sort_puzzle() {
    const int N_ROWS = 5;
    const int N_COLUMNS = 5;
    char play_area[N_ROWS][N_COLUMNS];

    initscr();  // Initialize the ncurses library
    raw();      // Disable line buffering
    keypad(stdscr, TRUE);

    // Generate the initial game field
    generator(N_ROWS, N_COLUMNS, play_area);

    // Game loop
    int continue_playing = 1;
    while (continue_playing) {
        // Display the current state of the field
        game_field(N_ROWS, N_COLUMNS, play_area);

        // User input prompt
        int source_column, destination_column;
        printw("\nEnter from: ");
        refresh();
        scanw("%d", &source_column);
	
        printw("\nEnter where: ");
        refresh();
        scanw("%d", &destination_column);

        // Call the function to check the possibility of moving down
        down_possible(N_ROWS, N_COLUMNS, play_area, source_column, destination_column);

        // Check if the game is won
        if (check(N_ROWS, N_COLUMNS, play_area)) {
            game_field(N_ROWS, N_COLUMNS, play_area);
            attron(COLOR_PAIR(2) | A_BOLD);
            printw("\nYOU WON!\n");
            attroff(COLOR_PAIR(2) | A_BOLD);
            refresh();
            break;
        }
    }
    getch();
    endwin();
}
