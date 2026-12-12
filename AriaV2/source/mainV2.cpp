//mainV2.cpp
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>
#include "Move Generation/move.h"

struct bestMove{
    Move move;
    int score = 0;
};

std::array<char,64> startBoard(){
    return {
        'r','n','b','q','k','b','n','r',
        'p','p','p','p','p','p','p','p',
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        'P','P','P','P','P','P','P','P',
        'R','N','B','Q','K','B','N','R'
    };
}

std::string toSquare(int idx){
    char file = 'a' + (idx % 8);
    char rank = '8' - (idx / 8);
    return std::string() + file + rank;
}

int toIndex(char file,char rank){
    if(file < 'a' || file > 'h' || rank < '1' || rank > '8'){return -1;}
    return ('8' - rank) * 8 + (file - 'a');
}

void debug_print_moves(const std::vector<Move>& moves){
    for(size_t i=0;i<moves.size();i++){
        std::cout<<toSquare(moves[i].from)<<toSquare(moves[i].to)<<",";
    }
    std::cout<<std::endl;
}

std::string makePositionKey(const std::array<char,64>& board,char turn,const CastlingRights& cast,int epSquare){
    std::string key(board.begin(),board.end());
    key += turn;
    key += cast.WhiteKingSide ? '1' : '0';
    key += cast.WhiteQueenSide ? '1' : '0';
    key += cast.BlackKingSide ? '1' : '0';
    key += cast.BlackQueenSide ? '1' : '0';
    key += std::to_string(epSquare);
    return key;
}

