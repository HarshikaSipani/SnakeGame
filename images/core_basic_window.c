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

typedef enum { FRUIT_RED, FRUIT_GREEN, FRUIT_BLUE, FRUIT_PURPLE } FruitType;

typedef struct {
    Point position;
    FruitType type;
    Color color;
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
bool gameOverSoundPlayed = false;

char playerName[50] = "";
HighScore highScores[MAX_SCORES];
int totalPlayers = 0;

Sound eatSound, gameOverSound;

bool PointsEqual(Point a, Point b) {
    return a.x == b.x && a.y == b.y;
}

void LoadSoundFiles() {
    eatSound = LoadSound("assets\eat.wav");
    gameOverSound = LoadSound("assets\gameover.wav");

    // Manual basic check
    if (!eatSound.frameCount || !gameOverSound.frameCount) {
        printf("Failed to load one or more sound files!\n");
        exit(1);
    }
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
    gameOverSoundPlayed = false;
    nameAddedToLeaderboard = false;
}

void SpawnFruits() {
    for (int i = 0; i < MAX_FRUITS; i++) {
        fruits[i].position.x = GetRandomValue(1, SCREEN_WIDTH / GRID_SIZE - 2);
        fruits[i].position.y = GetRandomValue(1, SCREEN_HEIGHT / GRID_SIZE - 2);
        int type = GetRandomValue(0, 3);
        fruits[i].type = (FruitType)type;
        fruits[i].color = (Color[]){RED, GREEN, BLUE, PURPLE}[type];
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
        highScores[totalPlayers].name[sizeof(highScores[totalPlayers].name) - 1] = '\0';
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
        return;
    }

    for (int i = 0; i < snake.length; i++) {
        if (PointsEqual(snake.segments[i], next)) {
            gameOver = true;
            return;
        }
    }

    for (int i = snake.length; i > 0; i--) {
        snake.segments[i] = snake.segments[i - 1];
    }
    snake.segments[0] = next;

    for (int i = 0; i < MAX_FRUITS; i++) {
        if (PointsEqual(snake.segments[0], fruits[i].position)) {
            score += (int[]){10, 5, 2, 15}[fruits[i].type];
            snake.length++;
            PlaySound(eatSound);
            fruits[i].position.x = GetRandomValue(1, SCREEN_WIDTH / GRID_SIZE - 2);
            fruits[i].position.y = GetRandomValue(1, SCREEN_HEIGHT / GRID_SIZE - 2);
        }
    }
}

void UpdateComputerSnake() {
    Point next = computerSnake.segments[0];
    switch (GetRandomValue(0, 3)) {
        case 0: next.y--; break;
        case 1: next.y++; break;
        case 2: next.x--; break;
        case 3: next.x++; break;
    }

    if (next.x <= 0 || next.y <= 0 || next.x >= SCREEN_WIDTH / GRID_SIZE - 1 || next.y >= SCREEN_HEIGHT / GRID_SIZE - 1) return;

    for (int i = 0; i < computerSnake.length; i++) {
        if (PointsEqual(computerSnake.segments[i], next)) return;
    }

    for (int i = computerSnake.length; i > 0; i--) {
        computerSnake.segments[i] = computerSnake.segments[i - 1];
    }

    computerSnake.segments[0] = next;

    for (int i = 0; i < snake.length; i++) {
        if (PointsEqual(computerSnake.segments[0], snake.segments[i])) {
            gameOver = true;
            return;
        }
    }
}

void DrawStartScreen() {
    ClearBackground(SKYBLUE);
    DrawText(" SNAKE GAME ", SCREEN_WIDTH / 2 - 180, 80, 50, DARKGREEN);
    DrawText("Enter your name:", SCREEN_WIDTH / 2 - 120, 160, 24, BLACK);
    DrawRectangle(SCREEN_WIDTH / 2 - 120, 190, 300, 30, WHITE);
    DrawText(playerName, SCREEN_WIDTH / 2 - 115, 195, 24, BLACK);
    DrawText("Press ENTER to Start | Press P to Pause", SCREEN_WIDTH / 2 - 200, 240, 20, DARKBLUE);
    DrawText("Instructions:", SCREEN_WIDTH / 2 - 100, 290, 24, MAROON);
    DrawText("Use arrow keys to move.", SCREEN_WIDTH / 2 - 100, 320, 20, BLACK);
    DrawText("Avoid walls, yourself, and the computer snake.", SCREEN_WIDTH / 2 - 100, 350, 20, BLACK);
    DrawText("Eat fruits to grow and score!", SCREEN_WIDTH / 2 - 100, 380, 20, BLACK);
    DrawText("Leaderboard (Top 3):", SCREEN_WIDTH / 2 - 100, 430, 24, DARKPURPLE);
    for (int i = 0; i < totalPlayers && i < 3; i++) {
        DrawText(TextFormat("%d. %s - %d", i + 1, highScores[i].name, highScores[i].score),
                 SCREEN_WIDTH / 2 - 100, 470 + i * 30, 22, DARKBLUE);
    }
}

void DrawGameOverScreen() {
    ClearBackground(LIGHTGRAY);
    DrawText(" GAME OVER ", SCREEN_WIDTH / 2 - 150, 100, 50, RED);
    DrawText(TextFormat("Score: %d", score), SCREEN_WIDTH / 2 - 70, 170, 24, BLACK);
    DrawText("Press ENTER to restart", SCREEN_WIDTH / 2 - 140, 210, 22, DARKGRAY);
    DrawText("Leaderboard (Top 3):", SCREEN_WIDTH / 2 - 100, 270, 24, DARKPURPLE);
    for (int i = 0; i < totalPlayers && i < 3; i++) {
        DrawText(TextFormat("%d. %s - %d", i + 1, highScores[i].name, highScores[i].score),
                 SCREEN_WIDTH / 2 - 100, 310 + i * 30, 22, DARKBLUE);
    }
}

void DrawGame() {
    ClearBackground(BLACK);
    for (int i = 0; i < SCREEN_WIDTH / GRID_SIZE; i++) {
        for (int j = 0; j < SCREEN_HEIGHT / GRID_SIZE; j++) {
            DrawRectangleLines(i * GRID_SIZE, j * GRID_SIZE, GRID_SIZE, GRID_SIZE, DARKGRAY);
        }
    }
    int borderThickness = 10;
    DrawRectangle(0, 0, SCREEN_WIDTH, borderThickness, BROWN);
    DrawRectangle(0, SCREEN_HEIGHT - borderThickness, SCREEN_WIDTH, borderThickness, BROWN);
    DrawRectangle(0, 0, borderThickness, SCREEN_HEIGHT, BROWN);
    DrawRectangle(SCREEN_WIDTH - borderThickness, 0, borderThickness, SCREEN_HEIGHT, BROWN);

    for (int i = 0; i < snake.length; i++) {
        DrawRectangle(snake.segments[i].x * GRID_SIZE, snake.segments[i].y * GRID_SIZE,
                      GRID_SIZE, GRID_SIZE, (i == 0) ? GREEN : DARKGREEN);
    }
    for (int i = 0; i < computerSnake.length; i++) {
        DrawRectangle(computerSnake.segments[i].x * GRID_SIZE, computerSnake.segments[i].y * GRID_SIZE,
                      GRID_SIZE, GRID_SIZE, (i == 0) ? BLUE : DARKBLUE);
    }
    for (int i = 0; i < MAX_FRUITS; i++) {
        DrawCircle(fruits[i].position.x * GRID_SIZE + GRID_SIZE / 2,
                   fruits[i].position.y * GRID_SIZE + GRID_SIZE / 2,
                   GRID_SIZE / 2, fruits[i].color);
    }

    DrawText(TextFormat("Score: %d", score), 10, 10, 20, YELLOW);
    if (totalPlayers > 0)
        DrawText(TextFormat("High Score: %d", highScores[0].score), SCREEN_WIDTH - 250, 10, 20, ORANGE);
}

int main() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Snake Game");
    InitAudioDevice();
    SetTargetFPS(15);
    LoadHighScores();
    LoadSoundFiles();

    while (!WindowShouldClose()) {
        BeginDrawing();

        if (IsKeyPressed(KEY_P)) isPaused = !isPaused;

        if (isPaused) {
            ClearBackground(BLACK);
            DrawText("PAUSED", SCREEN_WIDTH / 2 - 50, 10, 20, RED);
        } else if (startScreen) {
            DrawStartScreen();
            if (IsKeyPressed(KEY_ENTER) && strlen(playerName) > 0) {
                isNameEntered = true;
                startScreen = false;
                ResetGame();
                SpawnFruits();
            }
        } else if (gameOver) {
            if (!gameOverSoundPlayed) {
                PlaySound(gameOverSound);
                UpdateHighScores();
                gameOverSoundPlayed = true;
            }
            DrawGameOverScreen();
            if (IsKeyPressed(KEY_ENTER)) {
                ResetGame();
                SpawnFruits();
                startScreen = true;
                strcpy(playerName, "");
                isNameEntered = false;
            }
        } else {
            UpdateSnake();
            UpdateComputerSnake();
            DrawGame();
        }

        EndDrawing();
    }

    CloseAudioDevice();
    CloseWindow();
    return 0;
}
