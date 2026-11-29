#include <cstdint>
#include <cstdlib>
#include<array>
#include<iostream>
struct Move{
    int8_t from;
    int8_t to;
};

//converts a given a number to 2D coordinates
struct Coord_2D{
    int8_t from[2];
    int8_t to[2];
    Coord_2D(int source, int destination){
        from[0]=abs(source/8);
        from[1]=abs(source%8);
        to[0]=abs(destination/8);
        to[1]=abs(destination%8);
    }
    int index(int row, int col){
        return (row * 8) + col;
    }
};
bool isWhitePiece(char piece){
    if(piece>='A' && piece <= 'Z'){
        return true;
    }
    return false;
}
bool isBlackPiece(char piece){
    if(piece>='a' && piece<='z'){
        return true;
    }
    return false;
}
bool isEmptySquare(char piece){
    if(piece=='.'){
        return true;
    }
    return false;
}

bool canMovePawnForward(
    const std::array<char,64>& board,
    int from,
    int to
){
    if(from <0 || from >=64 || to <0 || to >=64){return false;}
    if(board[from] == 'P'){
        if(from >= 48 && from <= 55){
            if(from-to == 16){
                if(board[from-8] == '.' && board[from-16] == '.'){return true;}
            }
            else if(from-to == 8){
                if(board[from-8] == '.'){
                    return true;
                }
            }
        }
        else{
            if(from >=8 && from-to == 8 && board[from-8] == '.'){
                return true;
            }
        }
        return false;
    }
    else if(board[from] == 'p'){
        if(from >= 8 && from <= 15){
            if(to-from == 16){
                if(board[from+8] == '.' && board[from+16] == '.'){
                    return true;
                }
            }
            else if(to-from == 8){
                if(board[from+8] == '.'){
                    return true;
                }
            }
        }
        else{
            if(from <=55 && to - from == 8 && board[from+8] == '.'){
                return true;
            }
        }
        return false;
    }
    return false;
}

bool canPawnCapture(const std::array<char,64> & board,
    int from,
    int to){
        if(from < 0 || from >= 64 || to < 0 || to >= 64){
            return false;//it was the same idiot
        }
        if(board[from]=='P' && board[to]!='.'){
            if(board[to]>='a' && board[to]<='z')
                if((from-to==9 || from-to==7) &&
                    ((to%8 - from%8)==1 || (to%8 - from%8)==-1)){
                    return true;
                }
            }else if(board[from]=='p' && board[to]!='.'){
                if(board[to]>='A' && board[to]<='Z'){
                    if((to-from==9 || to-from==7) && 
                        ((to%8 - from%8)==1 || (to%8 - from%8)==-1)){
                        return true;
                    }
                }
            }
    return false;
}

bool canKnightMove(const std::array<char, 64>& board,
                   int from,
                   int to){
                       if(from < 0 || from >= 64 || to < 0 || to >= 64){
                           return false;//it was the same idiot AGAIN!
                       }
                       if(board[from]!='N' && board[from]!='n'){return false;}
                       if(board[from]=='N' && ((board[to]>='a' && board[to]<='z') || board[to]=='.')){
                           if((abs(from/8 - to/8) == 2 && abs(from%8 - to%8)==1) ||
                               (abs(from/8 - to/8) == 1 && abs(from%8 - to%8)==2)){
                                   return true;
                               }
                       }
                       else if(board[from]=='n' && ((board[to]>='A' && board[to]<='Z')|| board[to]=='.')){
                           if((abs(from/8 - to/8) == 2 && abs(from%8 - to%8)==1) ||
                               (abs(from/8 - to/8) == 1 && abs(from%8 - to%8)==2)){
                                   return true;
                               }
                       }
                       return false;
                   }

char piece_type(int num, const std::array<char,64> &board){
    if(board[num]=='.'){
        return '.';
    }
    else if(isWhitePiece(board[num])){
        return 'W';
    }
    return 'B';
}

bool canBishopMove(
    const std::array<char, 64>& board,
    int from,
    int to,
    bool piece_check = true
){
    if(from < 0 || from >= 64 || to < 0 || to >= 64){
        return false;
    }
    if(piece_check){
        if(board[from] != 'B' && board[from] != 'b') {return false;}
    }
    Coord_2D Coord = {from, to};

    int rowDiff = Coord.to[0] - Coord.from[0];
    int colDiff = Coord.to[1] - Coord.from[1];

    if(abs(rowDiff) != abs(colDiff) || rowDiff == 0){
        return false;
    }

    int rowStep = (rowDiff > 0) ? 1 : -1;
    int colStep = (colDiff > 0) ? 1 : -1;

    int row = Coord.from[0] + rowStep;
    int col = Coord.from[1] + colStep;

    while(row != Coord.to[0] && col != Coord.to[1]){

        if(board[Coord.index(row, col)] != '.'){
            return false;
        }
        row += rowStep;
        col += colStep;
    }
    if(piece_type(to, board) == piece_type(from, board)){
        return false;
    }
    return true;
}