int eval(const std::array<char,64>& board){
    int Pawn = 100;
    int Rook = 500;
    int Knight = 300;
    int Bishop = 300;
    int Queen = 900;
    int King = 9999;
    int whiteTotal = 0;
    int blackTotal = 0;

    static const std::array<int,64> PawnTable = {
        0,0,0,0,0,0,0,0,
        50,50,50,50,50,50,50,50,
        10,10,20,30,30,20,10,10,
        5,5,10,25,25,10,5,5,
        0,0,0,20,20,0,0,0,
        5,-5,-10,0,0,-10,-5,5,
        5,10,10,-20,-20,10,10,5,
        0,0,0,0,0,0,0,0
    };

    static const std::array<int,64> KnightTable = {
        -50,-40,-30,-30,-30,-30,-40,-50,
        -40,-20,0,0,0,0,-20,-40,
        -30,0,10,15,15,10,0,-30,
        -30,5,15,20,20,15,5,-30,
        -30,0,15,20,20,15,0,-30,
        -30,5,10,15,15,10,5,-30,
        -40,-20,0,5,5,0,-20,-40,
        -50,-40,-30,-30,-30,-30,-40,-50
    };

    static const std::array<int,64> BishopTable = {
        -20,-10,-10,-10,-10,-10,-10,-20,
        -10,0,0,0,0,0,0,-10,
        -10,0,5,10,10,5,0,-10,
        -10,5,5,10,10,5,5,-10,
        -10,0,10,10,10,10,0,-10,
        -10,10,10,10,10,10,10,-10,
        -10,5,0,0,0,0,5,-10,
        -20,-10,-10,-10,-10,-10,-10,-20
    };

    static const std::array<int,64> RookTable = {
        0,0,0,0,0,0,0,0,
        5,10,10,10,10,10,10,5,
        -5,0,0,0,0,0,0,-5,
        -5,0,0,0,0,0,0,-5,
        -5,0,0,0,0,0,0,-5,
        -5,0,0,0,0,0,0,-5,
        -5,0,0,0,0,0,0,-5,
        0,0,0,5,5,0,0,0
    };

    static const std::array<int,64> QueenTable = {
        -20,-10,-10,-5,-5,-10,-10,-20,
        -10,0,0,0,0,0,0,-10,
        -10,0,5,5,5,5,0,-10,
        -5,0,5,5,5,5,0,-5,
        0,0,5,5,5,5,0,-5,
        -10,5,5,5,5,5,0,-10,
        -10,0,5,0,0,0,0,-10,
        -20,-10,-10,-5,-5,-10,-10,-20
    };

    static const std::array<int,64> KingMiddleTable = {
        -30,-40,-40,-50,-50,-40,-40,-30,
        -30,-40,-40,-50,-50,-40,-40,-30,
        -30,-40,-40,-50,-50,-40,-40,-30,
        -30,-40,-40,-50,-50,-40,-40,-30,
        -20,-30,-30,-40,-40,-30,-30,-20,
        -10,-20,-20,-20,-20,-20,-20,-10,
        20,20,0,0,0,0,20,20,
        20,30,10,0,0,10,30,20
    };

    for(int i=0;i<64;i++){
        int mirror = (7-(i/8))*8+(i%8);
        if(board[i]=='p'){blackTotal += Pawn + PawnTable[mirror];}
        if(board[i]=='r'){blackTotal += Rook + RookTable[mirror];}
        if(board[i]=='n'){blackTotal += Knight + KnightTable[mirror];}
        if(board[i]=='b'){blackTotal += Bishop + BishopTable[mirror];}
        if(board[i]=='q'){blackTotal += Queen + QueenTable[mirror];}
        if(board[i]=='k'){blackTotal += King + KingMiddleTable[mirror];}
        if(board[i]=='P'){whiteTotal += Pawn + PawnTable[i];}
        if(board[i]=='R'){whiteTotal += Rook + RookTable[i];}
        if(board[i]=='N'){whiteTotal += Knight + KnightTable[i];}
        if(board[i]=='B'){whiteTotal += Bishop + BishopTable[i];}
        if(board[i]=='Q'){whiteTotal += Queen + QueenTable[i];}
        if(board[i]=='K'){whiteTotal += King + KingMiddleTable[i];}
    }
    return whiteTotal - blackTotal;
}
//fails to see enpassant captures
int Quiescence_Search(std::array<char,64> &board,char turn,CastlingRights cast, int epSquare,int halfMoveClock,int alpha, int beta){
    int stand_pat = eval(board);
    if(turn=='W'){
        if(stand_pat >= beta){return stand_pat;}
        if(stand_pat > alpha){alpha=stand_pat;}
    }else{
        if(stand_pat <= alpha){return stand_pat;}
        if(stand_pat < beta){beta=stand_pat;}
    }
    std::vector<Move> moves = generateCaptures(board,turn,cast,epSquare);
    if(turn=='W'){
        for(size_t i=0;i<moves.size();i++){
                std::array<char,64> tem = board;
                CastlingRights tempCast = cast;
                int tempEp = epSquare;
                int tempClock = halfMoveClock;
                makeMove(tem,moves[i],tempCast,tempEp,tempClock);
                int score = Quiescence_Search(tem,'B',tempCast,tempEp,tempClock,alpha,beta);
                if(score>stand_pat){stand_pat=score;}
                if(score > alpha){alpha=score;}
                if(alpha>=beta){break;}
        }
        return stand_pat;
    }else{
        for(size_t i=0;i<moves.size();i++){
                std::array<char,64> tem = board;
                CastlingRights tempCast = cast;
                int tempEp = epSquare;
                int tempClock = halfMoveClock;
                makeMove(tem,moves[i],tempCast,tempEp,tempClock);
                int score = Quiescence_Search(tem,'W',tempCast,tempEp,tempClock,alpha,beta);
                if(score<stand_pat){stand_pat=score;}
                if(score<beta){beta=score;}
                if(alpha>=beta){break;}
        }
        return stand_pat;
    }
}
int minimax(std::array<char,64>& board,char turn,int depth,
    CastlingRights cast,int epSquare,int halfMoveClock,int alpha, int beta,int repeat_checks){
    if(depth==0){
       return Quiescence_Search(board,turn,cast,epSquare,halfMoveClock,alpha,beta);
    }
    std::vector<Move> moves = generateLegalMoves(board,turn,cast,epSquare);
    size_t swapIdx = 0;
    for(size_t i=0;i<moves.size();i++){
        if(board[moves[i].to]!='.'){
            std::swap(moves[i],moves[swapIdx]);
            swapIdx++;
        }
    }
    if(moves.empty()){
        if(isInCheck(board,turn)){
            return turn=='W' ? (-100000 - depth) : (100000 + depth);
        }
        return 0;
    }
    if(isInCheck(board,turn) && repeat_checks<3){
        depth++;
        repeat_checks++;
    }
    if(turn=='W'){
        int bestScore = -999999;
        for(size_t i=0;i<moves.size();i++){
            std::array<char,64> tem = board;
            CastlingRights tempCast = cast;
            int tempEp = epSquare;
            int tempClock = halfMoveClock;
            makeMove(tem,moves[i],tempCast,tempEp,tempClock);
            int score = minimax(tem,'B',depth-1,tempCast,tempEp,tempClock,alpha,beta,repeat_checks);
            if(score>bestScore){bestScore = score;}
            if(score>alpha){alpha=score;}
            if(alpha>=beta){break;}
        }
        return bestScore;
    }else{
        int bestScore = 999999;
        for(size_t i=0;i<moves.size();i++){
            std::array<char,64> tem = board;
            CastlingRights tempCast = cast;
            int tempEp = epSquare;
            int tempClock = halfMoveClock;
            makeMove(tem,moves[i],tempCast,tempEp,tempClock);
            int score = minimax(tem,'W',depth-1,tempCast,tempEp,tempClock,alpha,beta,repeat_checks);
            if(score<bestScore){bestScore = score;}
            if(score<beta){beta=score;}
            if(beta<=alpha){break;}
        }
        return bestScore;
    }
}

