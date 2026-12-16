#include "board.h"
#include "move.h"
#include <iostream>
std::uint64_t Perft(const Board &b,int depth,bool turn){
    if(depth==0){
        return 1;
    }
    MoveList move = GenerateLegalMoves(b,turn);
    std::uint64_t nodes = 0;
    for(int i=0;i<move.count;i++){
        Board copy = b;
        MakeMove(copy,move.moves[i].from,move.moves[i].to,move.moves[i].promotion);
        nodes+=Perft(copy,depth-1,!turn);
    }
    return nodes;
}
void SetupKiwipete(Board &b){
    b.pieces.fill(0ULL);

    b.pieces[WP] = (1ULL<<8)|(1ULL<<9)|(1ULL<<10)|(1ULL<<13)|(1ULL<<14)|(1ULL<<15)|(1ULL<<28)|(1ULL<<35);
    b.pieces[WN] = (1ULL<<18)|(1ULL<<36);
    b.pieces[WB] = (1ULL<<11)|(1ULL<<12);
    b.pieces[WR] = (1ULL<<0)|(1ULL<<7);
    b.pieces[WQ] = (1ULL<<21);
    b.pieces[WK] = (1ULL<<4);
    b.pieces[BP] = (1ULL<<23)|(1ULL<<25)|(1ULL<<44)|(1ULL<<46)|(1ULL<<48)|(1ULL<<50)|(1ULL<<51)|(1ULL<<53);
    b.pieces[BN] = (1ULL<<41)|(1ULL<<45);
    b.pieces[BB] = (1ULL<<40)|(1ULL<<54);
    b.pieces[BR] = (1ULL<<56)|(1ULL<<63);
    b.pieces[BQ] = (1ULL<<52);
    b.pieces[BK] = (1ULL<<60);

    b.enPassantSq = -1;
    b.castlingRights = 0b1111;
    b.UpdateBoard();
}

int main(){
    Board b;
    b.UpdateBoard();
SetupKiwipete(b);
printBoard(b);
for(int i=1;i<=3;i++){
    std::cout<<"Depth "<<i<<": "<<Perft(b,i,true)<<"\n";
}

    /*for(int i=0;i<list.count;i++){
        Move m = list.moves[i];
        std::cout<<m.from<<" "<<m.to<<std::endl;
        MakeMove(b,m.from,m.to);
        printBoard(b);
    }*/
    int depth = 4;
    for(int i=0;i<=depth;i++){
        std::cout<<"Depth " << i << ":" <<Perft(b,i,true)<<std::endl;
    }
    return 0;
}
