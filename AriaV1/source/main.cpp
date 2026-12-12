#include "Move Generation/move.h"
#include <array>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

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

void printBoard(const std::array<char,64>& board){
    std::cout<<"\n  a b c d e f g h\n";
    for(int r=0;r<8;r++){
        std::cout<<8 - r<<" ";
        for(int c=0;c<8;c++){
            std::cout<<board[r * 8 + c]<<" ";
        }
        std::cout<<8 - r<<"\n";
    }
    std::cout<<"  a b c d e f g h\n\n";
}

Move askMove(const std::vector<Move>& moves){
    std::string input;
    while(true){
        std::cout<<"Your move (e.g. e2e4, or quit): ";
        std::cin>>input;

        if(!std::cin || input=="quit"){
            return {-1,-1};
        }
        if(input.size()!=4){
            std::cout<<"Use 4 chars like e2e4.\n";
            continue;
        }
        int from = toIndex(input[0],input[1]);
        int to = toIndex(input[2],input[3]);
        for(Move m : moves){
            if(m.from==from && m.to==to){
                return m;
            }
        }
        std::cout<<"Illegal move.\n";
    }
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

std::string makePositionKey(const std::array<char,64>& board,char side,const CastlingRights& cast,int epSquare){
    std::string key(board.begin(),board.end());
    key += side;
    key += cast.WhiteKingSide ? 'K' : '-';
    key += cast.WhiteQueenSide ? 'Q' : '-';
    key += cast.BlackKingSide ? 'k' : '-';
    key += cast.BlackQueenSide ? 'q' : '-';
    key += std::to_string(epSquare);
    return key;
}

int countRepetitions(const std::vector<std::string>& history,const std::string& key){
    int count = 0;
    for(int i=0;i<(int)history.size();i++){
        if(history[i]==key){count++;}
    }
    return count;
}

int minimax(std::array<char,64>& board,int depth,char side,int alpha,int beta,CastlingRights cast,int epSquare,int halfMoveClock,std::vector<std::string>& history){
    if(halfMoveClock>=100){
        return 0;
    }
    if(history.size()>1){
        const std::string& currentKey = history.back();
        for(int i=0;i<(int)history.size()-1;i++){
            if(history[i]==currentKey){
                return 0;
            }
        }
    }
    if(depth<=0){
        return eval(board);
    }
    std::vector<Move> moves = generateLegalMoves(board,side,cast,epSquare);
    if(moves.empty()){
        if(isInCheck(board,side)){
            return (side=='W') ? -99999 - depth : 99999 + depth;
        }
        return 0;
    }
    if(side=='W'){
        int maxEval = -100000;
        for(int i=0;i<(int)moves.size();i++){
            std::array<char,64> temp = board;
            CastlingRights tempCast = cast;
            int tempEp = epSquare;
            int tempClock = halfMoveClock;
            makeMove(temp,moves[i],tempCast,tempEp,tempClock);
            history.push_back(makePositionKey(temp,'B',tempCast,tempEp));
            int score = minimax(temp,depth-1,'B',alpha,beta,tempCast,tempEp,tempClock,history);
            history.pop_back();
            if(score>maxEval){maxEval = score;}
            if(score>alpha){alpha = score;}
            if(beta<=alpha){break;}
        }
        return maxEval;
    }else{
        int minEval = 100000;
        for(int i=0;i<(int)moves.size();i++){
            std::array<char,64> temp = board;
            CastlingRights tempCast = cast;
            int tempEp = epSquare;
            int tempClock = halfMoveClock;
            makeMove(temp,moves[i],tempCast,tempEp,tempClock);
            history.push_back(makePositionKey(temp,'W',tempCast,tempEp));
            int score = minimax(temp,depth-1,'W',alpha,beta,tempCast,tempEp,tempClock,history);
            history.pop_back();
            if(score<minEval){minEval = score;}
            if(score<beta){beta = score;}
            if(beta<=alpha){break;}
        }
        return minEval;
    }
}

Move findBestMove(const std::array<char,64>& board,const std::vector<Move>& moves,char side,const CastlingRights& cast,int epSquare,int halfMoveClock,std::vector<std::string>& history,int depth=3){
    std::vector<int> scores(moves.size());
    char oppSide = (side=='W') ? 'B' : 'W';
    int searchDepth = (depth>1) ? depth - 1 : 0;
    for(int i=0;i<(int)moves.size();i++){
        std::array<char,64> temp = board;
        CastlingRights tempCast = cast;
        int tempEp = epSquare;
        int tempClock = halfMoveClock;
        makeMove(temp,moves[i],tempCast,tempEp,tempClock);
        history.push_back(makePositionKey(temp,oppSide,tempCast,tempEp));
        scores[i] = minimax(temp,searchDepth,oppSide,-100000,100000,tempCast,tempEp,tempClock,history);
        history.pop_back();
    }
    int bestIdx = 0;
    for(int j=1;j<(int)moves.size();j++){
        if(side=='W'){
            if(scores[j]>scores[bestIdx]){bestIdx = j;}
        }else{
            if(scores[j]<scores[bestIdx]){bestIdx = j;}
        }
    }
    return moves[bestIdx];
}

void runUCI(){
    std::array<char,64> board = startBoard();
    char turn = 'W';
    int epSquare = -1;
    CastlingRights cast;
    int halfMoveClock = 0;
    std::vector<std::string> history;
    history.push_back(makePositionKey(board,turn,cast,epSquare));

    std::string line;
    while(std::getline(std::cin,line)){
        std::istringstream iss(line);
        std::string cmd;
        iss>>cmd;

        if(cmd=="uci"){
            std::cout<<"id name AriaV1\n";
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
            history.clear();
            history.push_back(makePositionKey(board,turn,cast,epSquare));
        }else if(cmd=="position"){
            std::string token;
            iss>>token;
            if(token=="startpos"){
                board = startBoard();
                turn = 'W';
                epSquare = -1;
                cast = CastlingRights{};
                halfMoveClock = 0;
                history.clear();
                history.push_back(makePositionKey(board,turn,cast,epSquare));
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
                    if(halfMoveClock==0){history.clear();}
                    history.push_back(makePositionKey(board,turn,cast,epSquare));
                }
            }
        }else if(cmd=="go"){
            int searchDepth = 3;
            std::string token;
            while(iss>>token){
                if(token=="depth"){
                    iss>>searchDepth;
                }
            }
            std::vector<Move> moves = generateLegalMoves(board,turn,cast,epSquare);
            if(moves.empty()){
                std::cout<<"bestmove 0000"<<std::endl;
                continue;
            }
            Move best = findBestMove(board,moves,turn,cast,epSquare,halfMoveClock,history,searchDepth);
            std::string moveStr = toSquare(best.from) + toSquare(best.to);
            if((board[best.from]=='P' && best.to<8) ||
               (board[best.from]=='p' && best.to>=56)){
                moveStr += 'q';
            }
            std::cout<<"bestmove "<<moveStr<<std::endl;
        }else if(cmd=="quit"){
            break;
        }
    }
}