bestMove findBestMove(const std::array<char,64>& board,char turn,int depth,
    CastlingRights cast,int epSquare,int halfMoveClock){
    std::vector<Move> moves = generateLegalMoves(board,turn,cast,epSquare);
    size_t swapIdx = 0;
    for(size_t i=0;i<moves.size();i++){
        if(board[moves[i].to]!='.'){
            std::swap(moves[i],moves[swapIdx]);
            swapIdx++;
        }
    }
    bestMove best;
    if(moves.empty()){return best;}
    best.move = moves[0];
    best.score = (turn=='W') ? -1000000 : 1000000;
    int alpha=-1000000;
    int beta = 1000000;
    int repeat_checks = 0;
    for(size_t i=0;i<moves.size();i++){
        std::array<char,64> temp = board;
        CastlingRights tempCast = cast;
        int tempEp = epSquare;
        int tempClock = halfMoveClock;
        makeMove(temp,moves[i],tempCast,tempEp,tempClock);
        int score = minimax(temp,turn=='W' ? 'B' : 'W',depth-1,tempCast,tempEp,tempClock,alpha,beta,repeat_checks);
        if(turn=='W'){
            if(score>best.score){
                best.move = moves[i];
                best.score = score;
            }
        }else{
            if(score<best.score){
                best.move = moves[i];
                best.score = score;
            }
        }
    }
    int uciScore = (turn=='W') ? best.score : -best.score;
    std::cout << "info depth " << depth << " score cp " << uciScore << std::endl;
    return best;
}

