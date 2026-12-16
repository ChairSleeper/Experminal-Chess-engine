#include "board.h"
#include "move.h"
#include <iostream>
int main(){
    Board b;       // lives here in main.cpp
    b.UpdateBoard();
    int promotion = -1;
    MoveList list = GenerateLegalMoves(b,true);
    for(int i=0;i<list.count;i++){
        Move m = list.moves[i];
        std::cout<<m.from<<" "<<m.to<<std::endl;
        MakeMove(b,m.from,m.to);
        printBitBoard(b.BitBoard);
        //m.from, m.to, m.promotion
    }
    return 0;
}