#include <iostream>
#include<array>
#include "figuren.h"
#include <string>
#include <iomanip>
using namespace std;

//GAME OVER KORRIGIERT
//Eingabeformatierung KORRIGIERT
//BISHOP RULE IST RICHTIG GEMACHT

struct ChessField{
   int x   ;
   char y ;
   Figuren piece ;

};

struct Pos
{
    char col;
    int row;
};
struct Move
{
    Pos from;
    Pos to;
};

//Global variables
Move playerMove ; //the Player Move from structure , each move has a Pos and each Pos has a Row and Col
Turn turn = PLAYER1 ; //player 1 has white pieces , player 2 has black pieces | Player 1 starts the game
int movingNumber = 0 ; //refers to the movingNumber we are doing in the game
bool gameOver = false ; //variable to use to check if the game is over or not



//Aufgabe 1,3
bool checkMoving(ChessField arr[8][8],Move move){
//    cout<<"-----------------------------------"<<endl ;
//    cout<<"ROW FROM : "<<move.from.row<<endl ;
//    cout<<"COL FROM : "<<int(move.from.col)-97<<endl ;
//    cout<<"ROW TO : "<<move.to.row<<endl ;
//    cout<<"COL TO : "<<int(move.to.col)-97<<endl ;
//    cout<<"-----------------------------------"<<endl ;
    bool canMove = true ;
    if(arr[move.from.row][int(move.from.col)-97].piece==Figuren::EMPTY){
       canMove = false ;
    }
    if((move.from.row>8 || (int(move.from.col)-97)>8) || (move.to.row>8 || (int(move.to.col)-97)>8)){
        canMove = false ;
    }
    return canMove ;
}

//Aufgabe 1,2
//Creation of board help functions
void PLaceKing(int i , int j  ,ChessField arr [8][8] , Figuren f){
    if(j==4){
        arr[i][j].x = i ;
        arr[i][j].y = j ;
        arr[i][j].piece = f ;
    }
}
void PlaceQueen(int i , int j  ,ChessField arr [8][8] , Figuren f){
    if(j==3){
        arr[i][j].x = i ;
        arr[i][j].y = j ;
        arr[i][j].piece = f ;
    }
}
void PlaceBishop(int i , int j  ,ChessField arr [8][8] , Figuren f){
    if(j==2 || j==5){
        arr[i][j].x = i ;
        arr[i][j].y = j ;
        arr[i][j].piece = f ;
    }
}
void PlaceKNight(int i , int j  ,ChessField arr [8][8] , Figuren f){
    if(j==1 || j==6){
        arr[i][j].x = i ;
        arr[i][j].y = j ;
        arr[i][j].piece = f ;
    }
}
void PLacePawn(int i , int j  ,ChessField arr [8][8] , Figuren f){
        arr[i][j].x = i ;
        arr[i][j].y = j ;
        arr[i][j].piece = f ;
}
void PlaceRook(int i , int j  ,ChessField arr [8][8] , Figuren f){
    if(j==0 || j==7){
        arr[i][j].x = i ;
        arr[i][j].y = j ;
        arr[i][j].piece = f ;
    }
}

//Creating every line of the Chess Board
void CreateChessLigne(int i, int j,ChessField arr [8][8] ){
    if(i==0 || i==1){
        //Black PLayer Pieces
        if(i==0){
            PlaceRook(i,j,arr,Figuren::b_ROOK);
            PlaceKNight(i,j,arr,Figuren::b_KNIGHT);
            PlaceBishop(i,j,arr,Figuren::b_BISHOP);
            PlaceQueen(i,j,arr,Figuren::b_QUEEN);
            PLaceKing(i,j,arr,Figuren::b_KING);
        }else{
            //Only pawn
            PLacePawn(i,j,arr,Figuren::b_PAWN);
        }
    }else{
        //White PLayer Pieces
        if(i==7){
            PlaceRook(i,j,arr,Figuren::w_ROOK);
            PlaceKNight(i,j,arr,Figuren::w_KNIGHT);
            PlaceBishop(i,j,arr,Figuren::w_BISHOP);
            PlaceQueen(i,j,arr,Figuren::w_QUEEN);
            PLaceKing(i,j,arr,Figuren::w_KING);
        }else{
            //Only pawn
            PLacePawn(i,j,arr,Figuren::w_PAWN);
        }
    }
}

