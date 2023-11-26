#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
//#include <adsprop.h>

// ������� ��� ������ �������� ����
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

// ������� ��� ��������� �������� ����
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




// ������� ��� ����������� ����������� ����
/*void down_possible(const int rows, const int columns, char field[rows][columns], int fromColumn, int toColumn) {
    if (fromColumn < 0 || fromColumn >= columns || toColumn < 0 || toColumn >= columns) {
        printf("Invalid coordinates for movement.\n");
        return;  // ���������� 0, ����� �������, ��� ����������� �� �������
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
        return;  // ���������� 0, ����� �������, ��� ����������� �� �������
    }

    // �������� ������� ��� ����������� �������
    //move_symbol(rows, columns, field, fromRow, fromColumn, toRow, toColumn);

    char symbol = field[fromRow][fromColumn];
    field[toRow][toColumn] = symbol;
    field[fromRow][fromColumn] = ' ';

    //return 1;// ���������� 1, ����� �������, ��� ����������� ������ �������
}*/


void down_possible(const int rows, const int columns, char field[rows][columns], int x, int y) {
    // ��� 1: �������� ������ �������
    if (x < 0 || x >= columns || y < 0 || y >= columns) {
        printf("Invalid coordinates for movement.\n");
        return;
    }

    // ��� 2: ��������, ��� x � y �� ���������
    if (x == y) {
        printf("Cannot move to the same column.\n");
        return;
    }

    int fromRow = -1, toRow = -1;

    // ��� 3: ����� ������� �������� ��� � ������� x
    for (int i = 0; i < rows; ++i) {
        if (field[i][x] != ' ') {
            fromRow = i;
            break;
        }
    }

    // ��� 4: ����� ������ ������ ��� � ������� y
    for (int i = rows - 1; i >= 0; --i) {
        if (field[i][y] == ' ') {
            toRow = i;
            break;
        }
    }

    // ��� 5: ���������, ��� ��������� ���� ���������
    if (fromRow == -1 || toRow == -1) {
        printf("No symbol to move or invalid destination.\n");
        return;
    }

    // ��� 6: ���������, ��� ������ � ������� x ��������� � �������� � ������� y (��� y ������) /*
//(field[fromRow][x] != field[toRow -1][y] && field[toRow][y] == ' '){
  //    printf("Cannot place different symbols together.\n");
    //  return;
   //

    // ��� 7: ����������� ������

    if(field[fromRow][x] ==field[toRow + 1][y] || field[rows - 1][y] == ' '){

    char symbol = field[fromRow][x];
    field[toRow][y] = symbol;
    field[fromRow][x] = ' ';
    } else if(field[fromRow][x] != field[toRow -1][y]){
        printf("Cannot place different symbols together.\n");
        return;
    }


    // ���� ����� ������� �����-�� ��������, �� ����� ������������ return
    // �� �� �������, ������� void, ������� ������ ��������� �������.
}



bool check(const int rows, const int columns, char field[rows][columns]) {
    for (int col = 0; col < columns; ++col) {
        for (int row = 1; row < rows; ++row) {
            if (field[row][col] != field[0][col]) {
                return false;  // ������� ������������� ���� ��������
            }
        }
    }
    return true;  // ��� ������� � ������ ������� ���������
}

void ball_sort_puzzle() {
    const int ROWS = 4;
    const int COLUMNS = 6;
    char field[ROWS][COLUMNS];

    // ��������� ���������� �������� ����
    generator(ROWS, COLUMNS, field);

    // ������� ����
    int continueGame = 1;
    while (continueGame) {
        // ����� �������� ��������� ����
        print_field(ROWS, COLUMNS, field);

        // ������ ����� ������������
        int fromColumn, toColumn;
        printf("\nEnter what: ");
        scanf("%d", &fromColumn);
        printf("Enter where: ");
        scanf("%d", &toColumn);

        // �������� ������� ��� �������� ����������� ����������� ����
        down_possible(ROWS, COLUMNS, field, fromColumn - 1, toColumn - 1);

        // ���������, ��������� �� ����
        if (check(ROWS, COLUMNS, field)) {
            print_field(ROWS, COLUMNS, field);
            printf("\nYOU WON!\n");
            break;
            // ���������� ������������, ����� �� �� ����������
            //printf("\nDo you want to continue the game? (1 - yes, 0 - no): ");
            //scanf("%d", &continueGame);
        }
    }
}




/*void ball_sort_puzzle() {
    const int ROWS = 4;
    const int COLUMNS = 6;
    char field[ROWS][COLUMNS];

    // ��������� ���������� �������� ����
    generator(ROWS, COLUMNS, field);

    // ������� ����
    int continueGame = 1;
    while (continueGame) {
        // ����� �������� ��������� ����
        print_field(ROWS, COLUMNS, field);

        // ������ ����� ������������
        int fromColumn, toColumn;
        printf("\nEnter what: ");
        scanf("%d", &fromColumn);
        printf("Enter where: ");
        scanf("%d", &toColumn);


        // ��������, ���� ������������ ������ ������ �������
        if (fromColumn == 0 || fromColumn == COLUMNS + 1 || toColumn == 0 || toColumn == COLUMNS + 1) {
            printf("MUST BE SAME\n");
        } else {
            // ���������, ���� �� �����������
            int moveOccurred = down_possible(ROWS, COLUMNS, field, fromColumn - 1, toColumn - 1);

            // ���� ���� �����������, ������� ����������� ��������� ����
            if (moveOccurred) {
                print_field(ROWS, COLUMNS, field);
            }
        }

        // ���������, ��������� �� ����
        if (check(ROWS, COLUMNS, field)) {
            printf("\nYOU WON!\n");

            // ���������� ������������, ����� �� �� ����������
            printf("\nDo you want to continue the game? (1 - yes, 0 - no): ");
            scanf("%d", &continueGame);
        }
    }
}*/


//int main() {
 //   ball_sort_puzzle();

   // return 0;
//}
