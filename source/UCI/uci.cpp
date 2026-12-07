#include "uci.h"
#include "../Move Generation/move.h"
#include <array>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

std::string toSquare(int idx);
int toIndex(char file,char rank);
std::string makePositionKey(const std::array<char,64>& board,char side,const CastlingRights& cast,int epSquare);
Move findBestMove(const std::array<char,64>& board,const std::vector<Move>& moves,char side,const CastlingRights& cast,int epSquare,int halfMoveClock,std::vector<std::string>& history);

void runUCI(){
    const std::array<char,64> startBoard = {
        'r','n','b','q','k','b','n','r',
        'p','p','p','p','p','p','p','p',
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        'P','P','P','P','P','P','P','P',
        'R','N','B','Q','K','B','N','R'
    };
    std::array<char,64> board = startBoard;
    CastlingRights cast;
    int epSquare = -1;
    int halfMoveClock = 0;
    char turn = 'W';
    std::vector<std::string> history;

    std::string line;
    while(std::getline(std::cin,line)){
        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;

        if(cmd=="uci"){
            std::cout << "id name Aria-Reborn\n";
            std::cout << "id author harsh\n";
            std::cout << "uciok" << std::endl;
        }else if(cmd=="isready"){
            std::cout << "readyok" << std::endl;
        }else if(cmd=="position"){
            std::string token;
            iss >> token;
            if(token=="startpos"){
                board = startBoard;
                cast = CastlingRights();
                epSquare = -1;
                halfMoveClock = 0;
                turn = 'W';
                history.clear();
                history.push_back(makePositionKey(board,turn,cast,epSquare));
            }
            if(iss >> token && token=="moves"){
                std::string mStr;
                while(iss >> mStr){
                    int from = toIndex(mStr[0],mStr[1]);
                    int to = toIndex(mStr[2],mStr[3]);
                    std::vector<Move> legal = generateLegalMoves(board,turn,cast,epSquare);
                    for(Move m : legal){
                        if(m.from==from && m.to==to){
                            makeMove(board,m,cast,epSquare,halfMoveClock);
                            turn = (turn=='W') ? 'B' : 'W';
                            if(halfMoveClock==0){history.clear();}
                            history.push_back(makePositionKey(board,turn,cast,epSquare));
                            break;
                        }
                    }
                }
            }
        }else if(cmd=="go"){
            std::vector<Move> moves = generateLegalMoves(board,turn,cast,epSquare);
            if(moves.empty()){
                std::cout << "bestmove 0000" << std::endl;
                continue;
            }
            Move best = findBestMove(board,moves,turn,cast,epSquare,halfMoveClock,history);
            std::cout << "bestmove " << toSquare(best.from) << toSquare(best.to) << std::endl;
        }else if(cmd=="quit"){
            break;
        }
    }
}