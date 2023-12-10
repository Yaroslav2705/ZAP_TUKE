#include <unistd.h>
#include <stdio.h>
#include <stdbool.h>
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10

#define EMPTY '.'
#define WALL '#'
#define BOX '*'
#define PLAYER '@'
#define TRAP '^'

// Function to get the color pair based on the symbol
short get_color(char symbol) {
    switch (symbol) {
        case '.':
            return 1;
        case '#':
            return 2;
        case '*':
            return 3;
	case '@':
            return 4;
        case '^':
            return 5;
        default:
            return 0;
    }
}

// Function to initialize colors for the game
void initialize_colors() {
    start_color();
    init_pair(1, COLOR_WHITE, COLOR_WHITE);
    init_pair(2, COLOR_MAGENTA, COLOR_MAGENTA);
    init_pair(3, COLOR_RED, COLOR_WHITE);
    init_pair(4, COLOR_GREEN, COLOR_GREEN);
    init_pair(5, COLOR_CYAN, COLOR_WHITE);
    init_pair(7, COLOR_WHITE, COLOR_GREEN);
    init_pair(8, COLOR_WHITE, COLOR_RED);
    init_pair(9, COLOR_WHITE, COLOR_CYAN);

}


typedef struct {
    int row;
    int col;
} Point;

typedef struct {
    char grid[MAX_ROWS][MAX_COLS];
    Point player;
    int collectedBoxes;
    time_t startTime;
    const char *filename;
} Game;

typedef enum {
    MENU,
    IN_GAME,
    LEVEL_MENU,
    GAME_OVER,
    VICTORY
} GameState;

Game levels[3];
int numLevels = sizeof(levels) / sizeof(Game);
int currentLevel = 0;

void seedRandom() {
    srand(time(NULL));
}

int getRandom(int min, int max) {
    return min + rand() % (max - min + 1);
}

Point generateBoxPosition(const Game *game) {
    Point boxPos;
    do {
        boxPos.row = getRandom(2, MAX_ROWS - 3);
        boxPos.col = getRandom(2, MAX_COLS - 3);
    } while (game->grid[boxPos.row][boxPos.col] != EMPTY);
    return boxPos;
}

Point generateTrapPosition(const Game *game) {
    Point trapPos;
    do {
        trapPos.row = getRandom(2, MAX_ROWS - 3);
        trapPos.col = getRandom(2, MAX_COLS - 3);
    } while (game->grid[trapPos.row][trapPos.col] != EMPTY);
    return trapPos;
}

bool isPlayerOnTrap(const Game *game) {
    return game->grid[game->player.row][game->player.col] == TRAP;
}

void loadLevel(Game *game, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < MAX_ROWS; ++i) {
        if (fgets(game->grid[i], MAX_COLS + 2, file) == NULL) {
            perror("Error reading from file");
            exit(EXIT_FAILURE);
        }

        game->grid[i][MAX_COLS] = '\0';
    }

    fclose(file);
}

void initializeGame(Game *game, const char *filename) {
    seedRandom();
    loadLevel(game, filename);

    for (int i = 0; i < MAX_ROWS; ++i) {
        for (int j = 0; j < MAX_COLS; ++j) {
            if (game->grid[i][j] == PLAYER) {
                game->player.row = i;
                game->player.col = j;
            }
        }
    }

    game->collectedBoxes = 0;
    game->startTime = time(NULL);
    game->filename = filename;

    // Генерация боксов
    //for (int i = 0; i < 10; ++i) {
        Point boxPos = generateBoxPosition(game);
        game->grid[boxPos.row][boxPos.col] = BOX;
    //}

    // Генерация ловушек
    //for (int i = 0; i < 3; ++i) {
        Point trapPos = generateTrapPosition(game);
        game->grid[trapPos.row][trapPos.col] = TRAP;
    //}
}

