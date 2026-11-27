#include <cstdint>
#include <cstdlib>
#include<array>
#include<iostream>
struct Move{
    int8_t from;
    int8_t to;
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
    const std::array<char, 64>& board,
    int from,
    int to
){
    if(from < 0 || from >= 64 || to < 0 || to >= 64){
        return false;//because some idiot asked me to do it
    }
    if( board[from]=='P'){
        if(from >=8 && from<=15){
            if(to-from==16){
                if(board[from+8] == '.' && board[from+16] == '.'){
                    return true;
                }
            }else if(to-from==8){
                if(board[from+8] == '.'){
                    return true;
                }
            }
        } 
        else{
            if(from<=55 && board[from+8]=='.' && to-from==8){
                return true;//expected an instant promotion
            }else{
                return false;
            }
        }
        return false;
    }
//For black, because i keep on forgetting
    else if(board[from]=='p'){
        if(from<=55 && from>=48){
            if(from-to==16 && board[from-8]=='.' && board[from-16] == '.'){
                return true;
            }else if(from-to==8 && board[from-8]=='.'){
                return true;
            }
        }
        else{
            if( from>=8 && board[from-8]=='.' && from-to==8){
                return true;
            }else{
                return false;
            }
            return false;
        }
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
                if((to-from==9 || to-from==7) &&
                    ((to%8 - from%8)==1 || (to%8 - from%8)==-1)){
                    return true;
                }
            }else if(board[from]=='p' && board[to]!='.'){
                if(board[to]>='A' && board[to]<='Z'){
                    if((from-to==9 || from-to==7) && 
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

bool canBishopMove(
    const std::array<char, 64>& board,
    int from,
    int to){

    if(board[from]!='B' || board[from]!='b'){return false;}
    
    return false;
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