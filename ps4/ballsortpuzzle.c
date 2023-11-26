#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include "ballsortpuzzle.h"

// Функция для вывода игрового поля
void print_field(const int rows, const int columns, char field[rows][columns]) {
    for (int i = 0; i < rows; ++i) {
        printf("%2d |", i + 1);
        for (int j = 0; j < columns; ++j) {
            printf(" %c |", field[i][j]);
        }
        printf("\n");
    }
    printf("    --- --- --- --- --- ---\n");
    printf("   ");
    for (int j = 1; j <= columns; ++j) {
        printf("  %d ", j);
    }
    printf("\n");
}


// Функция для генерации игрового поля
void generator(const int rows, const int columns, char field[rows][columns]) {
    srand(time(NULL));

    // Create an array to track the number of symbols generated for each column
    //int symbolsPerColumn[columns];
    //for (int i = 0; i < columns; ++i) {
    //  symbolsPerColumn[i] = 0;
    //}

    // Choose two columns to be empty
    int pop1 = rand() % columns;
    int pop2;
    do {
        pop2 = rand() % columns;
    } while (pop2 == pop1);

    // Set symbols for the rest of the columns
    for (int kak = 0; kak < columns; kak++) {
        // Check if the column is one of the empty columns
        if (kak == pop1 || kak == pop2) {
            // If it's an empty column, set all rows to spaces
            for (int lil = 0; lil < rows; lil++) {
                field[lil][kak] = ' ';
            }
        } else {
            // If it's not an empty column, generate symbols
            char usedSymbols[4] = {'@', '+', '*', '^'}; // Assuming you have 4 possible symbols
            // Shuffle the array of symbols to get a random order
            for (int i = 3; i > 0; --i) {
                int j = rand() % (i + 1);
                char temp = usedSymbols[i];
                usedSymbols[i] = usedSymbols[j];
                usedSymbols[j] = temp;
            }

            // Set symbols for each row in the column
            for (int qwerty = 0; qwerty < rows; qwerty++) {
                field[qwerty][kak] = usedSymbols[qwerty];
            }
        }
    }
}

void down_possible(const int rows, const int columns, char field[rows][columns], int fromColumn, int toColumn) {
    // Check that columns are within bounds
    if (fromColumn < 0 || fromColumn >= columns || toColumn < 0 || toColumn >= columns) {
        printf("Invalid coordinates for movement.\n");
        return;
    }

    // Find the first symbol in the fromColumn (if any)
    int fromRow = -1;
    char symbolToMove = ' ';
    int i;
    for ( i = 0; i < rows; ++i) {
        if (field[i][fromColumn] != ' ') {
            if (symbolToMove == ' ') {
                symbolToMove = field[i][fromColumn];
                fromRow = i;
            }
            // Note: We remove the check for different symbols here
        }
    }

    // Check if a symbol is found for movement
    if (fromRow == -1) {
        printf("No symbol to move.\n");
        return;
    }

    // Find the first empty cell in the toColumn (if any)
    //toRow = -1;
    for (int i = 0; i < rows - 1; i++) {
        if (field[i][toColumn - 1] == ' ' && field[i+1][toColumn - 1] == symbolToMove) {
            field[i][toColumn - 1] = symbolToMove;

           
        
    
    
   

    // Perform the symbol movement
    field[i][fromColumn] = ' ';   //field[fromRow][fromColumn];
    //field[fromRow][fromColumn] = ' ';

    break;
}}}





bool check(const int rows, const int columns, char field[rows][columns]) {
    for (int col = 0; col < columns; ++col) {
        for (int row = 1; row < rows; ++row) {
            if (field[row][col] != field[0][col]) {
                return false;  // Найдена несовпадающая пара символов
            }
        }
    }
    return true;  // Все символы в каждом столбце одинаковы
}

void ball_sort_puzzle() {
    const int rows = 4;
    const int columns = 6;
    char field[rows][columns];

    // Генерация начального игрового поля
    generator(rows, columns, field);

    // Игровой цикл
    int continueGame = 1;
    while (continueGame) {
        // Вывод текущего состояния поля
        print_field(rows, columns, field);

        // Запрос ввода пользователя
        int fromColumn, toColumn;
        printf("\nEnter what: ");
        scanf("%d", &fromColumn);
        printf("Enter where: ");
        scanf("%d", &toColumn);

        // Вызываем функцию для проверки возможности перемещения вниз
        down_possible(rows, columns, field, fromColumn - 1, toColumn - 1);

        // Проверяем, завершена ли игра
        if (check(rows, columns, field)) {
	        print_field(rows, columns, field);

            printf("\nYOU WON!\n");
            break;
            // Спрашиваем пользователя, хочет ли он продолжить
           // printf("\nDo you want to continue the game? (1 - yes, 0 - no): ");
            //scanf("%d", &continueGame);
        }
    }
}




/*void ball_sort_puzzle() {
    const int ROWS = 4;
    const int COLUMNS = 6;
    char field[ROWS][COLUMNS];

    // Генерация начального игрового поля
    generator(ROWS, COLUMNS, field);

    // Игровой цикл
    int continueGame = 1;
    while (continueGame) {
        // Вывод текущего состояния поля
        print_field(ROWS, COLUMNS, field);

        // Запрос ввода пользователя
        int fromColumn, toColumn;
        printf("\nEnter what: ");
        scanf("%d", &fromColumn);
        printf("Enter where: ");
        scanf("%d", &toColumn);


        // Проверка, если пользователь выбрал полный столбец
        if (fromColumn == 0 || fromColumn == COLUMNS + 1 || toColumn == 0 || toColumn == COLUMNS + 1) {
            printf("MUST BE SAME\n");
        } else {
            // Проверяем, было ли перемещение
            int moveOccurred = down_possible(ROWS, COLUMNS, field, fromColumn - 1, toColumn - 1);

            // Если было перемещение, выводим обновленное состояние поля
            if (moveOccurred) {
                print_field(ROWS, COLUMNS, field);
            }
        }

        // Проверяем, завершена ли игра
        if (check(ROWS, COLUMNS, field)) {
            printf("\nYOU WON!\n");

            // Спрашиваем пользователя, хочет ли он продолжить
            printf("\nDo you want to continue the game? (1 - yes, 0 - no): ");
            scanf("%d", &continueGame);
        }
    }
}*/


/*int main() {
    ball_sort_puzzle();

    return 0;
}*/
