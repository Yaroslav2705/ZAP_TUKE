#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
//#include <adsprop.h>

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

/*void move_symbol(const int rows, const int columns, char field[rows][columns], int fromRow, int fromColumn, int toRow, int toColumn) {
    char symbol = field[fromRow][fromColumn];
    field[toRow][toColumn] = symbol;
    field[fromRow][fromColumn] = ' ';
}*/




// Функция для возможности перемещения вниз
/*void down_possible(const int rows, const int columns, char field[rows][columns], int fromColumn, int toColumn) {
    if (fromColumn < 0 || fromColumn >= columns || toColumn < 0 || toColumn >= columns) {
        printf("Invalid coordinates for movement.\n");
        return;  // Возвращаем 0, чтобы указать, что перемещение не удалось
    }

    int fromRow = -1, toRow = -1;
    for (int i = 0; i < rows; ++i) {
        if (field[i][fromColumn] != ' ' && fromRow == -1) {
            fromRow = i;
            break;  // Stop at the topmost symbol
        }
    }

    for (int i = rows - 1; i >= 0; --i) {
        if (field[i][toColumn] == ' ' && toRow == -1) {
            toRow = i;
        }

        if (toRow != -1) {
            break;
        }
    }

    if (fromRow == -1 || toRow == -1) {
        printf("No symbol to move or invalid destination.\n");
        return;  // Возвращаем 0, чтобы указать, что перемещение не удалось
    }

    // Вызываем функцию для перемещения символа
    //move_symbol(rows, columns, field, fromRow, fromColumn, toRow, toColumn);

    char symbol = field[fromRow][fromColumn];
    field[toRow][toColumn] = symbol;
    field[fromRow][fromColumn] = ' ';

    //return 1;// Возвращаем 1, чтобы указать, что перемещение прошло успешно
}*/


void down_possible(const int rows, const int columns, char field[rows][columns], int x, int y) {
    // Шаг 1: Проверка границ массива
    if (x < 0 || x >= columns || y < 0 || y >= columns) {
        printf("Invalid coordinates for movement.\n");
        return;
    }

    // Шаг 2: Проверка, что x и y не совпадают
    if (x == y) {
        printf("Cannot move to the same column.\n");
        return;
    }

    int fromRow = -1, toRow = -1;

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
        printf("No symbol to move or invalid destination.\n");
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
        printf("Cannot place different symbols together.\n");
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

        // Вызываем функцию для проверки возможности перемещения вниз
        down_possible(ROWS, COLUMNS, field, fromColumn - 1, toColumn - 1);

        // Проверяем, завершена ли игра
        if (check(ROWS, COLUMNS, field)) {
            print_field(ROWS, COLUMNS, field);
            printf("\nYOU WON!\n");
            break;
            // Спрашиваем пользователя, хочет ли он продолжить
            //printf("\nDo you want to continue the game? (1 - yes, 0 - no): ");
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


int main() {
    ball_sort_puzzle();

    return 0;
}
