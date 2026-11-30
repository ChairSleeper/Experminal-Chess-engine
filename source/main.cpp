#include "Move Generation/move.h"
#include <array>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>

std::string toSquare(int idx) {
    char file = 'a' + (idx % 8);
    char rank = '8' - (idx / 8);
    return std::string() + file + rank;
}

int toIndex(char file, char rank) {
    if (file < 'a' || file > 'h' || rank < '1' || rank > '8') {return -1;}
    return ('8' - rank) * 8 + (file - 'a');
}

void printBoard(const std::array<char, 64>& board) {
    std::cout << "\n  a b c d e f g h\n";
    for (int r = 0; r < 8; r++) {
        std::cout << 8 - r << " ";
        for (int c = 0; c < 8; c++) {
            std::cout << board[r * 8 + c] << " ";
        }
        std::cout << 8 - r << "\n";
    }
    std::cout << "  a b c d e f g h\n\n";
}

Move askMove(const std::vector<Move>& moves) {
    std::string input;
    while (true) {
        std::cout << "Your move (e.g. e2e4, or quit): ";
        std::cin >> input;

        if (!std::cin || input == "quit") {
            return {-1, -1};
        }
        if (input.size() != 4) {
            std::cout << "Use 4 chars like e2e4.\n";
            continue;
        }
        int from = toIndex(input[0], input[1]);
        int to = toIndex(input[2], input[3]);
        for (Move m : moves) {
            if (m.from == from && m.to == to) {
                return m;
            }
        }
        std::cout << "Illegal move.\n";
    }
}

int eval(const std::array<char,64> &board){
    int Pawn = 100;
    int Rook = 500;
    int Knight = 300;
    int Bishop = 300;
    int Queen = 900;
    int King = 9999;
    int whiteTotal=0;
    int blackTotal=0;
    static const std::array <int,64> PawnTable = 
                    {0,0,0,0,0,0,0,0,
                     50,50,50,50,50,50,50,50,
                     10,10,20,30,30,20,10,10,
                     5,5,10,25,25,10,5,5,
                     0,0,0,20,20,0,0,0,
                     5,-5,-10,0,0,-10,-5,5,
                     5,10,10,-20,-20,10,10,5,
                     0,0,0,0,0,0,0,0};
    
    static const std::array <int,64> KnightTable = 
                    {-50,-40,-30,-30,-30,-30,-40,-50,
                     -40,-20,0,0,0,0,-20,-40,
                     -30,0,10,15,15,10,0,-30,
                     -30,5,15,20,20,15,5,-30,
                     -30,0,15,20,20,15,0,-30,
                     -30,5,10,15,15,10,5,-30,
                     -40,-20,0,5,5,0,-20,-40,
                     -50,-40,-30,-30,-30,-30,-40,-50};
    
    static const std::array <int,64> BishopTable = 
                    {-20,-10,-10,-10,-10,-10,-10,-20,
                     -10,0,0,0,0,0,0,-10,
                     -10,0,5,10,10,5,0,-10,
                     -10,5,5,10,10,5,5,-10,
                     -10,0,10,10,10,10,0,-10,
                     -10,10,10,10,10,10,10,-10,
                     -10,5,0,0,0,0,5,-10,
                     -20,-10,-10,-10,-10,-10,-10,-20};
    
    static const std::array <int,64> RookTable = 
                    {0,0,0,0,0,0,0,0,
                     5,10,10,10,10,10,10,5,
                     -5,0,0,0,0,0,0,-5,
                     -5,0,0,0,0,0,0,-5,
                     -5,0,0,0,0,0,0,-5,
                     -5,0,0,0,0,0,0,-5,
                     -5,0,0,0,0,0,0,-5,
                     0,0,0,5,5,0,0,0};
    
    static const std::array <int,64> QueenTable = 
                    {-20,-10,-10,-5,-5,-10,-10,-20,
                     -10,0,0,0,0,0,0,-10,
                     -10,0,5,5,5,5,0,-10,
                     -5,0,5,5,5,5,0,-5,
                     0,0,5,5,5,5,0,-5,
                     -10,5,5,5,5,5,0,-10,
                     -10,0,5,0,0,0,0,-10,
                     -20,-10,-10,-5,-5,-10,-10,-20};
    
    static const std::array <int,64> KingMiddleTable = 
                    {-30,-40,-40,-50,-50,-40,-40,-30,
                     -30,-40,-40,-50,-50,-40,-40,-30,
                     -30,-40,-40,-50,-50,-40,-40,-30,
                     -30,-40,-40,-50,-50,-40,-40,-30,
                     -20,-30,-30,-40,-40,-30,-30,-20,
                     -10,-20,-20,-20,-20,-20,-20,-10,
                     20,20,0,0,0,0,20,20,
                     20,30,10,0,0,10,30,20};
    
    static const std::array <int,64> KingEndTable = 
                    {-50,-40,-30,-20,-20,-30,-40,-50,
                     -30,-20,-10,0,0,-10,-20,-30,
                     -30,-10,20,30,30,20,-10,-30,
                     -30,-10,30,40,40,30,-10,-30,
                     -30,-10,30,40,40,30,-10,-30,
                     -30,-10,20,30,30,20,-10,-30,
                     -30,-30,0,0,0,0,-30,-30,
                     -50,-30,-30,-30,-30,-30,-30,-50};

    for(int i=0;i<64;i++){
        int mirror=(7-(i/8))*8+(i % 8);
        if(board[i]=='p'){blackTotal+=Pawn + (PawnTable[mirror]);}
        if(board[i]=='r'){blackTotal+=Rook + (RookTable[mirror]);}
        if(board[i]=='n'){blackTotal+=Knight + (KnightTable[mirror]);}
        if(board[i]=='b'){blackTotal+=Bishop + (BishopTable[mirror]);}
        if(board[i]=='q'){blackTotal+=Queen + (QueenTable[mirror]);}
        if(board[i]=='k'){blackTotal+=King + (KingMiddleTable[mirror]);}
        if(board[i]=='P'){whiteTotal+=Pawn + (PawnTable[i]);}
        if(board[i]=='R'){whiteTotal+=Rook + (RookTable[i]);}
        if(board[i]=='N'){whiteTotal+=Knight + (KnightTable[i]);}
        if(board[i]=='B'){whiteTotal+=Bishop + (BishopTable[i]);}
        if(board[i]=='Q'){whiteTotal+=Queen + (QueenTable[i]);}
        if(board[i]=='K'){whiteTotal+=King + (KingMiddleTable[i]);}
    }
    if(blackTotal==whiteTotal){return 0;}
    if(blackTotal>whiteTotal){return (-1 * (blackTotal-whiteTotal));}
    return whiteTotal-blackTotal;
}
struct bestMove{
    int score = 0;
    Move move;
};

