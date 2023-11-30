#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include "ballsortpuzzle.h"

// Функция для вывода игрового поля
void game_field(const int rows, const int columns, char field[rows][columns]) {
    for (int kak = 0; kak < rows; ++kak) {
        printf("%2d |", kak + 1);
        for (int kok = 0; kok < columns; ++kok) {
            printf(" %c |", field[kak][kok]);
        }
        printf("\n");
    }
    printf("    --- ---");

    for(int q = 0; q + 2 < columns; q++){
        printf(" ---");
    }
    printf("\n");

    printf("   ");
    for (int kok = 1; kok <= columns; ++kok) {
        printf("  %d ", kok);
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


void down_possible(const int rows, const int columns, char field[rows][columns], int x, int y) {
    // Шаг 1: Проверка границ массива
    if (x < 1 || x > columns || y < 1 || y > columns) {
        printf("MUST BE SAME\n");
        return;
    }

    // Шаг 2: Проверка, что x и y не совпадают
    if (x == y) {
        printf("MUST BE SAME\n");
        return;
    }

    ///їїї
    if( field[rows-1][x - 1] == ' ' ){
        printf("MUST BE SAME\n");
        return;
    }
    ///їїї

    if(field[0][y - 1] != ' '){
        printf("MUST BE SAME\n");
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
        printf("MUST BE SAME\n");
        return;
    }

    // Шаг 7: Переместить символ

    if(field[zkolya][x - 1] ==field[vkolya + 1][y - 1] || field[rows - 1][y - 1] == ' '){

        char symbol = field[zkolya][x - 1];
        field[vkolya][y - 1] = symbol;
        field[zkolya][x - 1] = ' ';
    } else if(field[vkolya][x - 1] != field[zkolya - 1][y - 1]){
        printf("MUST BE SAME\n");
        return;
    }

}



bool check(const int rows, const int columns, char field[rows][columns]) {
    for (int pol = 0; pol < columns; ++pol) {
        for (int bulya = 1; bulya < rows; ++bulya) {
            if (field[bulya][pol] != field[0][pol]) {
                return false;  // Найдена несовпадающая пара символов
            }
        }}
        return true;  // Все символы в каждом столбце одинаковы
    
}

void ball_sort_puzzle() {
    const int N_ROWS = 5;
    const int N_COLUMNS = 5;
    char play_area[N_ROWS][N_COLUMNS];

    // Генерация начального игрового поля
    generator(N_ROWS, N_COLUMNS, play_area);

    // Игровой цикл
    int continue_playing = 1;
    while (continue_playing) {
        // Вывод текущего состояния поля
        game_field(N_ROWS, N_COLUMNS, play_area);

        // Запрос ввода пользователя
        int source_column, destination_column;
        printf("\nEnter source column: ");
        scanf("%d", &source_column);
        printf("Enter destination column: ");
        scanf("%d", &destination_column);

        // Вызываем функцию для проверки возможности перемещения вниз
        down_possible(N_ROWS, N_COLUMNS, play_area, source_column, destination_column);

        // Проверяем, завершена ли игра
        if (check(N_ROWS, N_COLUMNS, play_area)) {
            game_field(N_ROWS, N_COLUMNS, play_area);
            printf("\nYOU WON!\n");
            break;
            // Спрашиваем пользователя, хочет ли он продолжить
            //printf("\nDo you want to continue the game? (1 - yes, 0 - no): ");
            //scanf("%d", &continue_playing);
        }
    }
}