void printGame(const Game *game) {
    clear();
    initialize_colors();
    start_color();
    
    init_pair(6, COLOR_BLACK, COLOR_WHITE);

    for (int i = 0; i < MAX_ROWS; ++i) {
        for (int j = 0; j < MAX_COLS; ++j) {
            short color_pair = get_color(game->grid[i][j]);
            attron(COLOR_PAIR(color_pair));
            mvprintw(i, j * 2, " %c ", game->grid[i][j]);  // Пробелы вокруг символа для заполнения фона
            attroff(COLOR_PAIR(color_pair));
        }
    }
	
	
    attron(COLOR_PAIR(2));
    // Используем цвет фона символа '.' для рамки
    mvprintw(0, MAX_COLS * 2, "################");
    attron(COLOR_PAIR(2));
    attron(COLOR_PAIR(6));
    mvprintw(1, MAX_COLS * 2 + 1, "               ");
    mvprintw(2, MAX_COLS * 2 + 1, "  Timer: %d    ", time(NULL) - game->startTime);
    attroff(COLOR_PAIR(6));
    attron(COLOR_PAIR(2));
    mvprintw(1, MAX_COLS * 2 + 15, "#");
    attron(COLOR_PAIR(6));
    mvprintw(3, MAX_COLS * 2 + 1, "               ");
    mvprintw(4, MAX_COLS * 2 + 1, " Boxes: %d/10  ", game->collectedBoxes);
    mvprintw(5, MAX_COLS * 2 + 1, "               ");
    mvprintw(6, MAX_COLS * 2 + 1, "               ");
    mvprintw(7, MAX_COLS * 2 + 1, "               ");
    mvprintw(8, MAX_COLS * 2 + 1, "               ");
    mvprintw(9, MAX_COLS * 2 + 1, "               ");
    mvprintw(6, MAX_COLS * 2 + 1, "               ");
    attroff(COLOR_PAIR(6));
    attron(COLOR_PAIR(2));
    mvprintw(2, MAX_COLS * 2 + 15, "#");
    mvprintw(3, MAX_COLS * 2 + 15, "#");
    mvprintw(4, MAX_COLS * 2 + 15, "#");
    mvprintw(5, MAX_COLS * 2 + 15, "#");
    mvprintw(6, MAX_COLS * 2 + 15, "#");
    mvprintw(7, MAX_COLS * 2 + 15, "#");
    mvprintw(8, MAX_COLS * 2 + 15, "#");
    mvprintw(MAX_ROWS - 1, MAX_COLS * 2, "################");
    attroff(COLOR_PAIR(2));
 
    //attron(COLOR_PAIR(6));

    refresh();
}

void activateTrap(Game *game) {
    game->grid[game->player.row][game->player.col] = PLAYER;
    printGame(game);
    attron(COLOR_PAIR(9) | A_BOLD);
    mvprintw(6, MAX_COLS * 2 + 5, "FREEZE");
    refresh();
    attroff(COLOR_PAIR(9) | A_BOLD);
    sleep(2);
}

bool isValidPosition(const Game *game, int row, int col) {
    return row >= 0 && row < MAX_ROWS && col >= 0 && col < MAX_COLS && game->grid[row][col] != WALL;
}

void movePlayer(Game *game, int dRow, int dCol) {
    int newRow = game->player.row + dRow;
    int newCol = game->player.col + dCol;

    if (isValidPosition(game, newRow, newCol)) {
        if (game->grid[newRow][newCol] == TRAP) {
            // Если игрок попадает на ловушку, она пропадает, игрок замораживается
            game->grid[game->player.row][game->player.col] = EMPTY;
            game->player.row = newRow;
            game->player.col = newCol;
            activateTrap(game);
        } else {
            // Иначе обычное перемещение
            game->grid[game->player.row][game->player.col] = EMPTY;

            game->player.row = newRow;
            game->player.col = newCol;

            if (isPlayerOnTrap(game)) {
                activateTrap(game);
            }

            if (game->grid[game->player.row][game->player.col] == BOX) {
                Point newTrapPos = generateTrapPosition(game);
                game->grid[newTrapPos.row][newTrapPos.col] = TRAP;

                game->grid[game->player.row][game->player.col] = EMPTY;
                game->collectedBoxes++;

                game->startTime = time(NULL);

                Point newBoxPos = generateBoxPosition(game);
                game->grid[newBoxPos.row][newBoxPos.col] = BOX;
            }

            game->grid[game->player.row][game->player.col] = PLAYER;
        }
    }
}

bool hasTimeExpired(const Game *game) {
    time_t currentTime = time(NULL);
    return (currentTime - game->startTime) > 5;
}

void showLevelMenu(int selectedLevel) {
    clear();

    mvprintw(0, MAX_COLS - 5, "SELECT LEVEL");

    start_color();
    init_pair(1, COLOR_GREEN, COLOR_BLACK);

    if (selectedLevel == 0) {
        attron(COLOR_PAIR(1));
        mvprintw(2, MAX_COLS - 5, "-> Level 1 ");
        attroff(COLOR_PAIR(1));
    } else {
        mvprintw(2, MAX_COLS - 5, "   Level 1 ");
    }

    if (selectedLevel == 1) {
        attron(COLOR_PAIR(1));
        mvprintw(4, MAX_COLS - 5, "-> Level 2 ");
        attroff(COLOR_PAIR(1));
    } else {
        mvprintw(4, MAX_COLS - 5, "   Level 2 ");
    }

    if (selectedLevel == 2) {
        attron(COLOR_PAIR(1));
        mvprintw(6, MAX_COLS - 5, "-> Level 3 ");
        attroff(COLOR_PAIR(1));
    } else {
        mvprintw(6, MAX_COLS - 5, "   Level 3 ");
    }

    refresh();
}

int processLevelMenu(int selectedLevel) {
    int key = getch();

    switch (key) {
        case KEY_UP:
            return (selectedLevel - 1 + 3) % 3;
        case KEY_DOWN:
            return (selectedLevel + 1) % 3;
        case 10:
            return -1;
        default:
            return selectedLevel;
    }
}

