#include <cstdint>
#include<array>
#include "board.h"

bool CanPawnMove(const Board &b,int from,int to){
    std::uint64_t fromMask = 1ULL<<from;
    std::uint64_t toMask = 1ULL<<to;
    if((fromMask & b.pieces[WP])){
        if(to-from==16 && (fromMask & 0xFF00ULL)){
            std::uint64_t midMask = 1ULL<<(from+8);
            return !(b.BitBoard & midMask) && !(b.BitBoard & toMask);
        }else if(to-from==8){
            return !(b.BitBoard & toMask);
        }
        else if(to-from==7 && !(fromMask & FILE_A)){
            return (b.Black & toMask);
        }else if(to-from==9 && !(fromMask & FILE_H)){
            return (b.Black & toMask);
        }
    }
    else if((fromMask & b.pieces[BP])){
        if(to-from==-16 && (fromMask & 0xFF000000000000ULL)){
            std::uint64_t midMask = 1ULL<<(from-8);
            return !(b.BitBoard & midMask) && !(b.BitBoard & toMask);
        }else if(to-from==-8){
            return !(b.BitBoard & toMask);
        }
        else if(to-from==-7 && !(fromMask & FILE_H)){
            return (b.White & toMask);
        }else if(to-from==-9 && !(fromMask & FILE_A)){
            return (b.White & toMask);
        }
    }
    return false;
}

bool CanRookMove(const Board &b,int from,int to){
    if(from==to){return false;}
    std::uint64_t fromMask = 1ULL<<from;
    std::uint64_t toMask = 1ULL<<to;
    int Fromrow = from/8;
    int Fromcol = from%8;
    int Torow = to/8;
    int Tocol = to%8;
    bool isWhiteRook = (fromMask & b.pieces[WR]) && !(toMask & b.White);
    bool isBlackRook = (fromMask & b.pieces[BR]) && !(toMask & b.Black);
    if(isWhiteRook || isBlackRook){
        if(Fromrow==Torow && Fromcol!=Tocol){
            int step = Fromcol-Tocol;
            if(step>0){//right to left
                for(int i=1;i<step;i++){
                    if((fromMask >> 1ULL) & b.BitBoard){return false;}
                    fromMask>>=1;
                }
            }
            else if(step<0){//left to right
                for(int i=++step;i<0;i++){
                    if((fromMask << 1ULL) & b.BitBoard){return false;}
                    fromMask<<=1;
                }
            }
            return true;
        }
        else if(Fromcol==Tocol && Fromrow!=Torow){
            int step = Fromrow-Torow;
            if(step>0){
                for(int i=1;i<step;i++){
                    if((fromMask>>8ULL) & b.BitBoard){return false;}
                    fromMask>>=8;
                }
            }
            else if(step<0){
                for(int i=++step;i<0;i++){
                    if((fromMask<<8ULL) & b.BitBoard){return false;}
                    fromMask<<=8;
                }
            }
            return true;
        }
    }
    return false;
}

bool CanBishopMove(const Board &b,int from,int to){
    if(from==to){return false;}
    std::uint64_t fromMask = 1ULL<<from;
    std::uint64_t toMask = 1ULL<<to;
    int fromRow = from/8;
    int fromCol = from%8;
    int toRow = to/8;
    int toCol = to%8;
    int rowDiff = toRow-fromRow;
    int colDiff = toCol-fromCol;
    bool isWhiteBishop = (fromMask & b.pieces[WB]) && !(toMask & b.White);
    bool isBlackBishop = (fromMask & b.pieces[BB]) && !(toMask & b.Black);
    if((isWhiteBishop || isBlackBishop) && (std::abs(rowDiff)==std::abs(colDiff))){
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
    return false;
}

int main(){
    Board b;
    b.pieces[WP] = 0xFF00ULL;
    b.pieces[WR] = 0x81ULL;
    b.pieces[WN] = 0x42ULL;
    b.pieces[WB] = 0x24ULL;
    b.pieces[WK] = 0x10ULL;
    b.pieces[WQ] = 0x8ULL;
    b.pieces[BP] = 0xFF000000000000ULL;
    b.pieces[BR] = 0x8100000000000000ULL;
    b.pieces[BN] = 0x4200000000000000ULL;
    b.pieces[BB] = 0x2400000000000000ULL;
    b.pieces[BK] = 0x1000000000000000ULL;
    b.pieces[BQ] = 0x0800000000000000ULL;
    //just to assign values for now
    CanPawnMove(b,8,24);
    b.UpdateBoard();
}