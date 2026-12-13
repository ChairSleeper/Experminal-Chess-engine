#include"move.h"
#include<cstdlib>
#include<cstdint>
#include "board.h"
bool IsStraightClear(const Board &b,int from,int to){
    if(from==to || from<0 || from>63 || to<0 || to>63){return false;}
    std::uint64_t fromMask = 1ULL<<from;
    int rowDiff = (to/8)-(from/8);
    int colDiff = (to%8)-(from%8);
    if(rowDiff==0 && colDiff!=0){
        int step = std::abs(colDiff);
        if(colDiff>0){//left to right
            for(int i=1;i<step;i++){
                if((fromMask<<1ULL) & b.BitBoard){return false;}
                fromMask<<=1;
            }
        }
        else{//right to left
            for(int i=1;i<step;i++){
                if((fromMask>>1ULL) & b.BitBoard){return false;}
                fromMask>>=1;
            }
        }
        return true;
    }
    else if(colDiff==0 && rowDiff!=0){
        int step = std::abs(rowDiff);
        if(rowDiff>0){//up
            for(int i=1;i<step;i++){
                if((fromMask<<8ULL) & b.BitBoard){return false;}
                fromMask<<=8;
            }
        }
        else{//down
            for(int i=1;i<step;i++){
                if((fromMask>>8ULL) & b.BitBoard){return false;}
                fromMask>>=8;
            }
        }
        return true;
    }
    return false;
}

constexpr std::uint64_t FILE_B = 0x0202020202020202ULL;
constexpr std::uint64_t FILE_G = 0x4040404040404040ULL;

constexpr std::array<std::uint64_t,64> GenerateKnightAttacks(){
    std::array<std::uint64_t,64> attacks{};
    for(int sq=0;sq<64;sq++){
        std::uint64_t bit = 1ULL<<sq;
        std::uint64_t mask = 0ULL;
        mask |= (bit & ~FILE_H)<<17;
        mask |= (bit & ~FILE_A)<<15;
        mask |= (bit & ~(FILE_G | FILE_H))<<10;
        mask |= (bit & ~(FILE_A | FILE_B))<<6;
        mask |= (bit & ~(FILE_G | FILE_H))>>6;
        mask |= (bit & ~(FILE_A | FILE_B))>>10;
        mask |= (bit & ~FILE_H)>>15;
        mask |= (bit & ~FILE_A)>>17;
        attacks[sq] = mask;
    }
    return attacks;
}

constexpr std::array<std::uint64_t,64> KNIGHT_ATTACKS = GenerateKnightAttacks();

bool CanKnightMove(const Board &b,int from,int to){
    if(from==to || from<0 || from>63 || to<0 || to>63){return false;}
    std::uint64_t fromMask = 1ULL<<from;
    std::uint64_t toMask = 1ULL<<to;
    bool isWhiteKnight = (fromMask & b.pieces[WN]) && !(toMask & b.White);
    bool isBlackKnight = (fromMask & b.pieces[BN]) && !(toMask & b.Black);
    if(isWhiteKnight || isBlackKnight){
        return (KNIGHT_ATTACKS[from] & toMask)!=0;
    }
    return false;
}

bool IsDiagonalClear(const Board &b,int from,int to){
    if(from==to || from<0 || from>63 || to<0 || to>63){return false;}
    std::uint64_t fromMask = 1ULL<<from;
    int rowDiff = (to/8)-(from/8);
    int colDiff = (to%8)-(from%8);
    if(std::abs(rowDiff)!=std::abs(colDiff)){return false;}
    int step = std::abs(rowDiff);
    if(rowDiff>0 && colDiff>0){//up-right
        for(int i=1;i<step;i++){
            if((fromMask<<9ULL) & b.BitBoard){return false;}
            fromMask<<=9;
        }
    }
    else if(rowDiff>0 && colDiff<0){//up-left
        for(int i=1;i<step;i++){
            if((fromMask<<7ULL) & b.BitBoard){return false;}
            fromMask<<=7;
        }
    }
    else if(rowDiff<0 && colDiff>0){//down-right
        for(int i=1;i<step;i++){
            if((fromMask>>7ULL) & b.BitBoard){return false;}
            fromMask>>=7;
        }
    }
    else if(rowDiff<0 && colDiff<0){//down-left
        for(int i=1;i<step;i++){
            if((fromMask>>9ULL) & b.BitBoard){return false;}
            fromMask>>=9;
        }
    }
    return true;
}

