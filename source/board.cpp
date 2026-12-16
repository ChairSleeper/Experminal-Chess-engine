#include<iostream>
#include<cstdint>
#include "board.h"

void printBitBoard(std::uint64_t bitboard){
    for(int row=7;row>=0;row--){
        std::cout<<(row+1)<<"  ";
        for(int col=0;col<8;col++){
            int sq = row*8 + col;
            std::cout<<((bitboard & (1ULL<<sq)) ? '1' : '.')<<' ';
        }
        std::cout<<'\n';
    }
    std::cout<<"\n   a b c d e f g h\n\n";
}
void printBoard(const Board &b){
    constexpr char symbols[12] = {'P','N','B','R','Q','K','p','n','b','r','q','k'};
    for(int row=7;row>=0;row--){
        std::cout<<(row+1)<<"  ";
        for(int col=0;col<8;col++){
            int sq = row*8+col;
            std::uint64_t mask = 1ULL<<sq;
            char ch = '.';
            for(int p=0;p<12;p++){
                if(b.pieces[p] & mask){
                    ch = symbols[p];
                    break;
                }
            }
            std::cout<<ch<<' ';
        }
        std::cout<<'\n';
    }
    std::cout<<"\n   a b c d e f g h\n\n";
}

