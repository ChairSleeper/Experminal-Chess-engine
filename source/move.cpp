#include"move.h"
#include"board.h"
#include<array>
#include<cstdlib>
#include<cstdint>
#include<vector>

constexpr std::uint64_t FILE_B = 0x0202020202020202ULL;
constexpr std::uint64_t FILE_G = 0x4040404040404040ULL;

constexpr std::uint8_t CASTLE_WK = 0b0001;
constexpr std::uint8_t CASTLE_WQ = 0b0010;
constexpr std::uint8_t CASTLE_BK = 0b0100;
constexpr std::uint8_t CASTLE_BQ = 0b1000;

constexpr std::array<std::uint64_t,64> GenerateKnightAttacks(){
    std::array<std::uint64_t,64> attacks{};
    for(int sq=0;sq<64;sq++){
        std::uint64_t bit = 1ULL<<sq;
        std::uint64_t mask = 0ULL;
        mask |= (bit & ~FILE_H)<<17;
        mask |= (bit & ~FILE_A)<<15;
        mask |= (bit & ~(FILE_G | FILE_H))<<10;
        mask |= (bit & ~(FILE_A | FILE_B))<<6;
        mask |= (bit & ~(FILE_G | FILE_H))>>6;
        mask |= (bit & ~(FILE_A | FILE_B))>>10;
        mask |= (bit & ~FILE_H)>>15;
        mask |= (bit & ~FILE_A)>>17;
        attacks[sq] = mask;
    }
    return attacks;
}

constexpr std::array<std::uint64_t,64> GenerateKingAttacks(){
    std::array<std::uint64_t,64> attacks{};
    for(int sq=0;sq<64;sq++){
        std::uint64_t bit = 1ULL<<sq;
        std::uint64_t mask = 0ULL;
        mask |= bit<<8;
        mask |= bit>>8;
        mask |= (bit & ~FILE_H)<<1;
        mask |= (bit & ~FILE_A)>>1;
        mask |= (bit & ~FILE_H)<<9;
        mask |= (bit & ~FILE_A)<<7;
        mask |= (bit & ~FILE_H)>>7;
        mask |= (bit & ~FILE_A)>>9;
        attacks[sq] = mask;
    }
    return attacks;
}

constexpr std::array<std::uint64_t,64> KNIGHT_ATTACKS = GenerateKnightAttacks();
constexpr std::array<std::uint64_t,64> KING_ATTACKS = GenerateKingAttacks();

bool IsStraightClear(const Board &b,int from,int to){
    if(from==to || from<0 || from>63 || to<0 || to>63){return false;}
    std::uint64_t fromMask = 1ULL<<from;
    int rowDiff = (to/8)-(from/8);
    int colDiff = (to%8)-(from%8);
    if(rowDiff==0 && colDiff!=0){
        int step = std::abs(colDiff);
        if(colDiff>0){
            for(int i=1;i<step;i++){
                if((fromMask<<1ULL) & b.BitBoard){return false;}
                fromMask<<=1;
            }
        }
        else{
            for(int i=1;i<step;i++){
                if((fromMask>>1ULL) & b.BitBoard){return false;}
                fromMask>>=1;
            }
        }
        return true;
    }
    else if(colDiff==0 && rowDiff!=0){
        int step = std::abs(rowDiff);
        if(rowDiff>0){
            for(int i=1;i<step;i++){
                if((fromMask<<8ULL) & b.BitBoard){return false;}
                fromMask<<=8;
            }
        }
        else{
            for(int i=1;i<step;i++){
                if((fromMask>>8ULL) & b.BitBoard){return false;}
                fromMask>>=8;
            }
        }
        return true;
    }
    return false;
}

bool IsDiagonalClear(const Board &b,int from,int to){
    if(from==to || from<0 || from>63 || to<0 || to>63){return false;}
    std::uint64_t fromMask = 1ULL<<from;
    int rowDiff = (to/8)-(from/8);
    int colDiff = (to%8)-(from%8);
    if(std::abs(rowDiff)!=std::abs(colDiff)){return false;}
    int step = std::abs(rowDiff);
    if(rowDiff>0 && colDiff>0){
        for(int i=1;i<step;i++){
            if((fromMask<<9ULL) & b.BitBoard){return false;}
            fromMask<<=9;
        }
    }
    else if(rowDiff>0 && colDiff<0){
        for(int i=1;i<step;i++){
            if((fromMask<<7ULL) & b.BitBoard){return false;}
            fromMask<<=7;
        }
    }
    else if(rowDiff<0 && colDiff>0){
        for(int i=1;i<step;i++){
            if((fromMask>>7ULL) & b.BitBoard){return false;}
            fromMask>>=7;
        }
    }
    else if(rowDiff<0 && colDiff<0){
        for(int i=1;i<step;i++){
            if((fromMask>>9ULL) & b.BitBoard){return false;}
            fromMask>>=9;
        }
    }
    return true;
}

