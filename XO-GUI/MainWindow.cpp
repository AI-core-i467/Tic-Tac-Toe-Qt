
#include "MainWindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFont>
#include <QStyle>
#include <QMessageBox>
#include <cstdlib>

MainWindow::MainWindow()
{
    setWindowTitle("XO");
    resize(500, 600);

    vsComputer = false;

    pages = new QStackedWidget(this);

    // ================= HOME PAGE =================

    homePage = new QWidget(this);

    QVBoxLayout* homeLayout = new QVBoxLayout(homePage);

    QLabel* title = new QLabel("TIC TAC TOE");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet(
        "font-size: 36px;"
        "font-weight: bold;"
        "color: #072144;"
    );

    playerVsPlayer = new QPushButton("Player vs Player");
    playerVsComputer = new QPushButton("Player vs Computer");

    QString homeButtonStyle =
    "QPushButton {"
    "background-color: #202A44;"
    "color: white;"
    "border: 2px solid #526DFF;"
    "border-radius: 15px;"
    "font-size: 18px;"
    "font-weight: bold;"
    "padding: 12px;"
    "}"
    "QPushButton:hover {"
    "background-color: #526DFF;"
    "}"
    "QPushButton:pressed {"
    "background-color: #3445B5;"
    "}";

    playerVsPlayer->setStyleSheet(homeButtonStyle);
    playerVsComputer->setStyleSheet(homeButtonStyle);

    playerVsPlayer->setMinimumHeight(60);
    playerVsComputer->setMinimumHeight(60);

    homeLayout->addStretch();
    homeLayout->addWidget(title);
    homeLayout->addSpacing(30);
    homeLayout->addWidget(playerVsPlayer);
    homeLayout->addWidget(playerVsComputer);
    homeLayout->addStretch();


    // ================= GAME PAGE =================

    gamePage = new QWidget(this);

    QVBoxLayout* mainLayout = new QVBoxLayout(gamePage);

    mainLayout->setContentsMargins(30, 30, 30, 30);
    mainLayout->setSpacing(20);

    statusLabel = new QLabel("Player X's Turn");

    statusLabel->setAlignment(Qt::AlignCenter);
    statusLabel->setStyleSheet(
        "color: #072144;"
        "font-size: 28px;"
        "font-weight: bold;"
    );

    QGridLayout* grid = new QGridLayout();
    grid->setSpacing(10);

    restartButton = new QPushButton("Restart Game");
    backButton = new QPushButton("Back to Home");

        restartButton->setStyleSheet(
        "QPushButton {"
        "background-color: #168AAD;"
        "color: white;"
        "border: none;"
        "border-radius: 12px;"
        "font-size: 16px;"
        "font-weight: bold;"
        "padding: 10px;"
        "}"
        "QPushButton:hover {"
        "background-color: #34A0A4;"
        "}"
    );

    backButton->setStyleSheet(
        "QPushButton {"
        "background-color: #343A40;"
        "color: white;"
        "border: none;"
        "border-radius: 12px;"
        "font-size: 16px;"
        "font-weight: bold;"
        "padding: 10px;"
        "}"
        "QPushButton:hover {"
        "background-color: #495057;"
        "}"
    );

    restartButton->setMinimumHeight(50);
    backButton->setMinimumHeight(50);

    for(int i = 0; i < 9; i++)
    {
        buttons[i] = new QPushButton("");

        buttons[i]->setSizePolicy(
            QSizePolicy::Expanding,
            QSizePolicy::Expanding
        );

        buttons[i]->setMinimumSize(80, 80);

        buttons[i]->setStyleSheet(
            "QPushButton {"
            "background-color: #bdbcbc;"
            "border: 2px solid rgb(46,46,46);"
            "border-radius: 15px;"
            "font-size: 48px;"
            "font-weight: bold;"
            "}"
            "QPushButton:hover {"
            "background-color: #7a7a7a;"
            "}"
            "QPushButton:disabled {"
            "background-color: #19191ad5;"
            "border: 2px solid #555;"
            "}"
            "QPushButton[player=\"X\"] { color: #222466; }"
            "QPushButton[player=\"O\"] { color: #520f0f; }"
        );

        grid->addWidget(buttons[i], i / 3, i % 3);

        connect(buttons[i], &QPushButton::clicked,
                this, [this, i]()
        {
            if(vsComputer &&
               game.getCurrentPlayer() == 'O')
                return;

            char player = game.getCurrentPlayer();

            if(game.makeMove(i + 1))
            {
                updateBoard();

                if(game.getGameOver())
                {
                    showResult(player);
                    return;
                }

                if(vsComputer)
                {
                    computerTurn();
                }
                else
                {
                    statusLabel->setText(
                        QString("Player ") +
                        game.getCurrentPlayer() +
                        "'s Turn"
                    );
                }
            }
        });
    }

    mainLayout->addWidget(statusLabel);
    mainLayout->addLayout(grid);
    mainLayout->addWidget(restartButton);
    mainLayout->addWidget(backButton);


    // ================= ADD PAGES =================

    pages->addWidget(homePage);
    pages->addWidget(gamePage);

    setCentralWidget(pages);


    // ================= HOME BUTTONS =================

    connect(playerVsPlayer, &QPushButton::clicked,
            this, [this]()
    {
        startGame(false);
    });

    connect(playerVsComputer, &QPushButton::clicked,
            this, [this]()
    {
        startGame(true);
    });


    // ================= RESTART =================

    connect(restartButton, &QPushButton::clicked,
            this, [this]()
    {
        game.startGame();

        updateBoard();

        statusLabel->setText("Player X's Turn");
    });


    // ================= BACK HOME =================

    connect(backButton, &QPushButton::clicked,
            this, [this]()
    {
        pages->setCurrentWidget(homePage);
    });

    game.startGame();
}


// ================= START GAME =================

void MainWindow::startGame(bool computer)
{
    vsComputer = computer;

    game.startGame();

    updateBoard();

    statusLabel->setText("Player X's Turn");

    pages->setCurrentWidget(gamePage);
}


// ================= UPDATE BOARD =================

void MainWindow::updateBoard()
{
    for(int i = 0; i < 9; i++)
    {
        char cell = game.getCell(i);

        if(cell == ' ')
            buttons[i]->setText("");
        else
            buttons[i]->setText(QString(cell));

        buttons[i]->setEnabled(
            cell == ' ' && !game.getGameOver()
        );

        buttons[i]->setProperty(
            "player",
            cell == ' ' ? QVariant() : QVariant(QString(cell))
        );

        buttons[i]->style()->unpolish(buttons[i]);
        buttons[i]->style()->polish(buttons[i]);
    }
}


// ================= COMPUTER TURN =================

void MainWindow::computerTurn()
{
    statusLabel->setText("Computer's Turn");

    if(game.computerMove())
    {
        updateBoard();

        if(game.getGameOver())
        {
            showResult('O');
            return;
        }

        statusLabel->setText("Your Turn (X)");
    }
}


// ================= RESULT =================

void MainWindow::showResult(char player)
{
    for(int i = 0; i < 9; i++)
        buttons[i]->setEnabled(false);

    if(game.checkWinner())
    {
        if(vsComputer)
        {
            if(player == 'X')
                statusLabel->setText("You Win!");
            else
                statusLabel->setText("Computer Wins!");
        }
        else
        {
            statusLabel->setText(
                QString("Player ") + player + " Wins!"
            );
        }
    }
    else
    {
        statusLabel->setText("It's a Draw!");
    }
}