int minimax(std::array<char,64> &board,int depth,char turn,int alpha,int beta,CastlingRights cast){
    if(depth==0){
        int score = eval(board);
        return score;
    }
    std::vector<Move> moves = generateLegalMoves(board,turn,cast);
    if(turn=='W'){
        int best = -999999;
        if(moves.size()==0 && isInCheck(board,turn)){
            return -999999;
        }else if(moves.size()==0){
            return 0;//stalemate
        }
        for(int i=0;i<moves.size();i++){
            std::array<char,64> temp = board;
            CastlingRights tempCast = cast;
            makeMove(temp,moves[i],tempCast);
            int score = minimax(temp,depth-1,'B',alpha,beta,tempCast);
            if(score>best){best = score;}
            if(alpha<best){alpha=best;}
            if(beta<=alpha){break;}
        }
        return best;
    }
    else{
        int best = 999999;
        if(moves.size()==0 && isInCheck(board,turn)){
            return 999999;
        }else if(moves.size()==0){
            return 0;//stalemate
        }
        for(int i=0;i<moves.size();i++){
            std::array<char,64> temp = board;
            CastlingRights tempCast = cast;
            makeMove(temp,moves[i],tempCast);
            int score = minimax(temp,depth-1,'W',alpha,beta,tempCast);
            if(score<best){best = score;}
            if(best<beta){beta=best;}
            if(beta<=alpha){break;}
        }
        return best;
    }
}

Move findBestMove(const std::array<char,64> &board,const std::vector<Move> &moves,char turn,const CastlingRights &cast){
    std::array<char,64> temp = board;
    CastlingRights tempCast = cast;
    std::vector<bestMove> r;
    for(int i=0;i<moves.size();i++){
        makeMove(temp,moves[i],tempCast);
        r.push_back({minimax(temp,3,(turn=='W' ? 'B' : 'W'),-999999,999999,tempCast),moves[i]});
        temp=board;
        tempCast=cast;
    }
    int random = rand() % r.size();
    bestMove best = r[random];
    for(int j=0;j<moves.size();j++){
        if(turn == 'W'){
            if(r[j].score > best.score){
                best = {r[j].score,r[j].move};
            }
        }else{
            if(r[j].score < best.score){
                best = {r[j].score,r[j].move};
            }
        }
    }
    return best.move;
}


bool isDraw(const std::array<char, 64>& board) {
    int minor = 0;
    for (int i = 0; i < 64; i++) {
        char p = board[i];
        if (p == '.' || p == 'K' || p == 'k') continue;
        if (p == 'N' || p == 'n' || p == 'B' || p == 'b') {
            minor++;
        } else {
            return false;
        }
    }
    return minor <= 1; 
}


int main(){
    srand(time(0));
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
    CastlingRights cast;
    int mode = 1;
    std::cout << "1. Play\n2. Auto\nMode: ";
    std::cin >> mode;
    char player = 'W';
    int limit = 100;
    if(mode == 1){
        std::cout << "Side (W/B): ";
        std::cin >> player;
        if(player == 'b') player = 'B';
        if(player != 'B') player = 'W';
    }else{
        std::cout << "Max moves: ";
        std::cin >> limit;
        if(limit <= 0) limit = 100;
    }
    char turn = 'W';
    int ply = 1;
    printBoard(board);
    while(true){
        if(mode == 2 && ply > limit){
            std::cout << "Draw.\n";
            break;
        }
        std::vector<Move> moves = generateLegalMoves(board,turn,cast);
        if(moves.empty()){
            if(isInCheck(board,turn)){
                std::cout << "Checkmate! " << (turn == 'W' ? "Black" : "White") << " wins.\n";
            }else{
                std::cout << "Stalemate!\n";
            }
            break;
        }
        Move move;
        if(mode == 1 && turn == player){
            move = askMove(moves);
            if(move.from == -1){
                break;
            }
        }else{
            move = findBestMove(board,moves,turn,cast);
            std::cout << "Move " << ply << " (" << turn << "): "
                      << toSquare(move.from) << toSquare(move.to) << "\n";
        }
        makeMove(board,move,cast);
        std::cout << "Eval : "<<eval(board)<<std::endl;
        printBoard(board);
        if(isDraw(board)){
            std::cout << "Draw (not enough pieces).\n";
            break;
        }
        turn = (turn == 'W') ? 'B' : 'W';
        ply++;
    }
    return 0;
}