bool IsSquareAttacked(const Board &b,int sq,bool byWhite){
    if(sq<0 || sq>63){return false;}
    std::uint64_t sqMask = 1ULL<<sq;

    if(byWhite){
        if((((sqMask & ~FILE_A)>>9) | ((sqMask & ~FILE_H)>>7)) & b.pieces[WP]){return true;}
    }
    else{
        if((((sqMask & ~FILE_A)<<7) | ((sqMask & ~FILE_H)<<9)) & b.pieces[BP]){return true;}
    }

    if(KNIGHT_ATTACKS[sq] & b.pieces[byWhite ? WN : BN]){return true;}
    if(KING_ATTACKS[sq] & b.pieces[byWhite ? WK : BK]){return true;}

    std::uint64_t straightAttackers = byWhite ? (b.pieces[WR] | b.pieces[WQ]) : (b.pieces[BR] | b.pieces[BQ]);
    while(straightAttackers){
        int attackerSq = __builtin_ctzll(straightAttackers);
        if(IsStraightClear(b,attackerSq,sq)){return true;}
        straightAttackers &= (straightAttackers-1);
    }

    std::uint64_t diagAttackers = byWhite ? (b.pieces[WB] | b.pieces[WQ]) : (b.pieces[BB] | b.pieces[BQ]);
    while(diagAttackers){
        int attackerSq = __builtin_ctzll(diagAttackers);
        if(IsDiagonalClear(b,attackerSq,sq)){return true;}
        diagAttackers &= (diagAttackers-1);
    }

    return false;
}

bool IsInCheck(const Board &b,bool whiteKing){
    std::uint64_t kingBB = b.pieces[whiteKing ? WK : BK];
    if(kingBB==0ULL){return false;}
    int kingSq = __builtin_ctzll(kingBB);
    return IsSquareAttacked(b,kingSq,!whiteKing);
}

bool CanPawnMove(const Board &b,int from,int to){
    if(from==to || from<0 || from>63 || to<0 || to>63){return false;}
    std::uint64_t fromMask = 1ULL<<from;
    std::uint64_t toMask = 1ULL<<to;
    int fromRow = from/8;
    int fromCol = from%8;
    int toRow = to/8;
    int toCol = to%8;
    int rowDiff = toRow-fromRow;
    int colDiff = toCol-fromCol;
    if(fromMask & b.pieces[WP]){
        if(colDiff==0 && rowDiff==1 && !(toMask & b.BitBoard)){return true;}
        if(colDiff==0 && rowDiff==2 && fromRow==1 && !(toMask & b.BitBoard) && !((fromMask<<8ULL) & b.BitBoard)){return true;}
        if(std::abs(colDiff)==1 && rowDiff==1 && (toMask & b.Black)){return true;}
        if(std::abs(colDiff)==1 && rowDiff==1 && to==b.enPassantSq){return true;}
    }
    else if(fromMask & b.pieces[BP]){
        if(colDiff==0 && rowDiff==-1 && !(toMask & b.BitBoard)){return true;}
        if(colDiff==0 && rowDiff==-2 && fromRow==6 && !(toMask & b.BitBoard) && !((fromMask>>8ULL) & b.BitBoard)){return true;}
        if(std::abs(colDiff)==1 && rowDiff==-1 && (toMask & b.White)){return true;}
        if(std::abs(colDiff)==1 && rowDiff==-1 && to==b.enPassantSq){return true;}
    }
    return false;
}

bool CanKnightMove(const Board &b,int from,int to){
    if(from==to || from<0 || from>63 || to<0 || to>63){return false;}
    std::uint64_t fromMask = 1ULL<<from;
    std::uint64_t toMask = 1ULL<<to;
    bool isWhiteKnight = (fromMask & b.pieces[WN]) && !(toMask & b.White);
    bool isBlackKnight = (fromMask & b.pieces[BN]) && !(toMask & b.Black);
    if(isWhiteKnight || isBlackKnight){
        return (KNIGHT_ATTACKS[from] & toMask)!=0;
    }
    return false;
}