bool askToContinue() {
    printw("\n");
    printw("Do you want to continue to the next level? (y/n): ");
    refresh();

    int response = getch();
    return response == 'y' || response == 'Y';
}

void loadNextLevel(Game *game) {
    if (currentLevel + 1 < numLevels) {
        currentLevel++;
        initializeGame(game, levels[currentLevel].filename);
    }
}

void showMainMenu(int selectedOption) {
    clear();
    start_color();
    init_pair(7, COLOR_WHITE, COLOR_BLUE);
    init_pair(8, COLOR_WHITE, COLOR_YELLOW);
    attron(COLOR_PAIR(7) | A_BOLD);
    mvprintw(0, MAX_COLS - 7, " BEBRA ");
    attroff(COLOR_PAIR(7) | A_BOLD);
    attron(COLOR_PAIR(8) | A_BOLD);
    mvprintw(0, MAX_COLS + 1, " HUNTER ");
    attroff(COLOR_PAIR(8) | A_BOLD);


    start_color();
    init_pair(1, COLOR_GREEN, COLOR_BLACK);

    if (selectedOption == 0) {
        attron(COLOR_PAIR(1));
        mvprintw(2, MAX_COLS - 5, "-> START");
        attroff(COLOR_PAIR(1));
    } else {
        mvprintw(2, MAX_COLS - 5, "   START");
    }

    if (selectedOption == 1) {
        attron(COLOR_PAIR(1));
        mvprintw(4, MAX_COLS - 5, "-> EXIT");
        attroff(COLOR_PAIR(1));
    } else {
        mvprintw(4, MAX_COLS - 5, "   EXIT");
    }

    refresh();
}

int processMainMenu(int selectedOption) {
    int key = getch();
    
    switch (key) {
        case KEY_UP:
            return (selectedOption - 1 + 2) % 2;
        case KEY_DOWN:
            return (selectedOption + 1) % 2;
        case 10:
            return -1;
        default:
            return selectedOption;
    }
}

void sokobanGameLoop() {
    Game sokobanGame;
    initscr();
    keypad(stdscr, TRUE);
    raw();
    curs_set(0);

    int selectedOption = 0;
    int selectedLevel = 0;
    GameState gameState = MENU;

    while (true) {
        switch (gameState) {

            case MENU:
                showMainMenu(selectedOption);
                int menuResult = processMainMenu(selectedOption);

                if (menuResult == -1) {
                    if (selectedOption == 0) {
                        gameState = LEVEL_MENU;
                    } else {
                        endwin();
                        return;
                    }
                } else {
                    selectedOption = menuResult;
                }
                break;

            case LEVEL_MENU:
                showLevelMenu(selectedLevel);
                int levelResult = processLevelMenu(selectedLevel);

                if (levelResult == -1) {
                    currentLevel = selectedLevel;
                    initializeGame(&sokobanGame, levels[currentLevel].filename);
                    gameState = IN_GAME;
                } else {
                    selectedLevel = levelResult;
                }
                break;

            case IN_GAME:
                printGame(&sokobanGame);

                int move = getch();

                switch (move) {
                    case 'w':
                    case 'W':
                    case KEY_UP: movePlayer(&sokobanGame, -1, 0); break;
                    case 'a':
                    case 'A':
                    case KEY_LEFT: movePlayer(&sokobanGame, 0, -1); break;
                    case 's':
                    case 'S':
                    case KEY_DOWN: movePlayer(&sokobanGame, 1, 0); break;
                    case 'd':
                    case 'D':
                    case KEY_RIGHT: movePlayer(&sokobanGame, 0, 1); break;
                    default:
                        break;
                }

                if (sokobanGame.collectedBoxes == 10 || hasTimeExpired(&sokobanGame)) {
                    clear();
                    printGame(&sokobanGame);
                    if (sokobanGame.collectedBoxes == 10) {
			attron(COLOR_PAIR(7) | A_BOLD);
                        mvprintw(6, MAX_COLS * 2 + 4, "YOU WON!");
                        refresh();
			attroff(COLOR_PAIR(3) | A_BOLD);
                        getch();
                        gameState = MENU;
                    } else { 
			//mvprintw(1, MAX_COLS * 2 + 1, "               ");
                        attron(COLOR_PAIR(8) | A_BOLD);
			mvprintw(6, MAX_COLS * 2 + 3, "GAME OVER!");
                        refresh();
			attroff(COLOR_PAIR(8) | A_BOLD);
                        getch();
                        gameState = MENU;
                    }
                }
                break;

            case GAME_OVER:
                gameState = MENU;  // Переход обратно в главное меню после поражения
                break;

            case VICTORY:
                if (askToContinue()) {
                    loadNextLevel(&sokobanGame);
                    gameState = IN_GAME;
                } else {
                    gameState = MENU;
                }
                break;
        }
    }
    getch();
    endwin();
}


int main() {
    levels[0].filename = "map.txt";
    levels[1].filename = "map2.txt";
    levels[2].filename = "map3.txt";

    sokobanGameLoop();
    return 0;
}