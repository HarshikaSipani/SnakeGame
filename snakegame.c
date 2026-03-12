#include "raylib.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>

#define SCREEN_WIDTH 1000
#define SCREEN_HEIGHT 800
#define GRID_SIZE 30
#define MAX_FRUITS 10
#define MAX_SNAKE_LENGTH 100
#define MAX_SCORES 50

typedef struct {
    int x, y;
} Point;

typedef enum { 
    FRUIT_RED, 
    FRUIT_GREEN, 
    FRUIT_BLUE, 
    FRUIT_PURPLE,
    COIN_GOLD,
    COIN_SILVER
} FruitType;

typedef struct {
    Point position;
    FruitType type;
    Texture2D texture;
} Fruit;

typedef struct {
    Point segments[MAX_SNAKE_LENGTH];
    int length;
    int dx, dy;
} Snake;

typedef struct {
    char name[50];
    int score;
} HighScore;

Fruit fruits[MAX_FRUITS];
Snake snake, computerSnake;
int score = 0;
bool gameOver = false;
bool startScreen = true;
bool isNameEntered = false;
bool nameAddedToLeaderboard = false;
bool isPaused = false;

char playerName[50] = "";
HighScore highScores[MAX_SCORES];
int totalPlayers = 0;

Music backgroundMusic;
Sound eatSound, gameOverSound;

bool PointsEqual(Point a, Point b) {
    return a.x == b.x && a.y == b.y;
}

void UpdateComputerSnake() {
    int direction = GetRandomValue(0, 3);
    switch (direction) {
        case 0: computerSnake.dx = 0; computerSnake.dy = -1; break;
        case 1: computerSnake.dx = 0; computerSnake.dy = 1; break;
        case 2: computerSnake.dx = -1; computerSnake.dy = 0; break;
        case 3: computerSnake.dx = 1; computerSnake.dy = 0; break;
    }

    Point next = {computerSnake.segments[0].x + computerSnake.dx, computerSnake.segments[0].y + computerSnake.dy};
    if (next.x < 0 || next.y < 0 || next.x >= SCREEN_WIDTH / GRID_SIZE || next.y >= SCREEN_HEIGHT / GRID_SIZE) return;

    for (int i = computerSnake.length; i > 0; i--) {
        computerSnake.segments[i] = computerSnake.segments[i - 1];
    }
    computerSnake.segments[0] = next;
}

void ResetGame() {
    snake.length = 3;
    snake.dx = 1;
    snake.dy = 0;
    for (int i = 0; i < snake.length; i++) {
        snake.segments[i] = (Point){10 - i, 10};
    }

    computerSnake.length = 3;
    computerSnake.dx = 1;
    computerSnake.dy = 0;
    for (int i = 0; i < computerSnake.length; i++) {
        computerSnake.segments[i] = (Point){15 + i, 15};
    }

    score = 0;
    gameOver = false;
    nameAddedToLeaderboard = false;
}

void SpawnFruits() {
    for (int i = 0; i < MAX_FRUITS; i++) {
        fruits[i].position.x = GetRandomValue(1, SCREEN_WIDTH / GRID_SIZE - 2);
        fruits[i].position.y = GetRandomValue(1, SCREEN_HEIGHT / GRID_SIZE - 2);
        fruits[i].type = (FruitType)GetRandomValue(0, 5);

switch (fruits[i].type) {
    case FRUIT_RED:
        fruits[i].texture = LoadTexture("assets/red_fruit.png");
        break;

    case FRUIT_GREEN:
        fruits[i].texture = LoadTexture("assets/green_fruit.png");
        break;

    case FRUIT_BLUE:
        fruits[i].texture = LoadTexture("assets/blue_fruit.png");
        break;

    case FRUIT_PURPLE:
        fruits[i].texture = LoadTexture("assets/purple_fruit.png");
        break;

    case COIN_GOLD:
        fruits[i].texture = LoadTexture("assets/gold_coin.png");
        break;

    case COIN_SILVER:
        fruits[i].texture = LoadTexture("assets/silver_coin.png");
        break;

    }
    }
}

void LoadHighScores() {
    FILE *file = fopen("highscores.txt", "r");
    if (file) {
        while (fscanf(file, "%49s %d", highScores[totalPlayers].name, &highScores[totalPlayers].score) == 2) {
            totalPlayers++;
        }
        fclose(file);
    }
}

void SaveHighScores() {
    FILE *file = fopen("highscores.txt", "w");
    if (file) {
        for (int i = 0; i < totalPlayers; i++) {
            fprintf(file, "%s %d\n", highScores[i].name, highScores[i].score);
        }
        fclose(file);
    }
}

void SortHighScores() {
    for (int i = 0; i < totalPlayers - 1; i++) {
        for (int j = i + 1; j < totalPlayers; j++) {
            if (highScores[i].score < highScores[j].score) {
                HighScore temp = highScores[i];
                highScores[i] = highScores[j];
                highScores[j] = temp;
            }
        }
    }
}

