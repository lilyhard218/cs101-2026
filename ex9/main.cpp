#include <cstdlib>
#include <iostream>
#include <limits>

using namespace std;

class TicTacToe {
private:
    char board[3][3];
    int currentPlayer;  // 1 for Player 1 (X), 2 for Player 2 (O)
    int moveCount;

    char getSymbol(int player) const {
        return (player == 1) ? 'X' : 'O';
    }

    void printCell(int row, int col) const {
        char ch = board[row][col];
        if (ch == ' ') {
            int pos = row * 3 + col + 1;
            cout << "  " << pos << "  ";
        } else {
            cout << "  " << ch << "  ";
        }
    }

    void printHorizontalBar() const {
        const char block = static_cast<char>(219); 
        for (int i = 0; i < 20; ++i) {
            cout << block;
        }
        cout << "\n";
    }

    void printBoardRow(int row) const {
        const char block = static_cast<char>(219);
        for (int subRow = 0; subRow < 3; ++subRow) {
            for (int col = 0; col < 3; ++col) {
                if (subRow == 1) {
                    printCell(row, col);
                } else {
                    cout << "     ";
                }
                if (col < 2) {
                    cout << block << block;
                }
            }
            cout << "\n";
        }
    }

    bool isValidMove(int pos, int& row, int& col) const {
        if (pos < 1 || pos > 9) {
            return false;
        }
        row = (pos - 1) / 3;
        col = (pos - 1) % 3;
        return board[row][col] == ' ';
    }

    bool checkWin(char sym) const {
        for (int i = 0; i < 3; ++i) {
            if (board[i][0] == sym && board[i][1] == sym && board[i][2] == sym) {
                return true;
            }
            if (board[0][i] == sym && board[1][i] == sym && board[2][i] == sym) {
                return true;
            }
        }
        if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) {
            return true;
        }
        if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym) {
            return true;
        }
        return false;
    }

    void clearScreen() const {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

public:
    TicTacToe() : currentPlayer(1), moveCount(0) {
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                board[r][c] = ' ';
            }
        }
    }

    void displayBoard() const {
        clearScreen();
        cout << "-- Tic Tac Toe -- CSIE@CGU\n";
        cout << "Player 1 (X) - Player 2 (O)\n\n";

        printBoardRow(0);
        printHorizontalBar();
        printBoardRow(1);
        printHorizontalBar();
        printBoardRow(2);
        cout << "\n";
    }

    void play() {
        while (true) {
            displayBoard();
            int pos = 0;
            int row = -1;
            int col = -1;

            cout << "Player " << currentPlayer << ", 請輸入『1~9』的數字:";
            while (!(cin >> pos) || !isValidMove(pos, row, col)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                displayBoard();
                cout << "Player " << currentPlayer << ", 請輸入『1~9』的數字:";
                cout << "\n請重新輸入下一步！\n";
                cout << "Player " << currentPlayer << ", 請輸入『1~9』的數字:";
            }

            char sym = getSymbol(currentPlayer);
            board[row][col] = sym;
            ++moveCount;

            if (checkWin(sym)) {
                displayBoard();
                cout << "==>Player " << currentPlayer << " win\n";
                break;
            }

            if (moveCount == 9) {
                displayBoard();
                cout << "==>Game draw\n";
                break;
            }

            currentPlayer = (currentPlayer == 1) ? 2 : 1;
        }
    }
};

int main() {
    TicTacToe game;
    game.play();
    return 0;
}
