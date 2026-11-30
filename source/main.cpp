#include "Move Generation/move.h"
#include "UCI/uci.h"
#include <array>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>

void printBoard(const std::array<char, 64>& board) {
    std::cout << "\n  a b c d e f g h\n";
    for (int r = 0; r < 8; r++) {
        std::cout << 8 - r << " ";
        for (int c = 0; c < 8; c++) {
            std::cout << board[r * 8 + c] << " ";
        }
        std::cout << 8 - r << "\n";
    }
    std::cout << "  a b c d e f g h\n\n";
}

Move askMove(const std::vector<Move>& moves) {
    std::string input;
    while (true) {
        std::cout << "Your move (e.g. e2e4, or quit): ";
        std::cin >> input;

        if (!std::cin || input == "quit") {
            return {-1, -1};
        }
        if (input.size() != 4) {
            std::cout << "Use 4 chars like e2e4.\n";
            continue;
        }
        int from = toIndex(input[0], input[1]);
        int to = toIndex(input[2], input[3]);
        for (Move m : moves) {
            if (m.from == from && m.to == to) {
                return m;
            }
        }
        std::cout << "Illegal move.\n";
    }
}

bool isDraw(const std::array<char, 64>& board) {
    int minor = 0;
    for (int i = 0; i < 64; i++) {
        char p = board[i];
        if (p == '.' || p == 'K' || p == 'k') continue;
        if (p == 'N' || p == 'n' || p == 'B' || p == 'b') {
            minor++;
        } else {
            return false;
        }
    }
    return minor <= 1; 
}

int runCLI(int mode = 0) {
    std::array<char, 64> board = {
        'r','n','b','q','k','b','n','r',
        'p','p','p','p','p','p','p','p',
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        'P','P','P','P','P','P','P','P',
        'R','N','B','Q','K','B','N','R'
    };

    if (mode == 0) {
        std::cout << "1. Play vs Aria (Human vs Engine)\n2. Auto Play (Engine vs Engine)\nMode: ";
        if (!(std::cin >> mode)) return 0;
    }

    char player = 'W';
    int limit = 100;
    if (mode == 1) {
        std::cout << "Side (W/B): ";
        std::cin >> player;
        if (player == 'b') player = 'B';
        if (player != 'B') player = 'W';
    } else {
        std::cout << "Max moves: ";
        std::cin >> limit;
        if (limit <= 0) limit = 100;
    }
    char turn = 'W';
    int ply = 1;
    printBoard(board);
    while (true) {
        if (mode == 2 && ply > limit) {
            std::cout << "Draw (move limit reached).\n";
            break;
        }
        std::vector<Move> moves = generateLegalMoves(board, turn);
        if (moves.empty()) {
            if (isInCheck(board, turn)) {
                std::cout << "Checkmate! " << (turn == 'W' ? "Black" : "White") << " wins.\n";
            } else {
                std::cout << "Stalemate!\n";
            }
            break;
        }
        Move move;
        if (mode == 1 && turn == player) {
            move = askMove(moves);
            if (move.from == -1) {
                break;
            }
        } else {
            move = findBestMove(board, moves, turn);
            std::cout << "Move " << ply << " (" << turn << "): "
                      << toSquare(move.from) << toSquare(move.to) << "\n";
        }
        makeMove(board, move);
        std::cout << "Eval : " << eval(board) << std::endl;
        printBoard(board);
        if (isDraw(board)) {
            std::cout << "Draw (insufficient material).\n";
            break;
        }
        turn = (turn == 'W') ? 'B' : 'W';
        ply++;
    }
    return 0;
}

int main(int argc, char* argv[]) {
    srand(static_cast<unsigned>(time(nullptr)));

    if (argc > 1) {
        std::string arg = argv[1];
        if (arg == "--cli" || arg == "-c") {
            return runCLI();
        }
        if (arg == "--uci" || arg == "-u") {
            runUci();
            return 0;
        }
    }

    // If Cute Chess or another GUI launched Aria (stdin is a pipe, not a terminal):
    if (!isatty(fileno(stdin))) {
        runUci();
        return 0;
    }

    // Running interactively in terminal:
    std::cout << "=============================\n";
    std::cout << "   Aria Chess Engine v1.0    \n";
    std::cout << "=============================\n";
    std::cout << "1. Play vs Aria (Terminal)\n";
    std::cout << "2. Auto Play (Terminal)\n";
    std::cout << "3. UCI Mode (For Cute Chess / GUIs)\n";
    std::cout << "Mode: ";

    std::string choice;
    if (!(std::cin >> choice)) return 0;

    if (choice == "3" || choice == "uci" || choice == "UCI") {
        runUci();
        return 0;
    }

    int mode = (choice == "2") ? 2 : 1;
    return runCLI(mode);
}