bool canRookMove(const std::array<char,64> &board,
        int from,
        int to,
        bool piece_check = true){
    if(from < 0 || from >=64 || to < 0 || to>= 64){return false;}
    if(piece_check){
    if(board[from] != 'R' && board[from] != 'r'){return false;}
    }
    if(from==to){return false;}
    Coord_2D coord = {from,to};
    if(coord.from[0] == coord.to[0]){
        if(piece_type(from,board) == piece_type(to,board)){return false;}
        while(coord.from[1] != coord.to[1]){
            coord.from[1] += coord.from[1] < coord.to[1] ? +1 : -1;
            if(coord.from[1] == coord.to[1]){return true;}
            if(board[coord.index(coord.from[0], coord.from[1])] != '.'){return false;}
        }
    }
    if(coord.from[1] == coord.to[1]){
        if(piece_type(from,board) == piece_type(to,board)){return false;}
        while(coord.from[0] != coord.to[0]){
            coord.from[0] += coord.from[0] < coord.to[0] ? +1 : -1;
            if(coord.from[0] == coord.to[0]){return true;}
            if(board[coord.index(coord.from[0], coord.from[1])] != '.'){return false;}
        }
    }
    return false;
}

bool canQueenMove(const std::array<char,64> &board,
        int from,
        int to){
    if(from < 0 || from >=64 || to < 0 || to >= 64){return false;}
    if(board[from] != 'Q' && board[from] != 'q'){return false;}
    if(canRookMove(board,from,to,false) || canBishopMove(board,from,to,false)){return true;}
    return false;
}

bool canKingMove(const std::array<char,64> &board,
        int from,
        int to){
    if(from < 0 || from >= 64 || to <0 || to >= 64){return false;}
    if(board[from] != 'K' && board[from] != 'k'){return false;}
    if(from == to){return false;}
    Coord_2D Coord = {from,to};
    int rowDiff = std::abs(Coord.to[0] - Coord.from[0]);
    int colDiff = std::abs(Coord.to[1] - Coord.from[1]);
    if(rowDiff >1 || colDiff>1){return false;}
    if(piece_type(from,board) == piece_type(to,board)){return false;}
    return true;
}

bool canPieceMove(const std::array<char,64> &board,
        int from,
        int to){
    if(from < 0 || from >= 64 || to <0 || to >= 64){return false;}
    switch (board[from]){
        case 'p':
        case 'P':
            return canPawnCapture(board,from,to) || canMovePawnForward(board,from,to);
        case 'n':
        case 'N':
            return canKnightMove(board,from,to);
        case 'b':
        case 'B':
            return canBishopMove(board,from,to);
        case 'r':
        case 'R':
            return canRookMove(board,from,to);
        case 'q':
        case 'Q':
            return canQueenMove(board,from,to);
        case 'k':
        case 'K':
            return canKingMove(board,from,to);
        default:
            return false;
    }
}

bool isSquareAttacked(const std::array<char,64> &board,
        int to,
        char attackerColor){
    if(to<0 || to>=64){return false;}//i have no idea why i added it, a habit maybe?
    for(int i=0;i<64;i++){
        if(piece_type(i,board)==attackerColor){
            if(canPieceMove(board,i,to)){
                return true;
            }
        }
    }
    return false;
}

bool isInCheck(const std::array<char,64> &board,
        char kingColor){
    char kingChar = (kingColor=='W') ? 'K' : 'k';
    char enemyColor = (kingColor=='W') ? 'B' : 'W';
    for(int i = 0;i<64;i++){
        if(board[i]==kingChar){
            return isSquareAttacked(board,i,enemyColor);
        }
    }
    return false;
}

bool isLegalMove(const std::array<char,64> &board,
        int from,
        int to){
    if(!canPieceMove(board,from,to)){return false;}
    char movingSide = piece_type(from,board);
    std::array <char,64> tempboard = board;
    tempboard[to]=tempboard[from];
    tempboard[from]='.';
    return !isInCheck(tempboard,movingSide);
}

int main(){
    std::array<char,64> board{
        'r','n','b','q','k','b','n','r',
        'p','p','p','p','p','p','p','p', 
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        'P','P','P','P','P','P','P','P',
        'R','N','B','Q','K','B','N','R'
    };
    std::cout<<"<----------------Tests------------------->"<<std::endl;
    return EXIT_SUCCESS;
}
