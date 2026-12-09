//mainV2.cpp
#include "UCI/uci.h"
#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include "Move Generation/move.h"
#include <iostream>
#include <string>
#include <array>
//UCI will be handled at Last.

std::string toSquare(int idx) {
    char file = 'a' + (idx % 8);
    char rank = '8' - (idx / 8);
    return std::string() + file + rank;
}

int toIndex(char file, char rank) {
    if (file < 'a' || file > 'h' || rank < '1' || rank > '8') {return -1;}
    return ('8' - rank) * 8 + (file - 'a');
}

void debug_print_moves(std::vector<Move> moves){
    for(size_t i=0;i<moves.size();i++){
        std::cout<<toSquare(moves[i].from)<<toSquare(moves[i].to)<<",";
    }
    std::cout<<std::endl;
}
int main(int argc,char* argv[]){
    bool debug = false;
    if(argc>1 && std::string(argv[1])=="--uci"){
        //runUCI();
        return 0;
    }else if(argc>1 && std::string(argv[1])=="--debug"){
        debug = true;
    }
    
    std::array<char,64> board = {
        'r','n','b','q','k','b','n','r',
        'p','p','p','p','p','p','p','p',
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        'P','P','P','P','P','P','P','P',
        'R','N','B','Q','K','B','N','R'
    };
    char turn = 'W';
    int epSquare = -1;
    CastlingRights cast;
    int halfMoveClock = 0;
    while(true){
        std::vector<Move> moves = generateLegalMoves(board,turn,cast,epSquare);
        if(debug){debug_print_moves(moves);}
        if(moves.empty() && isInCheck(board, turn)){
            std::cout<<"CheckMate! "<<(turn=='W' ? 'B' : 'W')<<" Wins!"<<std::endl;
            break;
        }else if(moves.empty() && !isInCheck(board, turn)){
            std::cout<<"StaleMate! "<<std::endl;{break;}
        }
        makeMove(board,moves[0],cast,epSquare,halfMoveClock);
        turn = turn=='W' ? 'B' : 'W';    
    }
    return EXIT_SUCCESS;
} 