void runUCI(int defaultDepth){
    std::array<char,64> board = startBoard();
    char turn = 'W';
    int epSquare = -1;
    CastlingRights cast;
    int halfMoveClock = 0;

    std::string line;
    while(std::getline(std::cin,line)){
        std::istringstream iss(line);
        std::string cmd;
        iss>>cmd;

        if(cmd=="uci"){
            std::cout<<"id name Aria-Reborn\n";
            std::cout<<"id author Harsh\n";
            std::cout<<"uciok"<<std::endl;
        }else if(cmd=="isready"){
            std::cout<<"readyok"<<std::endl;
        }else if(cmd=="ucinewgame"){
            board = startBoard();
            turn = 'W';
            epSquare = -1;
            cast = CastlingRights{};
            halfMoveClock = 0;
        }else if(cmd=="position"){
            std::string token;
            iss>>token;
            if(token=="startpos"){
                board = startBoard();
                turn = 'W';
                epSquare = -1;
                cast = CastlingRights{};
                halfMoveClock = 0;
            }
            while(iss>>token){
                if(token=="moves"){break;}
            }
            while(iss>>token){
                if(token.size()>=4){
                    Move m;
                    m.from = toIndex(token[0],token[1]);
                    m.to = toIndex(token[2],token[3]);
                    makeMove(board,m,cast,epSquare,halfMoveClock);
                    turn = (turn=='W') ? 'B' : 'W';
                }
            }
        }else if(cmd=="go"){
            int searchDepth = defaultDepth;
            std::string token;
            while(iss>>token){
                if(token=="depth"){
                    iss>>searchDepth;
                }
            }
            bestMove best = findBestMove(board,turn,searchDepth,cast,epSquare,halfMoveClock);
            std::string moveStr = toSquare(best.move.from) + toSquare(best.move.to);
            if((board[best.move.from]=='P' && best.move.to<8) ||
               (board[best.move.from]=='p' && best.move.to>=56)){
                moveStr += 'q';
            }
            std::cout<<"bestmove "<<moveStr<<std::endl;
        }else if(cmd=="quit"){
            break;
        }
    }
}

int main(int argc,char* argv[]){
    bool debug = false;
    bool selfplay = false;
    int depth = 3;

    for(int i=1;i<argc;i++){
        std::string arg = argv[i];
        if(arg=="--uci"){
            runUCI(depth);
            return EXIT_SUCCESS;
        }else if(arg=="--debug"){
            debug = true;
            selfplay = true;
        }else if(arg=="--selfplay"){
            selfplay = true;
        }else if(arg=="--depth" && i+1<argc){
            depth = std::stoi(argv[++i]);
        }
    }

    if(!selfplay){
        runUCI(depth);
        return EXIT_SUCCESS;
    }

    std::array<char,64> board = startBoard();
    char turn = 'W';
    int epSquare = -1;
    CastlingRights cast;
    int halfMoveClock = 0;
    std::vector<std::string> positionHistory;
    positionHistory.push_back(makePositionKey(board,turn,cast,epSquare));

    while(true){
        std::vector<Move> moves = generateLegalMoves(board,turn,cast,epSquare);
        if(moves.empty()){
            if(isInCheck(board,turn)){
                std::cout<<"CheckMate! "<<(turn=='W' ? 'B' : 'W')<<" Wins!"<<std::endl;
            }else{
                std::cout<<"StaleMate!"<<std::endl;
            }
            break;
        }

        bestMove move = findBestMove(board,turn,depth,cast,epSquare,halfMoveClock);
        if(debug){debug_print_moves(moves);}
        std::cout<<turn<<": "<<toSquare(move.move.from)<<toSquare(move.move.to)<<" | score: "<<move.score<<"\n";

        makeMove(board,move.move,cast,epSquare,halfMoveClock);
        if(halfMoveClock>=100){
            std::cout<<"Draw (50-move rule)!"<<std::endl;
            break;
        }

        turn = (turn=='W') ? 'B' : 'W';
        if(halfMoveClock==0){positionHistory.clear();}
        std::string key = makePositionKey(board,turn,cast,epSquare);
        positionHistory.push_back(key);
        if(std::count(positionHistory.begin(),positionHistory.end(),key)>=3){
            std::cout<<"Draw (Threefold Repetition)!"<<std::endl;
            break;
        }
    }
    return EXIT_SUCCESS;
}