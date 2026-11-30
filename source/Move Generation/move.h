#pragma once
#include <array>
#include <cstdint>
#include <vector>

struct Move {
    int from;
    int to;
};

bool isInCheck(const std::array<char,64> & board, char kingColor);
bool isLegalMove(const std::array<char,64>& board, int from, int to);
std::vector<Move> generateLegalMoves(const std::array<char,64>& board, char side);
void makeMove(std::array<char,64>& board, Move m);
