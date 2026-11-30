#include "Move Generation/move.h"
#include <array>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>

// Converts a 0-63 board index to algebraic notation (e.g., 52 -> "e2", 0 -> "a8")
std::string Translate(int num) {
    char file = 'a' + (num % 8);
    char rank = '8' - (num / 8);
    return std::string{file, rank};
}

void printBoard(const std::array<char, 64>& board) {
    std::cout << "\n  a b c d e f g h\n";
    for (int row = 0; row < 8; row++) {
        std::cout << (8 - row) << " ";
        for (int col = 0; col < 8; col++) {
            std::cout << board[row * 8 + col] << " ";
        }
        std::cout << (8 - row) << "\n";
    }
    std::cout << "  a b c d e f g h\n\n";
}

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    std::array<char, 64> board{
        'r','n','b','q','k','b','n','r',
        'p','p','p','p','p','p','p','p',
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        'P','P','P','P','P','P','P','P',
        'R','N','B','Q','K','B','N','R'
    };

    char turn = 'W';
    const int maxPlies = 100;

    printBoard(board);

    for (int ply = 1; ply <= maxPlies; ply++) {
        std::vector<Move> legalMoves = generateLegalMoves(board, turn);

        if (legalMoves.empty()) {
            if (isInCheck(board, turn)) {
                std::cout << "Checkmate! " << (turn == 'W' ? "Black" : "White") << " wins.\n";
            } else {
                std::cout << "Stalemate! Draw.\n";
            }
            break;
        }

        Move chosen = legalMoves[std::rand() % legalMoves.size()];
        makeMove(board, chosen);

        std::cout << "Move " << ply << " (" << (turn == 'W' ? "White" : "Black") << "): "
                  << Translate(chosen.from) << Translate(chosen.to) << "\n";
        printBoard(board);

        turn = (turn == 'W') ? 'B' : 'W';
    }

    return EXIT_SUCCESS;
}
