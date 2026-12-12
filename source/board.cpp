#include<iostream>
#include<cstdint>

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