bool CanBishopMove(const Board &b,int from,int to){
    if(from==to || from<0 || from>63 || to<0 || to>63){return false;}
    std::uint64_t fromMask = 1ULL<<from;
    std::uint64_t toMask = 1ULL<<to;
    bool isWhiteBishop = (fromMask & b.pieces[WB]) && !(toMask & b.White);
    bool isBlackBishop = (fromMask & b.pieces[BB]) && !(toMask & b.Black);
    if(isWhiteBishop || isBlackBishop){
        return IsDiagonalClear(b,from,to);
    }
    return false;
}

bool CanRookMove(const Board &b,int from,int to){
    if(from==to || from<0 || from>63 || to<0 || to>63){return false;}
    std::uint64_t fromMask = 1ULL<<from;
    std::uint64_t toMask = 1ULL<<to;
    bool isWhiteRook = (fromMask & b.pieces[WR]) && !(toMask & b.White);
    bool isBlackRook = (fromMask & b.pieces[BR]) && !(toMask & b.Black);
    if(isWhiteRook || isBlackRook){
        return IsStraightClear(b,from,to);
    }
    return false;
}

bool CanQueenMove(const Board &b,int from,int to){
    if(from==to || from<0 || from>63 || to<0 || to>63){return false;}
    std::uint64_t fromMask = 1ULL<<from;
    std::uint64_t toMask = 1ULL<<to;
    bool isWhiteQueen = (fromMask & b.pieces[WQ]) && !(toMask & b.White);
    bool isBlackQueen = (fromMask & b.pieces[BQ]) && !(toMask & b.Black);
    if(isWhiteQueen || isBlackQueen){
        return IsStraightClear(b,from,to) || IsDiagonalClear(b,from,to);
    }
    return false;
}

bool CanKingMove(const Board &b,int from,int to){
    if(from==to || from<0 || from>63 || to<0 || to>63){return false;}
    std::uint64_t fromMask = 1ULL<<from;
    std::uint64_t toMask = 1ULL<<to;
    bool isWhiteKing = (fromMask & b.pieces[WK]) && !(toMask & b.White);
    bool isBlackKing = (fromMask & b.pieces[BK]) && !(toMask & b.Black);
    if(isWhiteKing){
        if((KING_ATTACKS[from] & toMask)!=0){return true;}
        if(from==4 && to==6 && (b.castlingRights & CASTLE_WK)){
            if(!(b.BitBoard & ((1ULL<<5) | (1ULL<<6))) && (b.pieces[WR] & (1ULL<<7))){
                if(!IsSquareAttacked(b,4,false) && !IsSquareAttacked(b,5,false) && !IsSquareAttacked(b,6,false)){return true;}
            }
        }
        if(from==4 && to==2 && (b.castlingRights & CASTLE_WQ)){
            if(!(b.BitBoard & ((1ULL<<1) | (1ULL<<2) | (1ULL<<3))) && (b.pieces[WR] & (1ULL<<0))){
                if(!IsSquareAttacked(b,4,false) && !IsSquareAttacked(b,3,false) && !IsSquareAttacked(b,2,false)){return true;}
            }
        }
    }
    else if(isBlackKing){
        if((KING_ATTACKS[from] & toMask)!=0){return true;}
        if(from==60 && to==62 && (b.castlingRights & CASTLE_BK)){
            if(!(b.BitBoard & ((1ULL<<61) | (1ULL<<62))) && (b.pieces[BR] & (1ULL<<63))){
                if(!IsSquareAttacked(b,60,true) && !IsSquareAttacked(b,61,true) && !IsSquareAttacked(b,62,true)){return true;}
            }
        }
        if(from==60 && to==58 && (b.castlingRights & CASTLE_BQ)){
            if(!(b.BitBoard & ((1ULL<<57) | (1ULL<<58) | (1ULL<<59))) && (b.pieces[BR] & (1ULL<<56))){
                if(!IsSquareAttacked(b,60,true) && !IsSquareAttacked(b,59,true) && !IsSquareAttacked(b,58,true)){return true;}
            }
        }
    }
    return false;
}

bool CanPieceMove(const Board &b,int from,int to){
    return CanPawnMove(b,from,to)
        || CanKnightMove(b,from,to)
        || CanBishopMove(b,from,to)
        || CanRookMove(b,from,to)
        || CanQueenMove(b,from,to)
        || CanKingMove(b,from,to);
}