void UpdateHighScores() {
    if (!nameAddedToLeaderboard) {
        strncpy(highScores[totalPlayers].name, playerName, sizeof(highScores[totalPlayers].name) - 1);
        highScores[totalPlayers].score = score;
        totalPlayers++;
        nameAddedToLeaderboard = true;
    }
    SortHighScores();
    SaveHighScores();
}

void UpdateSnake() {
    Point next = {snake.segments[0].x + snake.dx, snake.segments[0].y + snake.dy};
    if (next.x <= 0 || next.y <= 0 || next.x >= SCREEN_WIDTH / GRID_SIZE - 1 || next.y >= SCREEN_HEIGHT / GRID_SIZE - 1) {
        gameOver = true;
        PlaySound(gameOverSound);
        return;
    }

    for (int i = 0; i < snake.length; i++) {
        if (PointsEqual(snake.segments[i], next)) {
            gameOver = true;
            PlaySound(gameOverSound);
            return;
        }
    }

    for (int i = 0; i < computerSnake.length; i++) {
        if (PointsEqual(computerSnake.segments[i], next)) {
            gameOver = true;
            PlaySound(gameOverSound);
            return;
        }
    }

    for (int i = snake.length; i > 0; i--) {
        snake.segments[i] = snake.segments[i - 1];
    }
    snake.segments[0] = next;

    for (int i = 0; i < MAX_FRUITS; i++) {
        if (PointsEqual(snake.segments[0], fruits[i].position)) {
            int points[] = {10, 5, 2, 15, 10, 5};
            score += points[fruits[i].type];
            snake.length++;
            PlaySound(eatSound);
            fruits[i].position.x = GetRandomValue(1, SCREEN_WIDTH / GRID_SIZE - 2);
            fruits[i].position.y = GetRandomValue(1, SCREEN_HEIGHT / GRID_SIZE - 2);
        }
    }
}

void DrawStartScreen() {
    BeginDrawing();
    ClearBackground(SKYBLUE);

    int border = 10;
    DrawRectangle(0, 0, SCREEN_WIDTH, border, BROWN);
    DrawRectangle(0, SCREEN_HEIGHT - border, SCREEN_WIDTH, border, BROWN);
    DrawRectangle(0, 0, border, SCREEN_HEIGHT, BROWN);
    DrawRectangle(SCREEN_WIDTH - border, 0, border, SCREEN_HEIGHT, BROWN);

    DrawText(" SNAKE GAME ", SCREEN_WIDTH / 2 - 180, 80, 50, DARKGREEN);
    DrawText("Enter your name:", SCREEN_WIDTH / 2 - 120, 160, 24, BLACK);
    DrawRectangle(SCREEN_WIDTH / 2 - 120, 190, 300, 30, WHITE);
    DrawText(playerName, SCREEN_WIDTH / 2 - 115, 195, 24, BLACK);

    DrawText("Press ENTER to Start | Press P to Pause", SCREEN_WIDTH / 2 - 200, 240, 20, DARKBLUE);
    DrawText("Press ESC to Exit", SCREEN_WIDTH / 2 - 100, 270, 20, RED);

    DrawText("Instructions:", SCREEN_WIDTH / 2 - 100, 290, 24, MAROON);
    DrawText("Use arrow keys to move.", SCREEN_WIDTH / 2 - 100, 320, 20, BLACK);
    DrawText("Avoid walls, yourself, and the computer snake.", SCREEN_WIDTH / 2 - 100, 350, 20, BLACK);
    DrawText("Eat fruits to grow and score!", SCREEN_WIDTH / 2 - 100, 380, 20, BLACK);

    DrawText("Leaderboard (Top 3):", SCREEN_WIDTH / 2 - 100, 430, 24, DARKPURPLE);
    for (int i = 0; i < totalPlayers && i < 3; i++) {
        DrawText(TextFormat("%d. %s - %d", i + 1, highScores[i].name, highScores[i].score),
                 SCREEN_WIDTH / 2 - 100, 470 + i * 30, 22, DARKBLUE);
    }

    EndDrawing();
}

void DrawGameOverScreen() {
    BeginDrawing();
    ClearBackground(LIGHTGRAY);

    int border = 10;
    DrawRectangle(0, 0, SCREEN_WIDTH, border, BROWN);
    DrawRectangle(0, SCREEN_HEIGHT - border, SCREEN_WIDTH, border, BROWN);
    DrawRectangle(0, 0, border, SCREEN_HEIGHT, BROWN);
    DrawRectangle(SCREEN_WIDTH - border, 0, border, SCREEN_HEIGHT, BROWN);

    DrawText("GAME OVER ", SCREEN_WIDTH / 2 - 150, 100, 50, RED);
    DrawText(TextFormat("Score: %d", score), SCREEN_WIDTH / 2 - 70, 170, 24, BLACK);
    DrawText("Press ENTER to restart", SCREEN_WIDTH / 2 - 140, 210, 22, DARKGRAY);
    DrawText("Press ESC to Exit", SCREEN_WIDTH / 2 - 100, 240, 20, RED);

    DrawText("Leaderboard (Top 3):", SCREEN_WIDTH / 2 - 100, 270, 24, DARKPURPLE);
    for (int i = 0; i < totalPlayers && i < 3; i++) {
        DrawText(TextFormat("%d. %s - %d", i + 1, highScores[i].name, highScores[i].score),
                 SCREEN_WIDTH / 2 - 100, 310 + i * 30, 22, DARKBLUE);
    }

    EndDrawing();
}

