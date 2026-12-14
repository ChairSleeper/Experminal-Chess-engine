#pragma once
#include<iostream>
#include<array>
#include<cstdint>
enum Piece{WP,WN,WB,WR,WQ,WK,BP,BN,BB,BR,BQ,BK};
constexpr std::uint64_t FILE_A = 0x0101010101010101ULL;
constexpr std::uint64_t FILE_H = 0x8080808080808080ULL;
struct Board{
    std::array<std::uint64_t,12> pieces{};
    std::uint64_t White = 0ULL;
    std::uint64_t Black = 0ULL;
    std::uint64_t BitBoard = 0ULL;
    int enPassantSq = -1;
    std::uint8_t castlingRights = 0b1111;
    void UpdateBoard(){
        White = pieces[WP] | pieces[WR] | pieces[WN] | pieces[WB] | pieces[WK] | pieces[WQ];
        Black = pieces[BP] | pieces[BR] | pieces[BN] | pieces[BB] | pieces[BK] | pieces[BQ];
        BitBoard = White | Black;
    }
};
void printBitBoard(std::uint64_t bitboard);