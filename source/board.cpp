#include<iostream>
#include<cstdint>
#include "board.h"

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
void printBoard(const Board &b){
    constexpr char symbols[12] = {'P','N','B','R','Q','K','p','n','b','r','q','k'};
    for(int row=7;row>=0;row--){
        std::cout<<(row+1)<<"  ";
        for(int col=0;col<8;col++){
            int sq = row*8+col;
            std::uint64_t mask = 1ULL<<sq;
            char ch = '.';
            for(int p=0;p<12;p++){
                if(b.pieces[p] & mask){
                    ch = symbols[p];
                    break;
                }
            }
            std::cout<<ch<<' ';
        }
        std::cout<<'\n';
    }
    std::cout<<"\n   a b c d e f g h\n\n";
}
std::string moveToStr(int from,int to,int promotion){
    std::string s = "    ";
    s[0] = 'a'+(from%8);
    s[1] = '1'+(from/8);
    s[2] = 'a'+(to%8);
    s[3] = '1'+(to/8);
    if(promotion==WN || promotion==BN){s += 'n';}
    else if(promotion==WB || promotion==BB){s += 'b';}
    else if(promotion==WR || promotion==BR){s += 'r';}
    else if(promotion==WQ || promotion==BQ){s += 'q';}
    return s;
}

bool strToMove(const std::string &s,int &from,int &to,int &promotion,bool whiteToMove){
    if(s.size()!=4 && s.size()!=5){return false;}
    int fCol = s[0]-'a';
    int fRow = s[1]-'1';
    int tCol = s[2]-'a';
    int tRow = s[3]-'1';
    if(fCol<0 || fCol>7 || fRow<0 || fRow>7){return false;}
    if(tCol<0 || tCol>7 || tRow<0 || tRow>7){return false;}
    from = fRow*8+fCol;
    to = tRow*8+tCol;
    promotion = -1;
    if(s.size()==5){
        char p = s[4];
        if(p=='q' || p=='Q'){promotion = whiteToMove ? WQ : BQ;}
        else if(p=='r' || p=='R'){promotion = whiteToMove ? WR : BR;}
        else if(p=='b' || p=='B'){promotion = whiteToMove ? WB : BB;}
        else if(p=='n' || p=='N'){promotion = whiteToMove ? WN : BN;}
        else{return false;}
    }
    return true;
}
std::string moveToSAN(const Board &b,int from,int to,int promotion){
    int piece = -1;
    std::uint64_t fromMask = 1ULL<<from;
    for(int p=0;p<12;p++){
        if(b.pieces[p] & fromMask){
            piece = p;
            break;
        }
    }
    if(piece==-1){return moveToStr(from,to,promotion);}

    if(piece==WK || piece==BK){
        if(to-from==2){return "O-O";}
        if(to-from==-2){return "O-O-O";}
    }

    bool isPawn = (piece==WP || piece==BP);
    bool isCapture = (b.BitBoard & (1ULL<<to)) || (isPawn && to==b.enPassantSq);

    std::string s;
    constexpr char pieceLetters[6] = {' ','N','B','R','Q','K'};
    if(!isPawn){
        s += pieceLetters[piece%6];
    }else if(isCapture){
        s += char('a'+(from%8));
    }

    if(isCapture){s += 'x';}
    s += char('a'+(to%8));
    s += char('1'+(to/8));

    if(promotion==WN || promotion==BN){s += "=N";}
    else if(promotion==WB || promotion==BB){s += "=B";}
    else if(promotion==WR || promotion==BR){s += "=R";}
    else if(promotion==WQ || promotion==BQ){s += "=Q";}

    return s;
}
uint64_t ZobristPiece[12][64];
uint64_t ZobristSide;
uint64_t ZobristCastle[16];
uint64_t ZobristEP[65]; // 0-63 for squares, 64 for no-EP

uint64_t NextRand(uint64_t& state){
    state ^= state >> 12;
    state ^= state << 25;
    state ^= state >> 27;
    return state * 0x2545F4914F6CDD1DULL;
}

void InitZobrist(){
    uint64_t seed = 0x98F107;
    for(int p=0;p<12;p++){
        for(int sq=0;sq<64;sq++){
            ZobristPiece[p][sq] = NextRand(seed);
        }
    }
    ZobristSide = NextRand(seed);
    for(int i=0;i<16;i++){ZobristCastle[i] = NextRand(seed);}
    for(int i=0;i<65;i++){ZobristEP[i] = NextRand(seed);}
}

uint64_t HashBoard(const Board& b,bool turn){
    uint64_t h = 0;
    for(int p=0;p<12;p++){
        uint64_t bits = b.pieces[p];
        while(bits){
            int sq = __builtin_ctzll(bits);
            h ^= ZobristPiece[p][sq];
            bits &= bits - 1;
        }
    }
    if(turn){h ^= ZobristSide;}
    h ^= ZobristCastle[b.castlingRights & 15];
    h ^= ZobristEP[b.enPassantSq == -1 ? 64 : b.enPassantSq];
    return h;
}

bool IsRepetition(const History& hist,uint64_t key){
    for(int i=hist.ply-2;i>=0;i-=2){
        if(hist.keys[i]==key){return true;}
    }
    return false;
}