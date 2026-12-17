#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>
#include <thread>

class TicTacToe {
public:
    TicTacToe() : currentPlayer_(1) {
        for (int i = 0; i < kCells; ++i) {
            board_[i] = static_cast<char>('1' + i);
        }
    }

    void play() {
        std::string errorMessage;
        while (true) {
            drawBoard();
            if (!errorMessage.empty()) {
                std::cout << errorMessage << std::endl;
                errorMessage.clear();
            }
            std::cout << "Player " << currentPlayer_
                      << ", 請輸入『1~9』的數字: ";

            int move = 0;
            if (!readMove(move) || !isValidMove(move)) {
                // Show the error briefly, then redraw the board.
                std::cout << "請重新輸入下一步" << std::endl;
                std::this_thread::sleep_for(std::chrono::seconds(1));
                continue;
            }

            board_[move - 1] = currentSymbol();

            if (hasWinner()) {
                drawBoard();
                std::cout << "==>Player " << currentPlayer_ << " win"
                          << std::endl;
                return;
            }
            if (isDraw()) {
                drawBoard();
                std::cout << "==>Game draw" << std::endl;
                return;
            }
            switchPlayer();
        }
    }

private:
    static const int kCells = 9;

    char board_[kCells];
    int currentPlayer_;  

    char currentSymbol() const { return currentPlayer_ == 1 ? 'X' : 'O'; }

    void switchPlayer() { currentPlayer_ = (currentPlayer_ == 1) ? 2 : 1; }

    static bool readMove(int &move) {
        std::string line;
        if (!std::getline(std::cin, line)) {
            std::exit(0);  
        }
        if (line.size() != 1 || line[0] < '0' || line[0] > '9') {
            return false;
        }
        move = line[0] - '0';
        return true;
    }

    bool isValidMove(int move) const {
        if (move < 1 || move > kCells) {
            return false;
        }
        char cell = board_[move - 1];
        return cell != 'X' && cell != 'O';
    }

    bool hasWinner() const {
        static const int lines[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8},  
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8},  
            {0, 4, 8}, {2, 4, 6} 
        };
        for (const auto &line : lines) {
            if (board_[line[0]] == board_[line[1]] &&
                board_[line[1]] == board_[line[2]]) {
                return true;
            }
        }
        return false;
    }

    bool isDraw() const {
        for (int i = 0; i < kCells; ++i) {
            if (board_[i] != 'X' && board_[i] != 'O') {
                return false;
            }
        }
        return true;
    }

    void drawRow(int row) const {
        int base = row * 3;
        std::cout << "     |     |\n";
        std::cout << "  " << board_[base] << "  |  " << board_[base + 1]
                  << "  |  " << board_[base + 2] << "\n";
    }

    void drawBoard() const {
        std::cout << "\033[2J\033[H";
        std::cout << "-- Tic Tac Toe -- CSIE@CGU\n";
        std::cout << "Player 1 (X)  -  Player 2 (O)\n\n";

        drawRow(0);
        std::cout << "_____|_____|_____\n";
        drawRow(1);
        std::cout << "_____|_____|_____\n";
        drawRow(2);
        std::cout << "     |     |\n\n";
    }
};

int main() {
    TicTacToe game;
    game.play();
    return 0;
}