//Get the name of the piece from the Enum type
//Exemple Figure::w_KING -> "w_King"
string getPieceName(Figuren  f){
    switch(f){
        case Figuren::w_KING:return "w_King";
        break;
        case Figuren::w_QUEEN:return "w_Quen";
        break;
        case Figuren::w_ROOK:return "w_Rook";
        break;
        case Figuren::w_BISHOP:return "w_Bshp";
        break;
        case Figuren::w_KNIGHT:return "w_Kght";
        break;
        case Figuren::w_PAWN:return "w_Pawn";
        break;
        case Figuren::b_KING:return "b_King";
        break;
        case Figuren::b_QUEEN:return "b_Quen";
        break;
        case Figuren::b_ROOK:return "b_Rook";
        break;
        case Figuren::b_BISHOP: return "b_Bshp";
        break;
        case Figuren::b_KNIGHT:return "b_Kght";
        break;
        case Figuren::b_PAWN: return "b_Pawn";
        break;

        default: return "------" ;
    }
}

//Creating the board using Place+NameOfPiece function
void CreateBoard(ChessField arr[8][8]) {
    // 0 1 6 7 lignes
    for(int i=0;i<8;i++){
            for(int j = 0 ; j<8; j++){
               if(i==0 || i==1 || i==6 || i==7){
                CreateChessLigne(i,j,arr) ;
               }
               else{
                arr[i][j].x = i ;
                arr[i][j].y = j ;
                arr[i][j].piece = Figuren::EMPTY ;
              }
            }
    }
}

void ShowChessTable(ChessField arr[8][8]){
    cout<<"----------------------------------------------------------------"<<endl ;
    for(char j='a';j<='h';j++){
            cout<<"    "<<j<<setw(7);
    }
    cout<<"\n" ;
    for(int i=0;i<8;i++){
        cout<<i<<"|" ;
        for(int j=0;j<8;j++){
            cout<<""<<getPieceName(arr[i][j].piece)<<"  ";
        }
        cout<<endl ;
    }
    cout<<"----------------------------------------------------------------"<<endl ;

}

//PLayer can move only his own pieces and target only enemy pieces
bool playerCanMovePiece(ChessField arr[8][8] , Turn myTurn){
    Figuren fromPiece = arr[playerMove.from.row][int(playerMove.from.col)-97].piece ;
    Figuren targetPiece = arr[playerMove.to.row][int(playerMove.to.col)-97].piece ;
    bool result = true ;
    //CHECK IF HE IS MOVING HIS OWN PIECE
    if(myTurn==PLAYER2 && getPieceName(fromPiece)[0]=='w'){
        cout<<"ERROR CAN MOVE PLAYER 2"<<endl ;
        result = false ;
    }
    if(myTurn==PLAYER1 && getPieceName(fromPiece)[0]=='b'){
        cout<<"ERROR CAN MOVE PLAYER 1"<<endl ;
        result = false ;
    }

    //CHECK IF HE IS TARGETIING AN EMPTY OR ENEMY PIECE
    if(myTurn==PLAYER2 && (getPieceName(targetPiece)[0]!='w' && getPieceName(targetPiece)[0]!='-')){
        cout<<"PLAYER 2 TARGETING HIS OWN PIECE"<<endl ;
        result = false ;
    }

    if(myTurn==PLAYER1 && (getPieceName(targetPiece)[0]!='b' && getPieceName(targetPiece)[0]!='-')){
        cout<<"PLAYER 1 TARGETING HIS OWN PIECE"<<endl ;
        result = false ;
    }
    cout<<"Player can move his piece : "<<result<<endl ;
    return result ;
}

