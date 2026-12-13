#include "Game.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

void Game::startGame()
{
for(int i = 0 ; i < 9 ; i++) {
    board[i] = ' ' ;
}
currentPlayer = 'X' ;
gameOver = false ;

}
void Game ::printBoard(){
cout << board[0] << " | "
     << board[1] << " | "
     << board[2] << endl
     <<"--------"<< endl
     << board[3] << " | "
     << board[4] << " | "
     << board[5] << endl
     <<"--------"<< endl
     << board[6] << " | "
     << board[7] << " | "
     << board[8] << endl ;
}

bool Game :: makeMove(int position){
    if (gameOver){
        return false ;
    }
    else{    if (position < 1 || position > 9){
        return false ;
    }
    
    if (board[position - 1] == ' '){
    
    board[position - 1] = currentPlayer ;
        if(checkWinner()){
            gameOver = true ;
        }
        else if (checkDraw()){
            gameOver = true ;
        }
        else {
        switchPlayer();
        
        }
        return true ;
    }
    else {
        return false ;
    }
 }

}

void Game :: switchPlayer(){
 
    if(currentPlayer == 'X'){
        currentPlayer ='O' ;
    }
    else {
        currentPlayer = 'X' ;
    }

}
bool Game :: checkWinner(){
    if ((board[0] != ' ' && board[0] == board[1] && board[0] == board[2]) || 
        (board[3] != ' ' && board[3] == board[4] && board[3] == board[5]) ||
        (board[6] != ' ' && board[6] == board[7] && board[6] == board[8]) ||
        (board[0] != ' ' && board[0] == board[3] && board[0] == board[6]) || 
        (board[1] != ' ' && board[1] == board[4] && board[1] == board[7]) ||
        (board[2] != ' ' && board[2] == board[5] && board[2] == board[8]) ||
        (board[2] != ' ' && board[2] == board[4] && board[2] == board[6]) ||
        (board[0] != ' ' && board[0] == board[4] && board[0] == board[8])   ){
            return true ;
        }
        else {
            return false ;
        }
    }
    bool Game :: checkDraw(){
        for(int i = 0 ; i < 9 ; i ++ ){
            if (board[i] == ' '){
                return false;
            }
        }

                return true ;
        
    }
bool Game :: getGameOver(){
    return gameOver ;
}
char Game :: getCurrentPlayer(){
    return currentPlayer;
}

bool Game::computerMove()
{
    if(gameOver || currentPlayer != 'O')
        return false;

    int bestScore = -1000;
    int bestMove = -1;

    for(int i = 0; i < 9; i++)
    {
        if(board[i] == ' ')
        {
            board[i] = 'O';

            int score = minimax(0, false);

            board[i] = ' ';

            if(score > bestScore)
            {
                bestScore = score;
                bestMove = i;
            }
        }
    }

    if(bestMove == -1)
        return false;

    return makeMove(bestMove + 1);
}

char Game::getCell(int position)
{
    if(position < 0 || position > 8)
        return ' ';

    return board[position];
}

int Game::minimax(int depth, bool maximizingPlayer)
{
    int lines[8][3] = {
        {0,1,2}, {3,4,5}, {6,7,8},
        {0,3,6}, {1,4,7}, {2,5,8},
        {0,4,8}, {2,4,6}
    };

    for(int i = 0; i < 8; i++)
    {
        int a = lines[i][0];
        int b = lines[i][1];
        int c = lines[i][2];

        if(board[a] != ' ' &&
        board[a] == board[b] &&
        board[b] == board[c])
        {
            if(board[a] == 'O')
                return 10 - depth;
            else
                return depth - 10;
        }
    }

    bool full = true;

    for(int i = 0; i < 9; i++)
    {
        if(board[i] == ' ')
        {
            full = false;
            break;
        }
    }

    if(full)
        return 0;

    if(maximizingPlayer)
    {
        int bestScore = -1000;

        for(int i = 0; i < 9; i++)
        {
            if(board[i] == ' ')
            {
                board[i] = 'O';

                int score = minimax(depth + 1, false);

                board[i] = ' ';

                if(score > bestScore)
                    bestScore = score;
            }
        }

        return bestScore;
    }
    else
    {
        int bestScore = 1000;

        for(int i = 0; i < 9; i++)
        {
            if(board[i] == ' ')
            {
                board[i] = 'X';

                int score = minimax(depth + 1, true);

                board[i] = ' ';

                if(score < bestScore)
                    bestScore = score;
            }
        }

        return bestScore;
    }
}
