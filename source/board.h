#pragma once
#include<iostream>
#include<array>
#include<cstdint>
enum Piece{WP,WN,WB,WR,WQ,WK,BP,BN,BB,BR,BQ,BK};
constexpr std::uint64_t FILE_A = 0x0101010101010101ULL;
constexpr std::uint64_t FILE_H = 0x8080808080808080ULL;
struct Board{
    std::array<std::uint64_t,12> pieces{
        0x000000000000FF00ULL,//WP
        0x0000000000000042ULL,//WN
        0x0000000000000024ULL,//WB
        0x0000000000000081ULL,//WR
        0x0000000000000008ULL,//WQ
        0x0000000000000010ULL,//WK
        0x00FF000000000000ULL,//BP
        0x4200000000000000ULL,//BN
        0x2400000000000000ULL,//BB
        0x8100000000000000ULL,//BR
        0x0800000000000000ULL,//BQ
        0x1000000000000000ULL //BK
    };
    std::uint64_t White = 0ULL;
    std::uint64_t Black = 0ULL;
    std::uint64_t BitBoard = 0ULL;
    int enPassantSq = -1;
    std::uint8_t castlingRights = 0b1111;

    Board(){
        UpdateBoard();
    }

    void UpdateBoard(){
        White = pieces[WP] | pieces[WR] | pieces[WN] | pieces[WB] | pieces[WK] | pieces[WQ];
        Black = pieces[BP] | pieces[BR] | pieces[BN] | pieces[BB] | pieces[BK] | pieces[BQ];
        BitBoard = White | Black;
    }
};
struct History{
    uint64_t keys[1024];
    int ply = 0;
};

void InitZobrist();
uint64_t HashBoard(const Board& b,bool turn);
bool IsRepetition(const History& hist,uint64_t key);
void printBitBoard(std::uint64_t bitboard);
void printBoard(const Board &b);
std::string moveToStr(int from,int to,int promotion = -1);
bool strToMove(const std::string &s,int &from,int &to,int &promotion,bool whiteToMove);
std::string moveToSAN(const Board &b,int from,int to,int promotion = -1);
void InitZobrist();
uint64_t HashBoard(const Board& b,bool turn);