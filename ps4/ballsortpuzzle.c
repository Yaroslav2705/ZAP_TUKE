
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include "ballsortpuzzle.h"

// Функция для вывода игрового поля
void game_field(const int rows, const int columns, char field[rows][columns]) {
    for (int i = 0; i < rows; ++i) {
        printf("%2d |", i + 1);
        for (int j = 0; j < columns; ++j) {
            printf(" %c |", field[i][j]);
        }
        printf("\n");
    }
    printf("    --- ---");

    for(int q = 0; q + 2 < columns; q++){
        printf(" ---");
    }
    printf("\n");

    printf("   ");
    for (int j = 1; j <= columns; ++j) {
        printf("  %d ", j);
    }
    printf("\n");
}

// Функция для генерации игрового поля


void generator(const int rows, const int columns, char field[rows][columns]) {
    srand(time(NULL));

    // Проверка на случай, если rows или columns <= 2
    if (rows <= 2 || columns <= 2) {
        return;
    }

    // Выбор двух столбцов для пустоты
    int empty1 = rand() % columns;
    int empty2;
    do {
        empty2 = rand() % columns;
    } while (empty2 == empty1);

    // Определение количества типов символов
    int numTypes = columns - 2;

    // Генерация символов для каждого типа
    char usedSymbols[numTypes];
    for (int i = 0; i < numTypes; i++) {
        usedSymbols[i] = '!' + i; // начинать с символа '!' и увеличивать ASCII-код по мере увеличения индекса
    }

    // Перемешивание массива символов для получения случайного порядка
    for (int i = numTypes - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        char temp = usedSymbols[i];
        usedSymbols[i] = usedSymbols[j];
        usedSymbols[j] = temp;
    }

    // Задание символов для остальных столбцов
    int typeIndex = 0;
    for (int col = 0; col < columns; col++) {
        // Проверка, является ли столбец одним из пустых
        if (col == empty1 || col == empty2) {
            // Если это пустой столбец, установить все строки в пробелы
            for (int row = 0; row < rows; row++) {
                field[row][col] = ' ';
            }
        } else {
            // Если это не пустой столбец, установить символы для каждой строки
            for (int row = 0; row < rows; row++) {
                field[row][col] = usedSymbols[typeIndex];
                typeIndex = (typeIndex + 1) % numTypes;
            }
        }
    }
}


void down_possible(const int rows, const int columns, char field[rows][columns], int x, int y) {
    // Шаг 1: Проверка границ массива
    if (x < 0 || x >= columns || y < 0 || y >= columns) {
        printf("MUST BE SAME\n");
        return;
    }

    // Шаг 2: Проверка, что x и y не совпадают
    if (x == y) {
        printf("MUST BE SAME\n");
        return;
    }

    ///їїї
   if( field[rows-1][x] == ' ' ){
        printf("MUST BE SAME\n");
        return;
    }
    ///їїї

    if(field[rows][y] != ' '){
        printf("MUST BE SAME\n");
        return;
    }

    int fromRow, toRow;

    // Шаг 3: Найти верхний непустой ряд в столбце x
    for (int i = 0; i < rows; ++i) {
        if (field[i][x] != ' ') {
            fromRow = i;
            break;
        }
    }

    // Шаг 4: Найти нижний пустой ряд в столбце y
    for (int i = rows - 1; i >= 0; --i) {
        if (field[i][y] == ' ') {
            toRow = i;
            break;
        }
    }

    // Шаг 5: Проверить, что найденные ряды корректны
    if (fromRow == -1 || toRow == -1) {
        printf("MUST BE SAME\n");
        return;
    }

    // Шаг 6: Проверить, что символ в столбце x совпадает с символом в столбце y (или y пустой) /*
//(field[fromRow][x] != field[toRow -1][y] && field[toRow][y] == ' '){
    //    printf("Cannot place different symbols together.\n");
    //  return;
    //

    // Шаг 7: Переместить символ

    if(field[fromRow][x] ==field[toRow + 1][y] || field[rows - 1][y] == ' '){

        char symbol = field[fromRow][x];
        field[toRow][y] = symbol;
        field[fromRow][x] = ' ';
    } else if(field[fromRow][x] != field[toRow -1][y]){
        printf("MUST BE SAME\n");
        return;
    }




    // Если нужно вернуть какое-то значение, то можно использовать return
    // Но по условию, функция void, поэтому просто завершаем функцию.
}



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
    const int ROWS = 5;
    const int COLUMNS = 5;
    char field[ROWS][COLUMNS];

    // Генерация начального игрового поля
    generator(ROWS, COLUMNS, field);

    // Игровой цикл
    int continueGame = 1;
    while (continueGame) {
        // Вывод текущего состояния поля
        game_field(ROWS, COLUMNS, field);

        // Запрос ввода пользователя
        int fromColumn, toColumn;
        printf("\nEnter what: ");
        scanf("%d", &fromColumn);
        printf("Enter where: ");
        scanf("%d", &toColumn);

        // Вызываем функцию для проверки возможности перемещения вниз
        down_possible(ROWS, COLUMNS, field, fromColumn - 1, toColumn - 1);

        // Проверяем, завершена ли игра
        if (check(ROWS, COLUMNS, field)) {
            game_field(ROWS, COLUMNS, field);
            printf("\nYOU WON!\n");
            break;
            // Спрашиваем пользователя, хочет ли он продолжить
            //printf("\nDo you want to continue the game? (1 - yes, 0 - no): ");
            //scanf("%d", &continueGame);
        }
    }
}

/*int main() {
    ball_sort_puzzle();

    return 0;
}*/