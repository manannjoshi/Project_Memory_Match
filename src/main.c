#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void clearScreen() {
    system("cls");
}

void waitEnter() {
    printf("Press Enter to continue...");
    getchar();
    getchar();
}

void printBoard(int size, char board[][4]) {
    printf("\n   ");
    for (int col = 0; col < size; col++) {
        printf("  %d ", col + 1);
    }
    printf("\n   +");
    for (int col = 0; col < size; col++) {
        printf("---+");
    }
    printf("\n");

    for (int row = 0; row < size; row++) {
        printf(" %d |", row + 1);
        for (int col = 0; col < size; col++) {
            printf(" %c |", board[row][col]);
        }
        printf("\n   +");
        for (int col = 0; col < size; col++) {
            printf("---+");
        }
        printf("\n");
    }
    printf("\n");
}

void setupBoard(int size, char ans[][4], char board[][4]) {
    int totalCells = size * size;
    char pool[16];
    int idx = 0;

    if (size == 3) {
        char easyPool[9] = {'1', '1', '2', '2', '3', '3', '4', '4', '9'};
        for (int i = 0; i < 9; i++) {
            pool[i] = easyPool[i];
        }
    } else {
        for (int pair = 1; pair <= 8; pair++) {
            char ch = '0' + pair;
            pool[idx++] = ch;
            pool[idx++] = ch;
        }
    }

    for (int i = 0; i < totalCells; i++) {
        int r = rand() % totalCells;
        char temp = pool[i];
        pool[i] = pool[r];
        pool[r] = temp;
    }

    idx = 0;
    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size; col++) {
            ans[row][col] = pool[idx++];
            board[row][col] = '*';
        }
    }
}

int isValidPick(int size, char board[][4], int row, int col) {
    if (row < 0 || row >= size || col < 0 || col >= size) {
        printf("Out of range! Pick between 1 and %d.\n", size);
        return 0;
    }
    if (board[row][col] != '*') {
        printf("Already open! Pick a '*' spot.\n");
        return 0;
    }
    return 1;
}

int playGame(int size, int bestMoves) {
    int totalPairs;
    int pairsFound = 0;
    int moves = 0;
    int r1, c1, r2, c2;
    char ans[4][4];
    char board[4][4];

    if (size == 3) {
        totalPairs = 4;
    } else {
        totalPairs = 8;
    }

    setupBoard(size, ans, board);

    while (pairsFound < totalPairs) {
        clearScreen();
        printf("=== MEMORY MATCH (%dx%d) ===\n", size, size);
        printf("Pairs: %d/%d | Moves: %d", pairsFound, totalPairs, moves);
        if (bestMoves > 0) {
            printf(" | Best: %d moves", bestMoves);
        }
        printf("\n");
        printBoard(size, board);

        printf("Pick 1st card (row col, 1-%d): ", size);
        scanf("%d %d", &r1, &c1);
        r1--;
        c1--;

        if (!isValidPick(size, board, r1, c1)) {
            waitEnter();
            continue;
        }

        board[r1][c1] = ans[r1][c1];
        clearScreen();
        printf("=== MEMORY MATCH (%dx%d) ===\n", size, size);
        printf("Pairs: %d/%d | Moves: %d\n", pairsFound, totalPairs, moves);
        printBoard(size, board);

        printf("Pick 2nd card (row col, 1-%d): ", size);
        scanf("%d %d", &r2, &c2);
        r2--;
        c2--;

        if (!isValidPick(size, board, r2, c2)) {
            board[r1][c1] = '*';
            waitEnter();
            continue;
        }

        board[r2][c2] = ans[r2][c2];
        moves++;

        clearScreen();
        printf("=== MEMORY MATCH (%dx%d) ===\n", size, size);
        if (ans[r1][c1] == ans[r2][c2]) {
            printf("Match found!\n");
            pairsFound++;
        } else {
            printf("Not a match.\n");
        }
        printf("Pairs: %d/%d | Moves: %d\n", pairsFound, totalPairs, moves);
        printBoard(size, board);
        waitEnter();

        if (ans[r1][c1] != ans[r2][c2]) {
            board[r1][c1] = '*';
            board[r2][c2] = '*';
        }
    }

    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size; col++) {
            board[row][col] = ans[row][col];
        }
    }

    clearScreen();
    printf("=== YOU WIN! (%dx%d) ===\n", size, size);
    printf("Moves taken: %d\n", moves);
    printBoard(size, board);

    return moves;
}

int main() {
    int choice = 0;
    int bestEasy = 0;
    int bestHard = 0;

    srand(time(NULL));

    while (1) {
        clearScreen();
        printf("==============================\n");
        printf("        MEMORY MATCH\n");
        printf("==============================\n");
        printf("1. Easy   (3x3 grid - 4 pairs)\n");
        printf("2. Hard   (4x4 grid - 8 pairs)\n");
        printf("3. Best Scores\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int moves = playGame(3, bestEasy);
            if (bestEasy == 0 || moves < bestEasy) {
                bestEasy = moves;
            }
            waitEnter();
        } else if (choice == 2) {
            int moves = playGame(4, bestHard);
            if (bestHard == 0 || moves < bestHard) {
                bestHard = moves;
            }
            waitEnter();
        } else if (choice == 3) {
            clearScreen();
            printf("=== BEST SCORES (FEWEST MOVES) ===\n");
            if (bestEasy == 0) {
                printf("Easy (3x3): No game won yet\n");
            } else {
                printf("Easy (3x3): %d moves\n", bestEasy);
            }
            if (bestHard == 0) {
                printf("Hard (4x4): No game won yet\n");
            } else {
                printf("Hard (4x4): %d moves\n", bestHard);
            }
            printf("\n");
            waitEnter();
        } else if (choice == 4) {
            printf("Thanks for playing!\n");
            break;
        } else {
            printf("Pick 1, 2, 3, or 4.\n");
            waitEnter();
        }
    }

    return 0;
}