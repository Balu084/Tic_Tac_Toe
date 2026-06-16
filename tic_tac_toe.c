#include <stdio.h>

int checkWin(char board[3][3], char player) {
    int row, col;

    /* Check rows */
    for (row = 0; row < 3; row++) {
        if (board[row][0] == player &&
            board[row][1] == player &&
            board[row][2] == player) {
            return 1;
        }
    }

    /* Check columns */
    for (col = 0; col < 3; col++) {
        if (board[0][col] == player &&
            board[1][col] == player &&
            board[2][col] == player) {
            return 1;
        }
    }

    /* Check diagonals */
    if (board[0][0] == player &&
        board[1][1] == player &&
        board[2][2] == player) {
        return 1;
    }

    if (board[0][2] == player &&
        board[1][1] == player &&
        board[2][0] == player) {
        return 1;
    }

    return 0;
}

void displayBoard(char board[3][3]) {
    int row, col;

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 3; col++) {
            printf(" %c", board[row][col]);

            if (col < 2) {
                printf(" |");
            }
        }

        printf("\n");

        if (row < 2) {
            printf("---+---+---\n");
        }
    }
}

int isBoardFull(char board[3][3]) {
    int row, col;

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 3; col++) {
            if (board[row][col] == ' ') {
                return 0;
            }
        }
    }

    return 1;
}

int main() {
    char board[3][3] = {
        {' ', ' ', ' '},
        {' ', ' ', ' '},
        {' ', ' ', ' '}
    };

    char currentPlayer = 'X';
    int gameOver = 0;

    while (!gameOver) {
        int row, col;

        displayBoard(board);

        printf("Player %c enter row and column (0-2): ", currentPlayer);

        if (scanf("%d %d", &row, &col) != 2) {
            printf("Invalid input. Please enter numbers only.\n");

            while (getchar() != '\n');   // clear input buffer
            continue;
        }

        if (row >= 0 && row < 3 &&
            col >= 0 && col < 3 &&
            board[row][col] == ' ') {

            board[row][col] = currentPlayer;

            if (checkWin(board, currentPlayer)) {
                displayBoard(board);
                printf("Player %c wins!\n", currentPlayer);
                gameOver = 1;
            }
            else if (isBoardFull(board)) {
                displayBoard(board);
                printf("Game ended in a draw!\n");
                gameOver = 1;
            }
            else {
                if (currentPlayer == 'X')
                    currentPlayer = 'O';
                else
                    currentPlayer = 'X';
            }
        }
        else {
            printf("Invalid move. Try again!\n");
        }

        while (getchar() != '\n');   // clear input buffer
    }

    return 0;
}