#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

char board[3][3];

void resetBoard() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = ' ';
}

void display() {
    cout << "\n  1 2 3" << endl;
    for (int i = 0; i < 3; i++) {
        cout << i + 1;
        for (int j = 0; j < 3; j++)
            cout << "|" << board[i][j];
        cout << "|" << endl;
    }
}

bool checkWin(char p) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == p && board[i][1] == p && board[i][2] == p) return true;
        if (board[0][i] == p && board[1][i] == p && board[2][i] == p) return true;
    }
    return (board[0][0] == p && board[1][1] == p && board[2][2] == p)
        || (board[0][2] == p && board[1][1] == p && board[2][0] == p);
}

void computerMove() {
    char targets[2] = {'O', 'X'};
    for (char p : targets) {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = p;
                    if (checkWin(p)) {
                        board[i][j] = 'O';
                        return;
                    }
                    board[i][j] = ' ';
                }
            }
        }
    }
    int r, c;
    do {
        r = rand() % 3;
        c = rand() % 3;
    } while (board[r][c] != ' ');
    board[r][c] = 'O';
}

int main() {
    srand(time(0));
    int playerWins = 0, compWins = 0, draws = 0;
    char playAgain;

    do {
        resetBoard();
        char turn = 'X';
        int r, c, moves = 0;
        bool gameOver = false;

        while (moves < 9 && !gameOver) {
            display();
            if (turn == 'X') {
                cout << "Your turn (X), row col: ";
                cin >> r >> c; r--; c--;
                if (r >= 0 && r < 3 && c >= 0 && c < 3 && board[r][c] == ' ') {
                    board[r][c] = 'X';
                } else {
                    cout << "invalid move.\n";
                    continue;
                }
            } else {
                cout << "Computer (O) is moving...\n";
                computerMove();
            }

            if (checkWin(turn)) {
                display();
                if (turn == 'X') {
                    cout << "you win\n";
                    playerWins++;
                } else {
                    cout << "computer wins, skill issue\n";
                    compWins++;
                }
                gameOver = true;
            } else {
                turn = (turn == 'X') ? 'O' : 'X';
                moves++;
            }
        }

        if (!gameOver) {
            display();
            cout << "draw\n";
            draws++;
        }

        cout << "\n--- leaderboard ---\n";
        cout << "you: " << playerWins << " | computer: " << compWins << " | draws: " << draws << "\n";
        cout << "play again? (y/n): ";
        cin >> playAgain;

    } while (playAgain == 'y' || playAgain == 'Y');

    cout << "thanks for playing\n";
    return 0;
}
