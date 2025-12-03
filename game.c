#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>
#include <mmsystem.h>

#pragma comment(lib, "winmm.lib")

/* ---- FAST SCREEN CLEAR (no flicker) ---- */
void clear_screen_fast() {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos = {0, 0};
    SetConsoleCursorPosition(h, pos);
}

/* ---- GLOBAL FILE FOR HIGH SCORE ---- */
const char *HIGHSCORE_FILE = "highscore.txt";

/* ---- READ HIGH SCORE ---- */
int getHighScore() {
    FILE *fp = fopen(HIGHSCORE_FILE, "r");
    if (!fp) return 0;
    int hs = 0;
    fscanf(fp, "%d", &hs);
    fclose(fp);
    return hs;
}

/* ---- SAVE NEW HIGH SCORE ---- */
void saveHighScore(int score) {
    FILE *fp = fopen(HIGHSCORE_FILE, "w");
    if (!fp) return;
    fprintf(fp, "%d", score);
    fclose(fp);
}

/* ---- DRAW MENU ---- */
void menu() {
    system("cls");
    system("color 4F");

    printf("\n\n");
    printf("=====================================\n");
    printf("           CAR DODGE GAME           \n");
    printf("=====================================\n");
    printf("  1. Start Game\n");
    printf("  2. High Score\n");
    printf("  3. Exit\n");
    printf("=====================================\n");
    printf("Choose an option: ");
}

/* ---- SHOW HIGH SCORE SCREEN ---- */
void showHighScore() {
    system("cls");
    printf("\n\n========== HIGH SCORE ==========\n");
    printf(" High Score: %d\n", getHighScore());
    printf("=================================\n");
    printf("Press any key to return to menu...");
    getch();
}

/* ---- MAIN GAME FUNCTION ---- */
int startGame() {
    PlaySound(TEXT("bg.wav"), NULL, SND_ASYNC | SND_LOOP);

    srand(time(0));
    system("cls");

    int x = 1;                          // Player position
    int step = 0;                       // Obstacle vertical
    int obstaclePos = rand() % 3;       // Lane
    int score = 0;                      // Score

    while (1) {

        // INPUT
        if (_kbhit()) {
            char ch = getch();
            if (ch == 75 && x > 0) x--; // Left arrow
            if (ch == 77 && x < 2) x++; // Right arrow
        }

        clear_screen_fast();

        printf("Score: %d\n", score);
        printf("|--- --- ---|\n");

        // DRAW OBSTACLES
        for (int i = 0; i < 10; i++) {
            if (i == step) {
                if (obstaclePos == 0)
                    printf("| %c        |\n", 1);
                else if (obstaclePos == 1)
                    printf("|     %c    |\n", 1);
                else
                    printf("|        %c |\n", 1);
            } else {
                printf("|           |\n");
            }
        }

        // DRAW PLAYER
        if (x == 0)
            printf("| %c         |\n", 6);
        else if (x == 1)
            printf("|     %c     |\n", 6);
        else
            printf("|        %c  |\n", 6);

        // COLLISION DETECT
        if (step == 10 && x == obstaclePos) {
            PlaySound(NULL, NULL, 0);
            PlaySound(TEXT("impact.wav"), NULL, SND_ASYNC);
            Sleep(1400);

            printf("\nGAME OVER!\nYour Score: %d\n", score);

            // Update high score
            int hs = getHighScore();
            if (score > hs) {
                printf("NEW HIGH SCORE!\n");
                saveHighScore(score);
            }

            printf("Press R to Replay or any other key for Menu...");
            char c = getch();
            if (c == 'r' || c == 'R')
                return 1;  // replay
            else
                return 0;  // go back to menu
        }

        Sleep(110);

        // Move obstacle
        step++;

        // Reset when bottom reached
        if (step > 10) {
            step = 0;
            obstaclePos = rand() % 3;
            score++;  // survived = +1 point
        }
    }
}

int main() {

    while (1) {
        menu();
        char choice = getch();

        if (choice == '1') {
            while (startGame()) { }   
        }
        else if (choice == '2') {
            showHighScore();
        }
        else if (choice == '3') {
            return 0;
        }
    }
}