void MakeMove(Board &b,int from,int to,int promotion){
    std::uint64_t fromMask = 1ULL<<from;
    std::uint64_t toMask = 1ULL<<to;
    int movedPiece = -1;
    for(int p=0;p<12;p++){
        if(b.pieces[p] & fromMask){
            movedPiece = p;
            break;
        }
    }
    if(movedPiece==-1){return;}

    //Clear destination square (standard capture)
    for(int p=0;p<12;p++){
        b.pieces[p] &= ~toMask;
    }

    //En passant capture
    if(movedPiece==WP && to==b.enPassantSq){
        b.pieces[BP] &= ~(1ULL<<(to-8));
    }
    else if(movedPiece==BP && to==b.enPassantSq){
        b.pieces[WP] &= ~(1ULL<<(to+8));
    }

    //Move piece
    b.pieces[movedPiece] &= ~fromMask;
    b.pieces[movedPiece] |= toMask;

    //Castling rook movement
    if(movedPiece==WK && from==4 && to==6){
        b.pieces[WR] &= ~(1ULL<<7);
        b.pieces[WR] |= (1ULL<<5);
    }
    else if(movedPiece==WK && from==4 && to==2){
        b.pieces[WR] &= ~(1ULL<<0);
        b.pieces[WR] |= (1ULL<<3);
    }
    else if(movedPiece==BK && from==60 && to==62){
        b.pieces[BR] &= ~(1ULL<<63);
        b.pieces[BR] |= (1ULL<<61);
    }
    else if(movedPiece==BK && from==60 && to==58){
        b.pieces[BR] &= ~(1ULL<<56);
        b.pieces[BR] |= (1ULL<<59);
    }

    //Pawn promotion (defaults to Queen if promotion == -1)
    if(movedPiece==WP && (to/8)==7){
        b.pieces[WP] &= ~toMask;
        b.pieces[promotion!=-1 ? promotion : WQ] |= toMask;
    }
    else if(movedPiece==BP && (to/8)==0){
        b.pieces[BP] &= ~toMask;
        b.pieces[promotion!=-1 ? promotion : BQ] |= toMask;
    }

    //Update en passant target square
    if(movedPiece==WP && (to-from)==16){
        b.enPassantSq = from+8;
    }
    else if(movedPiece==BP && (from-to)==16){
        b.enPassantSq = from-8;
    }
    else{
        b.enPassantSq = -1;
    }

    //Update castling rights
    if(from==4 || from==7 || to==7){b.castlingRights &= ~CASTLE_WK;}
    if(from==4 || from==0 || to==0){b.castlingRights &= ~CASTLE_WQ;}
    if(from==60 || from==63 || to==63){b.castlingRights &= ~CASTLE_BK;}
    if(from==60 || from==56 || to==56){b.castlingRights &= ~CASTLE_BQ;}

    b.UpdateBoard();
}

bool IsLegalMove(const Board &b,int from,int to){
    if(!CanPieceMove(b,from,to)){return false;}
    bool isWhite = ((1ULL<<from) & b.White)!=0;
    Board copy = b;
    MakeMove(copy,from,to);
    return !IsInCheck(copy,isWhite);
}

std::vector<Move> GenerateLegalMoves(const Board &b,bool whiteToMove){
    std::vector<Move> moves;
    moves.reserve(64);
    std::uint64_t friendly = whiteToMove ? b.White : b.Black;
    while(friendly){
        int from = __builtin_ctzll(friendly);
        friendly &= (friendly-1);
        for(int to=0;to<64;to++){
            if(!IsLegalMove(b,from,to)){continue;}
            bool isWhitePromo = whiteToMove && ((1ULL<<from) & b.pieces[WP]) && (to/8)==7;
            bool isBlackPromo = !whiteToMove && ((1ULL<<from) & b.pieces[BP]) && (to/8)==0;
            if(isWhitePromo){
                moves.push_back({from,to,WQ});
                moves.push_back({from,to,WR});
                moves.push_back({from,to,WB});
                moves.push_back({from,to,WN});
            }
            else if(isBlackPromo){
                moves.push_back({from,to,BQ});
                moves.push_back({from,to,BR});
                moves.push_back({from,to,BB});
                moves.push_back({from,to,BN});
            }
            else{
                moves.push_back({from,to,-1});
            }
        }
    }
    return moves;
}