//Aufgabe 1.4
bool AdvancedMovingCheck(ChessField arr [8][8]){
    Figuren f = arr[playerMove.from.row][int(playerMove.from.col)-97].piece ;
    int posRowFrom = playerMove.from.row ;
    int posColFrom = int(playerMove.from.col)-97 ;
    int posRowTo = playerMove.to.row ;
    int posColTo = int(playerMove.to.col)-97 ;

    //Result
    bool result = true ;
    cout<<"Im tried to move : "<<getPieceName(f)<<endl ;
    //First Moving in the Game checking
    //First moving only  white Knight und white pawn can move
    cout<<"WE ARE IN MOVING NUMBER : "<<movingNumber<<endl ;
    int checkRows = posRowTo - posRowFrom ;
    int checkCols = posColTo - posColFrom ;
    if(movingNumber==0 || movingNumber==1){

        if((getPieceName(f)!="w_Kght" && getPieceName(f)!="w_Pawn" ) && movingNumber==0){
            cout<<"First moving1 error"<<endl ;
            result = false ;
        }
        if((getPieceName(f)!="b_Kght" && getPieceName(f)!="b_Pawn" ) && movingNumber==1){
             cout<<"First moving2 error"<<endl ;
             result = false ;
        }

        bool conditionRow_2_Col_1 = (abs(checkRows)==2 )&& (abs(checkCols)==1) ;
        bool conditionRow_1_Col_2 = (abs(checkRows)==1 )&& (abs(checkCols)==2) ;
        if((f==Figuren::w_KNIGHT || f==Figuren::b_KNIGHT) && ( conditionRow_2_Col_1==false && conditionRow_1_Col_2==false)){
            //We need to check that the number of moves of col is equal to number of moves on col -> moving diagonal is correct then
            cout<<"Knight moving error"<<endl ;
            cout<<abs(checkRows)<<"|"<<abs(checkCols)<<endl ;
            result = false ;
        }

    }else{
    //Rook checking :

          cout<<"ROWS FROM : "<<posRowFrom<<endl ;
          cout<<"COLS FROM : "<<posColFrom<<endl ;
          cout<<"ROWS TO : "<<posRowTo<<endl ;
          cout<<"COLS TO : "<<posColTo<<endl ;
    if((f==Figuren::w_ROOK || f==Figuren::b_ROOK) && (checkRows!=0 && checkCols!=0)){
        //He can only move on the same col or on the same row (forwards and backwards )
        //so the dfiiference between the move from and to should be 0 in the row or in the col
        cout<<"Rook moving error"<<endl ;
        result = false ;
    }

    //Bishop checking
    //Bishop can only move diagonally
    if((f==Figuren::w_BISHOP|| f==Figuren::b_BISHOP) && (abs(checkRows)!=abs(checkCols))){
        //We need to check that the number of moves of col is equal to number of moves on col -> moving diagonal is correct then
        cout<<"Bishop moving error"<<endl ;
        cout<<abs(checkRows)<<abs(checkCols)<<endl;
        result = false ;
    }

    //Knight checking
    //can move only in L position that means col+2 row+1 or col+1 row+2
    bool conditionRow_2_Col_1 = (abs(checkRows)==2 )&& (abs(checkCols)==1) ;
    bool conditionRow_1_Col_2 = (abs(checkRows)==1 )&& (abs(checkCols)==2) ;
    if((f==Figuren::w_KNIGHT || f==Figuren::b_KNIGHT) && ( conditionRow_2_Col_1==false && conditionRow_1_Col_2==false)){
        //We need to check that the number of moves of col is equal to number of moves on col -> moving diagonal is correct then
        cout<<"Knight moving error"<<endl ;
        result = false ;
    }
    }
    cout<<"Advanced Moving Check : "<<result<<endl ;

    return result ;
}

//Moving input string can be only under form (xi yj) or (xi-yj) with x,y number of Row and i,j character that refers to Col
void Read_Control_Move(ChessField arr [8][8]){
   string playerMovingString ; //The player moving in a String : Exemple (7b 5b) or (7b-5b)
   bool isChecked = true ; //Bool value to return if our conditions match or not
   do{

       if(isChecked==false){
           cout<<"Please Enter INput Like Followed Exemple: (b7 b5) or (b7-b5) "<<endl ;
       }
       getline(cin,playerMovingString) ;
       if(playerMovingString.length()==5){
           isChecked = true ;
       }else{
           isChecked = false ;
       }
       if(int(playerMovingString[2])==32 || int(playerMovingString[2])==45){
           isChecked = true ;
       }else{
           isChecked = false ;
       }

       //Checking that second char in the String is a number between 0 ..8 && the fourth char is also a number between 0..8

       bool cond1 = (int(playerMovingString[1]) - 48 >= 0) &&  (int(playerMovingString[1]) -48 < 8) ;
       bool cond2 = (int(playerMovingString[4]) -48 >= 0) &&  (int(playerMovingString[4]) -48 < 8) ;

       if(cond1 && cond2){
           isChecked = true ;
       }else{
           isChecked = false ;
       }

       if(isChecked){
           cout<<"IM CHECKED : "<<endl ;
           playerMove.from.row = (int)playerMovingString[1] -48 ;
           playerMove.from.col = playerMovingString[0] ;
           playerMove.to.row = (int)playerMovingString[4] -48;
           playerMove.to.col = playerMovingString[3] ;
//           turn==PLAYER1?cout<<"UPDATING PLAYER FROM : PLAYER 1 "<<endl:cout<<"UPDATING PLAYER FROM :PLAYER 2"<<endl ;

       }


   }while(checkMoving(arr,playerMove)==false || isChecked==false) ;
}