void DrawGame() {
    BeginDrawing();
    ClearBackground(BLACK);

    for (int i = 0; i < SCREEN_WIDTH / GRID_SIZE; i++) {
        for (int j = 0; j < SCREEN_HEIGHT / GRID_SIZE; j++) {
            DrawRectangleLines(i * GRID_SIZE, j * GRID_SIZE, GRID_SIZE, GRID_SIZE, DARKGRAY);
        }
    }

    int border = 10;
    DrawRectangle(0, 0, SCREEN_WIDTH, border, BROWN);
    DrawRectangle(0, SCREEN_HEIGHT - border, SCREEN_WIDTH, border, BROWN);
    DrawRectangle(0, 0, border, SCREEN_HEIGHT, BROWN);
    DrawRectangle(SCREEN_WIDTH - border, 0, border, SCREEN_HEIGHT, BROWN);

    for (int i = 0; i < snake.length; i++) {
        DrawRectangle(snake.segments[i].x * GRID_SIZE, snake.segments[i].y * GRID_SIZE,
                      GRID_SIZE, GRID_SIZE, (i == 0) ? GREEN : DARKGREEN);
    }

    for (int i = 0; i < computerSnake.length; i++) {
        DrawRectangle(computerSnake.segments[i].x * GRID_SIZE, computerSnake.segments[i].y * GRID_SIZE,
                      GRID_SIZE, GRID_SIZE, (i == 0) ? BLUE : DARKBLUE);
    }

    for (int i = 0; i < MAX_FRUITS; i++) {
        int posX = fruits[i].position.x * GRID_SIZE;
        int posY = fruits[i].position.y * GRID_SIZE;
        Rectangle dest = {posX, posY, GRID_SIZE, GRID_SIZE};
        DrawTexturePro(fruits[i].texture, (Rectangle){0, 0, fruits[i].texture.width, fruits[i].texture.height}, dest, (Vector2){0, 0}, 0.0f, WHITE);
    }

    DrawText(TextFormat("Score: %d", score), 10, 10, 20, YELLOW);
    if (totalPlayers > 0)
        DrawText(TextFormat("High Score: %d", highScores[0].score), SCREEN_WIDTH - 250, 10, 20, ORANGE);
    if (isPaused)
        DrawText("PAUSED", SCREEN_WIDTH / 2 - 50, 10, 20, RED);

    EndDrawing();
}

int main() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Snake Game");
    InitAudioDevice();

    backgroundMusic = LoadMusicStream("assets/eat.wav");
    eatSound = LoadSound("assets/eat.wav");
    gameOverSound = LoadSound("assets/gameover.wav");

    SetTargetFPS(10);
    srand(time(NULL));

    LoadHighScores();
    ResetGame();
    SpawnFruits();

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_ESCAPE)) break;

        if (startScreen) {
            DrawStartScreen();
            if (!isNameEntered) {
                if (IsKeyPressed(KEY_BACKSPACE) && strlen(playerName) > 0) {
                    playerName[strlen(playerName) - 1] = '\0';
                } else if (IsKeyPressed(KEY_ENTER) && strlen(playerName) > 0) {
                    isNameEntered = true;
                    startScreen = false;
                } else {
                    for (int i = 32; i < 127; i++) {
                        if (IsKeyPressed(i) && strlen(playerName) < sizeof(playerName) - 1) {
                            char input[2] = {(char)i, '\0'};
                            strcat(playerName, input);
                        }
                    }
                }
            }
            continue;
        }

        if (gameOver) {
            DrawGameOverScreen();
            if (IsKeyPressed(KEY_ENTER)) {
                UpdateHighScores();
                ResetGame();
                startScreen = true;
                playerName[0] = '\0';
                isNameEntered = false;
            }
            continue;
        }

        if (isPaused) {
            if (IsKeyPressed(KEY_P)) isPaused = false;
        } else {
            if (IsKeyPressed(KEY_P)) isPaused = true;

            if (!isPaused) {
                if (IsKeyDown(KEY_UP) && snake.dy == 0) { snake.dx = 0; snake.dy = -1; }
                else if (IsKeyDown(KEY_DOWN) && snake.dy == 0) { snake.dx = 0; snake.dy = 1; }
                else if (IsKeyDown(KEY_LEFT) && snake.dx == 0) { snake.dx = -1; snake.dy = 0; }
                else if (IsKeyDown(KEY_RIGHT) && snake.dx == 0) { snake.dx = 1; snake.dy = 0; }

                UpdateSnake();
                UpdateComputerSnake();
            }
        }

        DrawGame();
    }

    UnloadMusicStream(backgroundMusic);
    UnloadSound(eatSound);
    UnloadSound(gameOverSound);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}