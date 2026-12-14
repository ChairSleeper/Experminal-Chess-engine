#pragma once
#include"board.h"
#include<vector>

struct Move{
    int from;
    int to;
    int promotion = -1;//-1 = none, otherwise piece index (WQ,WR,WB,WN / BQ,BR,BB,BN)
};

bool IsStraightClear(const Board &b,int from,int to);
bool IsDiagonalClear(const Board &b,int from,int to);

bool CanPawnMove(const Board &b,int from,int to);
bool CanKnightMove(const Board &b,int from,int to);
bool CanBishopMove(const Board &b,int from,int to);
bool CanRookMove(const Board &b,int from,int to);
bool CanQueenMove(const Board &b,int from,int to);
bool CanKingMove(const Board &b,int from,int to);
bool CanPieceMove(const Board &b,int from,int to);

bool IsSquareAttacked(const Board &b,int sq,bool byWhite);
bool IsInCheck(const Board &b,bool whiteKing);
void MakeMove(Board &b,int from,int to,int promotion=-1);
bool IsLegalMove(const Board &b,int from,int to);
std::vector<Move> GenerateLegalMoves(const Board &b,bool whiteToMove);