#include <stdio.h>
#include<stdlib.h>

// 3x3 Board
char board[3][3];

// Function declarations
void displayBoard();  // function declarations of 5 functions.
void resetBoard();
void markBoard(int choice, char mark);
int checkWinner();
int isDraw();

int main() {
    char player1[30], player2[30];
    int choice, playerTurn = 1;
    char mark;

    printf("\n=== TIC TAC TOE GAME ===\n");
    printf("Enter Player 1 Name: ");
    scanf("%s", player1);
    printf("Enter Player 2 Name: ");
    scanf("%s", player2);

    resetBoard();

    while (1) {
        displayBoard();

        // Set player mark
        mark = (playerTurn % 2 != 0) ? 'X' : 'O';

        printf("\n%s's turn (%c): ", (playerTurn % 2 != 0) ? player1 : player2, mark);
        scanf("%d", &choice);

        if (choice < 1 || choice > 9) {
            printf("Invalid move! Choose between 1–9.\n");
            continue;
        }

        // Determine row and column from choice
        int row = (choice - 1) / 3;
        int col = (choice - 1) % 3;

        // Check if cell already taken
        if (board[row][col] == 'X' || board[row][col] == 'O') {
            printf("Spot already taken! Choose another.\n");
            continue;
        }

        // Mark the board
        markBoard(choice, mark);

        // Check for win
        if (checkWinner()) {
            displayBoard();
            printf("\n?? %s wins the game! ??\n", (playerTurn % 2 != 0) ? player1 : player2);
            break;
        }

        // Check for draw
        if (isDraw()) {
            displayBoard();
            printf("\nIt's a draw!\n");
            break;
        }

        playerTurn++;
    }

    printf("\nThanks for playing!\n");
    return 0;
}

// --------------------------------------------
// Display the board
// --------------------------------------------
void displayBoard() {
    system("cls"); // clears screen on Windows/Linux
    printf("\nCurrent Board:\n\n");
    for (int i = 0; i < 3; i++) {
        printf(" %c | %c | %c ", board[i][0], board[i][1], board[i][2]);
        if (i != 2)
            printf("\n---|---|---\n");
    }
    printf("\n");
}

// --------------------------------------------
// Reset the board to initial state
// --------------------------------------------
void resetBoard() {
    char start = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = start++;
        }
    }
}

// --------------------------------------------
// Mark the chosen cell
// --------------------------------------------
void markBoard(int choice, char mark) {
    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;
    board[row][col] = mark;
}

// --------------------------------------------
// Check if someone won
// --------------------------------------------
int checkWinner() {
    for (int i = 0; i < 3; i++) {
        if (board[i][0]==board[i][1] && board[i][1]==board[i][2])
            return 1; // row win
        if (board[0][i]==board[1][i] && board[1][i]==board[2][i])
            return 1; // column win
    }
    if (board[0][0]==board[1][1] && board[1][1]==board[2][2])
        return 1; // diagonal win
    if (board[0][2]==board[1][1] && board[1][1]==board[2][0])
        return 1; // anti-diagonal win
    return 0;
}

// --------------------------------------------
// Check if the board is full (draw)
// --------------------------------------------
int isDraw() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != 'X' && board[i][j] != 'O')
                return 0; // still empty spots
        }
    }
    return 1; // all filled — draw
}