bool CanPawnMove(const Board &b,int from,int to){
    if(from==to || from<0 || from>63 || to<0 || to>63){return false;}
    std::uint64_t fromMask = 1ULL<<from;
    std::uint64_t toMask = 1ULL<<to;
    int fromRow = from/8;
    int fromCol = from%8;
    int toRow = to/8;
    int toCol = to%8;
    int rowDiff = toRow-fromRow;
    int colDiff = toCol-fromCol;
    if(fromMask & b.pieces[WP]){
        if(colDiff==0 && rowDiff==1 && !(toMask & b.BitBoard)){return true;}
        if(colDiff==0 && rowDiff==2 && fromRow==1 && !(toMask & b.BitBoard) && !((fromMask<<8ULL) & b.BitBoard)){return true;}
        if(std::abs(colDiff)==1 && rowDiff==1 && (toMask & b.Black)){return true;}
    }
    else if(fromMask & b.pieces[BP]){
        if(colDiff==0 && rowDiff==-1 && !(toMask & b.BitBoard)){return true;}
        if(colDiff==0 && rowDiff==-2 && fromRow==6 && !(toMask & b.BitBoard) && !((fromMask>>8ULL) & b.BitBoard)){return true;}
        if(std::abs(colDiff)==1 && rowDiff==-1 && (toMask & b.White)){return true;}
    }
    return false;
}

bool CanBishopMove(const Board &b,int from,int to){
    if(from==to || from<0 || from>63 || to<0 || to>63){return false;}
    std::uint64_t fromMask = 1ULL<<from;
    std::uint64_t toMask = 1ULL<<to;
    bool isWhiteBishop = (fromMask & b.pieces[WB]) && !(toMask & b.White);
    bool isBlackBishop = (fromMask & b.pieces[BB]) && !(toMask & b.Black);
    if(isWhiteBishop || isBlackBishop){
        return IsDiagonalClear(b,from,to);
    }
    return false;
}

bool CanRookMove(const Board &b,int from,int to){
    if(from==to || from<0 || from>63 || to<0 || to>63){return false;}
    std::uint64_t fromMask = 1ULL<<from;
    std::uint64_t toMask = 1ULL<<to;
    bool isWhiteRook = (fromMask & b.pieces[WR]) && !(toMask & b.White);
    bool isBlackRook = (fromMask & b.pieces[BR]) && !(toMask & b.Black);
    if(isWhiteRook || isBlackRook){
        return IsStraightClear(b,from,to);
    }
    return false;
}

bool CanQueenMove(const Board &b,int from,int to){
    if(from==to || from<0 || from>63 || to<0 || to>63){return false;}
    std::uint64_t fromMask = 1ULL<<from;
    std::uint64_t toMask = 1ULL<<to;
    bool isWhiteQueen = (fromMask & b.pieces[WQ]) && !(toMask & b.White);
    bool isBlackQueen = (fromMask & b.pieces[BQ]) && !(toMask & b.Black);
    if(isWhiteQueen || isBlackQueen){
        return IsStraightClear(b,from,to) || IsDiagonalClear(b,from,to);
    }
    return false;
}
constexpr std::array<std::uint64_t,64> GenerateKingAttacks(){
    std::array<std::uint64_t,64> attacks{};
    for(int sq=0;sq<64;sq++){
        std::uint64_t bit = 1ULL<<sq;
        std::uint64_t mask = 0ULL;
        mask |= bit<<8;
        mask |= bit>>8;
        mask |= (bit & ~FILE_H)<<1;
        mask |= (bit & ~FILE_A)>>1;
        mask |= (bit & ~FILE_H)<<9;
        mask |= (bit & ~FILE_A)<<7;
        mask |= (bit & ~FILE_H)>>7;
        mask |= (bit & ~FILE_A)>>9;
        attacks[sq] = mask;
    }
    return attacks;
}

constexpr std::array<std::uint64_t,64> KING_ATTACKS = GenerateKingAttacks();

bool CanKingMove(const Board &b,int from,int to){
    if(from==to || from<0 || from>63 || to<0 || to>63){return false;}
    std::uint64_t fromMask = 1ULL<<from;
    std::uint64_t toMask = 1ULL<<to;
    bool isWhiteKing = (fromMask & b.pieces[WK]) && !(toMask & b.White);
    bool isBlackKing = (fromMask & b.pieces[BK]) && !(toMask & b.Black);
    if(isWhiteKing || isBlackKing){
        return (KING_ATTACKS[from] & toMask)!=0;
    }
    return false;
}

bool CanPieceMove(const Board &b,int from,int to){
    return CanPawnMove(b,from,to)
        || CanKnightMove(b,from,to)
        || CanBishopMove(b,from,to)
        || CanRookMove(b,from,to)
        || CanQueenMove(b,from,to)
        || CanKingMove(b,from,to);
}