bool isDraw(const std::array<char,64>& board){
    int minor = 0;
    for(int i=0;i<64;i++){
        char p = board[i];
        if(p=='.' || p=='K' || p=='k') continue;
        if(p=='N' || p=='n' || p=='B' || p=='b'){
            minor++;
        }else{
            return false;
        }
    }
    return minor<=1;
}

int main(int argc,char* argv[]){
    if(argc>1 && std::string(argv[1])=="--uci"){
        runUCI();
        return 0;
    }
    srand(time(0));
    std::array<char,64> board = startBoard();
    CastlingRights cast;
    int epSquare = -1;
    int halfMoveClock = 0;
    char turn = 'W';
    std::vector<std::string> positionHistory;
    positionHistory.push_back(makePositionKey(board,turn,cast,epSquare));
    int mode = 1;
    std::cout<<"1. Play\n2. Auto\nMode: ";
    std::cin>>mode;
    char player = 'W';
    int limit = 100;
    if(mode==1){
        std::cout<<"Side (W/B): ";
        std::cin>>player;
        if(player=='b'){player = 'B';}
        if(player!='B'){player = 'W';}
    }else{
        std::cout<<"Max moves: ";
        std::cin>>limit;
        if(limit<=0){limit = 100;}
    }
    int ply = 1;
    printBoard(board);
    while(true){
        if(mode==2 && ply>limit){
            std::cout<<"Draw.\n";
            break;
        }
        std::vector<Move> moves = generateLegalMoves(board,turn,cast,epSquare);
        if(moves.empty()){
            if(isInCheck(board,turn)){
                std::cout<<"Checkmate! "<<(turn=='W' ? "Black" : "White")<<" wins.\n";
            }else{
                std::cout<<"Stalemate!\n";
            }
            break;
        }
        Move move;
        if(mode==1 && turn==player){
            move = askMove(moves);
            if(move.from==-1){
                break;
            }
        }else{
            move = findBestMove(board,moves,turn,cast,epSquare,halfMoveClock,positionHistory,3);
            std::cout<<"Move "<<ply<<" ("<<turn<<"): "
                     <<toSquare(move.from)<<toSquare(move.to)<<"\n";
        }
        makeMove(board,move,cast,epSquare,halfMoveClock);
        std::cout<<"Eval : "<<eval(board)<<std::endl;
        printBoard(board);
        turn = (turn=='W') ? 'B' : 'W';
        if(halfMoveClock==0){
            positionHistory.clear();
        }
        std::string currentKey = makePositionKey(board,turn,cast,epSquare);
        positionHistory.push_back(currentKey);
        if(countRepetitions(positionHistory,currentKey)>=3){
            std::cout<<"Draw by threefold repetition!\n";
            break;
        }
        if(halfMoveClock>=100){
            std::cout<<"Draw by 50-move rule!\n";
            break;
        }
        if(isDraw(board)){
            std::cout<<"Draw (not enough pieces).\n";
            break;
        }
        ply++;
    }
    return 0;
}