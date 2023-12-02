#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
//#include "ballsortpuzzle.h"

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

void generator(const int rows, const int columns, char field[rows][columns]) {
    srand(time(NULL));

    // Проверка на случай, если rows или columns <= 2
    if (rows <= 2 || columns <= 2) {
        return;
    }

    // Выбор двух столбцов для пустоты
    int pu1 = rand() % columns;
    int pu2;
    do {
        pu2 = rand() % columns;
    } while (pu2 == pu1);

    // Определение количества типов символов
    int nomir = columns - 2;

    // Генерация символов для каждого типа
    char parap[nomir];
    for (int kak = 0; kak < nomir; kak++) {
        parap[kak] = '!' + kak; // начинать с символа '!' и увеличивать ASCII-код по мере увеличения индекса
    }

    // Перемешивание массива символов для получения случайного порядка
    for (int kak = nomir - 1; kak > 0; --kak) {
        int kok = rand() % (kak + 1);
        char temp = parap[kak];
        parap[kak] = parap[kok];
        parap[kok] = temp;
    }

    // Задание символов для остальных столбцов
    int typeIndex = 0;
    for (int pol = 0; pol < columns; pol++) {
        // Проверка, является ли столбец одним из пустых
        if (pol == pu1 || pol == pu2) {
            // Если это пустой столбец, установить все строки в пробелы
            for (int bulya = 0; bulya < rows; bulya++) {
                field[bulya][pol] = ' ';
            }
        } else {
            // Если это не пустой столбец, установить символы для каждой строки
            for (int bulya = 0; bulya < rows; bulya++) {
                field[bulya][pol] = parap[typeIndex];
                typeIndex = (typeIndex + 1) % nomir;
            }
        }
    }
}

void initialize_colors() {
    start_color();
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_BLUE, COLOR_BLACK);
    }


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



void down_possible(const int rows, const int columns, char field[rows][columns], int x, int y) {
  // Шаг 1: Проверка границ массива
	//initscr();

  if (x < 1 || x > columns || y < 1 || y > columns) {
	attron(COLOR_PAIR(1) | A_BOLD); // Red color, bold text
        mvprintw(13, 0, "MUST BE SAME");
        attroff(COLOR_PAIR(1) | A_BOLD);
        refresh();
        napms(1000);
        return;  
  }

  // Шаг 2: Проверка, что x и y не совпадают
  if (x == y) {
	attron(COLOR_PAIR(1) | A_BOLD); // Red color, bold text
        mvprintw(13, 0, "MUST BE SAME");
        attroff(COLOR_PAIR(1) | A_BOLD);
        refresh();
        napms(1000);
        return;	
  }

  ///їїї
  if( field[rows-1][x - 1] == ' ' ){
	attron(COLOR_PAIR(1) | A_BOLD); // Red color, bold text
        mvprintw(13, 0, "MUST BE SAME");
        attroff(COLOR_PAIR(1) | A_BOLD);
        refresh();
        napms(1000);
        return;    
}
  ///їїї

  if(field[0][y - 1] != ' '){
	attron(COLOR_PAIR(1) | A_BOLD); // Red color, bold text
        mvprintw(13, 0, "MUST BE SAME");
        attroff(COLOR_PAIR(1) | A_BOLD);
        refresh();
        napms(1000);
        return;    	
 
}

  int zkolya, vkolya;

  // Шаг 3: Найти верхний непустой ряд в столбце x
    for (int kak = 0; kak < rows; ++kak) {
        if (field[kak][x - 1] != ' ') {
            zkolya = kak;
            break;
        }
    }

    // Шаг 4: Найти нижний пустой ряд в столбце y
    for (int kak = rows - 1; kak >= 0; --kak) {
        if (field[kak][y - 1] == ' ') {
            vkolya = kak;
            break;
        }
    }

  // Шаг 5: Проверить, что найденные ряды корректны
  if (zkolya == -1 || vkolya == -1) {
	attron(COLOR_PAIR(1) | A_BOLD); // Red color, bold text
        mvprintw(13, 0, "MUST BE SAME");
        attroff(COLOR_PAIR(1) | A_BOLD);
        refresh();
        napms(1000);
        return;    
  }

  // Шаг 7: Переместить символ

  if(field[zkolya][x - 1] ==field[vkolya + 1][y - 1] || field[rows - 1][y - 1] == ' '){

        char tuta = field[zkolya][x - 1];
        field[vkolya][y - 1] = tuta;
        field[zkolya][x - 1] = ' ';
    } else if(field[vkolya][x - 1] != field[zkolya - 1][y - 1]){    
	attron(COLOR_PAIR(1) | A_BOLD); // Red color, bold text
        mvprintw(13, 0, "MUST BE SAME");
        attroff(COLOR_PAIR(1) | A_BOLD);
        refresh();
        napms(1000);
        return; 
}
	

}


bool check(const int rows, const int columns, char field[rows][columns]) {
    for (int pol = 0; pol < columns; ++pol) {
        for (int bulya = 1; bulya < rows; ++bulya) {
            if (field[bulya][pol] != field[0][pol]) {
                return false;  // Найдена несовпадающая пара символов
            }
        }
        }
        return true;  // Все символы в каждом столбце одинаковы
    
}

void ball_sort_puzzle() {
    // Initialize ncurses
    initscr();
    keypad(stdscr, TRUE);  // Enable special keys
    noecho();  // Don't echo user input
    curs_set(0);  // Hide the cursor

    const int ROWS = 5;
    const int COLUMNS = 5;
    char field[ROWS][COLUMNS];

    generator(ROWS, COLUMNS, field);

    int continueGame = 1;
    while (continueGame) {
        int fromColumn = 0;
        int toColumn = 0;

        game_field(ROWS, COLUMNS, field);  // Display the game field

        // Prompt for user input (Enter what)
        printw("\nEnter what: ");
        int ch;

        // Get and display user input for "Enter what"
        int i = 0;
        while ((ch = getch()) != '\n') {
            printw("%c", ch);
            refresh();
            fromColumn = fromColumn * 10 + (ch - '0');
            i++;
        }

        // Prompt for user input (Enter where)
        mvprintw(10, 0, "\nEnter where: ");

        // Get and display user input for "Enter where"
        i = 0;
        while ((ch = getch()) != '\n') {
            printw("%c", ch);
            refresh();
            toColumn = toColumn * 10 + (ch - '0');
            i++;
        }

        // Perform the game logic
        down_possible(ROWS, COLUMNS, field, fromColumn, toColumn);
        refresh();

        if (check(ROWS, COLUMNS, field)) {
            game_field(ROWS, COLUMNS, field);  // Display the final state
	    attron(COLOR_PAIR(2) | A_BOLD);
            printw("\nYOU WON!\n");
	    attroff(COLOR_PAIR(2) | A_BOLD);
            refresh();
            while (getch() != '\n') {}
            continueGame = 0;
        }
    }

    // Cleanup ncurses
    endwin();
}
