#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_SNAKE 100

typedef struct {
    int x, y;
} Position;

Position snake[MAX_SNAKE];
int snakeLength;
int dir, pendingDir;
Position food;
int gameOver, score;

// === Hide cursor ===
void hideCursor(void) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hOut, &cursorInfo);
    cursorInfo.bVisible = FALSE;  // hide
    SetConsoleCursorInfo(hOut, &cursorInfo);
}

// === Clear screen without flicker ===
static void clear_screen(void) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos = {0, 0};
    SetConsoleCursorPosition(hOut, pos);
}

// === Place food inside boundaries ===
static void place_food(void) {
    food.x = 1 + rand() % (WIDTH - 2);
    food.y = 1 + rand() % (HEIGHT - 2);
}

// === Setup game ===
static void setup(void) {
    srand((unsigned)time(NULL));
    gameOver = 0;
    score = 0;
    snakeLength = 3;

    int cx = WIDTH / 2, cy = HEIGHT / 2;
    snake[0] = (Position){cx, cy};
    snake[1] = (Position){cx - 1, cy};
    snake[2] = (Position){cx - 2, cy};

    dir = 4;        // start right
    pendingDir = 4;
    place_food();
}

// === Draw everything with boundary ===
static void draw(void) {
    clear_screen();

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int printed = 0;

            // boundary
            if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1) {
                printf("#");
                continue;
            }

            // snake head
            if (snake[0].x == x && snake[0].y == y) {
                printf("O");
                printed = 1;
            }
            // snake body
            else {
                for (int k = 1; k < snakeLength; k++) {
                    if (snake[k].x == x && snake[k].y == y) {
                        printf("o");
                        printed = 1;
                        break;
                    }
                }
            }

            // food
            if (!printed && food.x == x && food.y == y) {
                printf("F");
                printed = 1;
            }

            if (!printed) printf(" ");
        }
        printf("\n");
    }

    printf("Score: %d\n", score);
    printf("Use W A S D or Arrow Keys. Press X to quit.\n");
}

// === Input handling ===
static void input(void) {
    if (_kbhit()) {
        int key = _getch();

        switch (key) {
            case 'w': case 'W': case 72: if (dir != 2) pendingDir = 1; break;
            case 's': case 'S': case 80: if (dir != 1) pendingDir = 2; break;
            case 'a': case 'A': case 75: if (dir != 4) pendingDir = 3; break;
            case 'd': case 'D': case 77: if (dir != 3) pendingDir = 4; break;
            case 'x': case 'X': gameOver = 1; break;
        }
    }
}

// === Logic ===
static void logic(void) {
    dir = pendingDir;

    // move body
    for (int i = snakeLength - 1; i > 0; i--) {
        snake[i] = snake[i - 1];
    }

    // move head
    switch (dir) {
        case 1: snake[0].y--; break;
        case 2: snake[0].y++; break;
        case 3: snake[0].x--; break;
        case 4: snake[0].x++; break;
    }

    // collision with wall
    if (snake[0].x <= 0 || snake[0].x >= WIDTH - 1 ||
        snake[0].y <= 0 || snake[0].y >= HEIGHT - 1) {
        gameOver = 1;
    }

    // collision with self
    for (int i = 1; i < snakeLength; i++) {
        if (snake[0].x == snake[i].x && snake[0].y == snake[i].y) {
            gameOver = 1;
        }
    }

    // eat food
    if (snake[0].x == food.x && snake[0].y == food.y) {
        score += 10;
        snakeLength++;
        if (snakeLength > MAX_SNAKE) snakeLength = MAX_SNAKE;
        place_food();
    }
}

// === Splash Screen ===
void splashScreen(void) {
    clear_screen();
    printf("########################################\n");
    printf("#                                      #\n");
    printf("#           WELCOME TO SNAKE!          #\n");
    printf("#                                      #\n");
    printf("#     Press ENTER to start the game    #\n");
    printf("########################################\n");

    while (1) {
        if (_kbhit()) {
            int key = _getch();
            if (key == 13) break; // Enter key
        }
    }
}

// === Main ===
int main(void) {
    hideCursor();
    splashScreen();
    setup();

    while (!gameOver) {
        draw();
        input();
        logic();
        Sleep(120);
    }

    clear_screen();
    printf("GAME OVER! Final Score: %d\n", score);
    return 0;
}