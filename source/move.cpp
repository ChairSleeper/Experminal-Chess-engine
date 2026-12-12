#include <cstdint>
#include<iostream>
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