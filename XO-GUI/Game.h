#ifndef GAME_H
#define GAME_H

class Game
{
private:
    char board[9] ;
    char currentPlayer ;
    bool gameOver ;
    int minimax(int depth, bool maximizingPlayer);
public:
    void startGame();
    bool makeMove(int position);
    bool computerMove();
    char getCell(int position);
    bool checkWinner() ;
    void printBoard() ;
    void switchPlayer() ;
    bool checkDraw() ;
    bool getGameOver();
    char getCurrentPlayer();
};

#endif