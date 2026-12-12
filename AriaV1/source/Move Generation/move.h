#pragma once
#include <array>
#include <cstdint>
#include <vector>

struct Move {
    int from;
    int to;
};
struct CastlingRights{
    bool WhiteKingSide = true;
    bool WhiteQueenSide = true;
    bool BlackKingSide = true;
    bool BlackQueenSide = true;
};
bool isInCheck(const std::array<char,64> & board, char kingColor);
bool isLegalMove(const std::array<char,64>& board,int from,int to,const CastlingRights& cast,int epSquare = -1);
std::vector<Move> generateLegalMoves(const std::array<char,64>& board,char side,const CastlingRights& cast,int epSquare = -1);
void makeMove(std::array<char,64>& board,Move m,CastlingRights& cast,int& epSquare,int& halfMoveClock);
bool isWhitePiece(char piece);
bool isBlackPiece(char piece);
std::vector<Move> generateCaptures(const std::array<char,64>& board,char side,const CastlingRights& cast,int epSquare);