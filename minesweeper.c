#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 10
#define MAX_MOVES 100

char board[MAX_SIZE][MAX_SIZE];

int move_rows[MAX_MOVES];
int move_cols[MAX_MOVES];
int move_top = 0;

void push(int row, int col) {
    if (move_top < MAX_MOVES) {
        move_rows[move_top] = row;
        move_cols[move_top] = col;
        move_top++;
    }
}

void pop() {
    if (move_top > 0)
        move_top--;
}

int isEmpty() {
    return move_top == 0;
}

void initialBoard(int N) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            board[i][j] = '#';
}

void saveMap(int N) {
    FILE *file = fopen("map.txt", "w");
    if (file == NULL) {
        printf("map.txt can't be created!\n");
        return;
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            fprintf(file, "%c ", board[i][j]);
        }
        fprintf(file, "\n");
    }
    fclose(file);
}

void placeMines(int N) {
    int minMines = (N * N) / 10;
    int maxMines = (N * N) / 3;
    int totalMines = (rand() % (maxMines - minMines + 1) + minMines);
    int i = 0;
    while (i < totalMines) {
        int row = rand() % N;
        int col = rand() % N;
        if (board[row][col] != 'X') {
            board[row][col] = 'X';
            i++;
        }
    }
    saveMap(N);
}

void printBoard(int N, int revealMines) {
    printf("  ");
    for (int i = 0; i < N; i++)
        printf("%d ", i);
    printf("\n");

    for (int i = 0; i < N; i++) {
        printf("%d ", i);
        for (int j = 0; j < N; j++) {
            if (board[i][j] == '#' || board[i][j] == 'X') {
                if (revealMines && board[i][j] == 'X') {
                    printf("X ");
                } else {
                    printf("# ");
                }
            } else {
                printf("%c ", board[i][j]);
            }
        }
        printf("\n");
    }
}

int mineController(int row, int col, int N) {
    int mineCount = 0;
    for (int i = -1; i <= 1; i++)
        for (int j = -1; j <= 1; j++) {
            int newRow = row + i;
            int newCol = col + j;
            if (newRow >= 0 && newRow < N && newCol >= 0 && newCol < N)
                if (board[newRow][newCol] == 'X')
                    mineCount++;
        }
    return mineCount;
}

void openCell(int row, int col, int N) {
    if (board[row][col] != '#') return;
    int mineCount = mineController(row, col, N);
    board[row][col] = mineCount + '0';
    if (mineCount == 0) {
        for (int i = -1; i <= 1; i++)
            for (int j = -1; j <= 1; j++) {
                int newRow = row + i;
                int newCol = col + j;
                if (newRow >= 0 && newRow < N && newCol >= 0 && newCol < N)
                    openCell(newRow, newCol, N);
            }
    }
}

void resetBoardToPreviousMoves(int N) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (board[i][j] != 'X')
                board[i][j] = '#';
    for (int i = 0; i < move_top; i++)
        openCell(move_rows[i], move_cols[i], N);
}

void undoMove(int N) {
    if (isEmpty()) {
        printf("Stack is empty!\n");
        return;
    }
    pop();
    resetBoardToPreviousMoves(N);
    printf("Undo is successful!\n");
}

void saveMoves() {
    FILE *file = fopen("moves.txt", "w");
    if (file == NULL) {
        printf("moves.txt can't be created!\n");
        return;
    }
    fprintf(file, "---- Game Moves ----\n");
    for (int i = 0; i < move_top; i++)
        fprintf(file, "Move %d: (Row %d , Col %d)\n", i + 1, move_rows[i], move_cols[i]);
    fprintf(file, "\nTotal move: %d\n", move_top);
    fclose(file);
}

int checkWin(int N) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (board[i][j] == '#' && board[i][j] != 'X')
                return 0;
    return 1;
}

void getPlayerMove(int N) {
    int row, col;
    char input[20];
    printf("Enter your move (row col) or 'undo': ");
    fgets(input, sizeof(input), stdin);

    if (strcmp(input, "undo\n") == 0) {
        undoMove(N);
        return;
    }

    if (sscanf(input, "%d %d", &row, &col) != 2) {
        printf("Invalid input. Please enter two numbers.\n");
        return;
    }

    if (row < 0 || row >= N || col < 0 || col >= N) {
        printf("Invalid move! Please enter values between 0 and %d.\n", N - 1);
        return;
    }

    if (board[row][col] == 'X') {
        printBoard(N, 1);
        printf("BOOM! You hit a mine. Game Over.\n");
        saveMoves();
        exit(0);
    }

    push(row, col);
    openCell(row, col, N);

    if (checkWin(N)) {
        printBoard(N, 1);
        printf("Congratulations! You cleared all safe cells. You win!\n");
        saveMoves();
        exit(0);
    }
}

void playGame(int N) {
    while (1) {
        printBoard(N, 0);
        getPlayerMove(N);
    }
}

int main() {
    srand(time(NULL));
    int N = (rand() % 9) + 2;
    printf("Randomize N : %d\n", N);

    initialBoard(N);
    placeMines(N);
    playGame(N);

    return 0;
}

