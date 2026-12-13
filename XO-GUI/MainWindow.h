#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "Game.h"

#include <QLabel>
#include <QPushButton>
#include <QGridLayout>
#include <QWidget>
#include <QMainWindow>
#include <QSizePolicy>
#include <QStackedWidget>

class MainWindow : public QMainWindow
{
private:
QPushButton* buttons[9];
Game game ;
QLabel* statusLabel;
QPushButton* restartButton;

QStackedWidget* pages;

QWidget* homePage;
QWidget* gamePage;

QPushButton* playerVsPlayer;
QPushButton* playerVsComputer;
QPushButton* backButton;

bool vsComputer;

public:
    MainWindow();
    void startGame(bool computer);
    void updateBoard();
    void computerTurn();
    void showResult(char player);

};

#endif