//Updating the board
//Saving the values from the square we are moving from because we need to put them if the square we are moving to
//The square we are moving from becomes Empty
void updateBoard(ChessField arr [8][8]){
                ChessField savedField ;
                savedField.x = playerMove.from.row ;
                savedField.y = playerMove.from.col ;
                savedField.piece =arr[playerMove.from.row][int(playerMove.from.col)-97].piece ;
                arr[playerMove.to.row][int(playerMove.to.col)-97].piece =  arr[savedField.x][int(savedField.y)-97].piece ;
                arr[playerMove.from.row][int(playerMove.from.col)-97].piece = Figuren::EMPTY ;

}

//Play game while the choice of the player is to continue playing and not quitting
void playGame(ChessField arr [8][8],string playerChoice){
    if(playerChoice=="y"){
        string playerMovingString ;
        Turn myTurn = turn ;
        if(myTurn==PLAYER1){
            do{
                cout<<"Player 1 please make a move : "<<endl ;
                Read_Control_Move(arr) ;
            }while(!AdvancedMovingCheck(arr) || !playerCanMovePiece(arr,PLAYER1));
            updateBoard(arr) ;
            ShowChessTable(arr) ;
            movingNumber++ ;
            if(turn==PLAYER1){
                turn = PLAYER2 ;
            }else{
                 turn = PLAYER1 ;
            }
        }
        if(myTurn==PLAYER2){
            do{
                cout<<"Player 2 please make a move : "<<endl ;
                Read_Control_Move(arr) ;
            }while(!AdvancedMovingCheck(arr) || !playerCanMovePiece(arr,PLAYER2));
            updateBoard(arr) ;
            ShowChessTable(arr) ;
            movingNumber++ ;
            if(turn==PLAYER1){
                turn = PLAYER2 ;
            }else{
                 turn = PLAYER1 ;
            }
        }
            cout<<"-----------------------------------"<<endl ;
            cout<<"ROW FROM : "<<playerMove.from.row<<endl ;
            cout<<"COL FROM : "<<int(playerMove.from.col)-97<<endl ;
            cout<<"ROW TO : "<<playerMove.to.row<<endl ;
            cout<<"COL TO : "<<int(playerMove.to.col)-97<<endl ;
            cout<<"-----------------------------------"<<endl ;
    }

}

//Check if the game is over by targetting the King
bool checkGameOver(ChessField arr[8][8]){
    int found_wKing = 0 ;
    int found_bKing = 0 ;
    for(int i = 0 ; i<8 ; i++){
        for(int j=0 ; j<8 ; j++){
            if(arr[i][j].piece==Figuren::b_KING) {
                found_bKing++ ;
            }
            if(arr[i][j].piece==Figuren::w_KING) {
                found_wKing++ ;
            }
            if(found_wKing+found_bKing==2){
                break ;
            }
        }
    }

    //Game Over -> Winner Player 1
     if(found_bKing==0)  {
               cout<<"PLAYER 1 WON THE GAME !"<<endl ;
                      return true;
     }
    //Game Over -> Winner PLayer 2
     if(found_wKing==0){
        cout<<"PLAYER 2 WON THE GAME !"<<endl ;
               return true;
     }
    //Game continue
    if(found_bKing+found_wKing==2){
        return false ;
    }

}


int main()
{

    string playerChoice ;
    ChessField arr[8][8] ;
    CreateBoard(arr) ;
    ShowChessTable(arr) ;
    do{
        do{
            cout<<"Do you wanna PLay ? (y : yes | q : quit)"<<endl ;
            cin>>playerChoice;
        }while(playerChoice!="q" && playerChoice!="y") ;
        playGame(arr,playerChoice) ;
        //Check if the game is over ot not
        gameOver = checkGameOver(arr) ;
    }while(playerChoice!="q" && playerChoice=="y" && gameOver==false) ;
    return 0;
}
