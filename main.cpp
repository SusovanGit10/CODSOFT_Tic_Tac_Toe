#include <iostream>
using namespace std;

class TicTacToe {
private:
    char board[3][3];
    char currentPlayer;

    // Scoreboard
    int scoreX = 0;
    int scoreO = 0;
    int draws = 0;

public:
    // Constructor
    TicTacToe() {
        currentPlayer = 'X';
        initializeBoard();
    }

    // Initialize board
    void initializeBoard() {
        char ch = '1';
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                board[i][j] = ch++;
    }

    // Display UI + Board + Score
    void displayBoard() {
        cout << "\n=================================\n";
        cout << "        TIC TAC TOE GAME\n";
        cout << "=================================\n\n";

        for (int i = 0; i < 3; i++) {
            cout << " ";
            for (int j = 0; j < 3; j++) {
                cout << board[i][j];
                if (j < 2) cout << " | ";
            }
            cout << "\n";
            if (i < 2) cout << "---|---|---\n";
        }

        cout << "\n----------- SCOREBOARD -----------\n";
        cout << "Player X: " << scoreX 
             << " | Player O: " << scoreO 
             << " | Draws: " << draws << "\n";
        cout << "----------------------------------\n";
    }

    // Player move
    void playerMove() {
        int choice;

        while (true) {
            cout << "Player " << currentPlayer << ", enter position (1-9): ";
            cin >> choice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input! Enter a number.\n";
                continue;
            }

            if (choice < 1 || choice > 9) {
                cout << "Invalid position! Choose 1-9.\n";
                continue;
            }

            int row = (choice - 1) / 3;
            int col = (choice - 1) % 3;

            if (board[row][col] == 'X' || board[row][col] == 'O') {
                cout << "Cell already taken! Try again.\n";
                continue;
            }

            board[row][col] = currentPlayer;
            break;
        }
    }

    // Switch player
    void switchPlayer() {
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    // Check win
    bool checkWin() {
        for (int i = 0; i < 3; i++) {
            if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
                return true;

            if (board[0][i] == board[1][i] && board[1][i] == board[2][i])
                return true;
        }

        if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
            return true;

        if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
            return true;

        return false;
    }

    // Check draw
    bool checkDraw() {
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (board[i][j] != 'X' && board[i][j] != 'O')
                    return false;

        return true;
    }

    // Run one game
    void play() {
        initializeBoard();
        currentPlayer = 'X';

        while (true) {
            displayBoard();
            playerMove();

            if (checkWin()) {
                displayBoard();
                cout << "🎉 Player " << currentPlayer << " wins!\n";

                if (currentPlayer == 'X') scoreX++;
                else scoreO++;

                break;
            }

            if (checkDraw()) {
                displayBoard();
                cout << "🤝 It's a draw!\n";
                draws++;
                break;
            }

            switchPlayer();
        }
    }

    // Show final result
    void showFinalScore() {
        cout << "\n========== FINAL SCORE ==========\n";
        cout << "Player X: " << scoreX << "\n";
        cout << "Player O: " << scoreO << "\n";
        cout << "Draws   : " << draws << "\n";
        cout << "=================================\n";
    }
};

int main() {
    TicTacToe game;
    char choice;

    do {
        game.play();
        cout << "\nPlay again? (y/n): ";
        cin >> choice;
    } while (choice == 'y' || choice == 'Y');

    game.showFinalScore();

    cout << "Thanks for playing!\n";
    return 0;
}