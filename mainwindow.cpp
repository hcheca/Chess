/* Chess Game
 *
 * Program author 1
 *     Name: Vertti Aalto
 *     Student number: 150229281
 *     UserID: rxveaa
 *     E-Mail: vertti.aalto@tuni.fi
 *
 * Program author 2
 *     Name: Henri Carlson
 *     Student number: 150426961
 *     UserID: hcheca
 *     E-Mail: henri.carlson@tuni.fi
 *
 */

#include "mainwindow.hh"
#include <QWidget>
#include <QPushButton>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPixmap>
#include <QIcon>
#include <QLabel>
#include <QApplication>
#include <memory>
#include <iostream>
#include <QDebug>

#include "chess.hh"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), selectedPiece_(nullptr),
      selectedCoord_({-1, -1})
{
    // Rename window title
    setWindowTitle("Chess by Vertti & Henri");

    // initial size for window
    const int INITIAL_WIDTH = 800;
    const int INITIAL_HEIGHT = 900;
    resize(INITIAL_WIDTH, INITIAL_HEIGHT);

    // Create main widget and vertical layout
    QWidget* central = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(central);

    //  Info text at the top
    infoLabel_ = new QLabel(this);
    infoLabel_->setAlignment(Qt::AlignCenter);
    infoLabel_->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    infoLabel_->setMinimumHeight(60);

    infoLabel_->setStyleSheet(R"(
    background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                                stop:0 #ff7e5f, stop:1 #feb47b);
        color: black;
        font-size: 30px;
        font-weight: 900;
        border: 3px solid #333;
        border-radius: 15px;
        padding: 15px;
        text-align: center;
    )");

    mainLayout->addWidget(infoLabel_);


    //  Chess board in the middle
    QWidget* boardWidget = new QWidget(this);
    boardLayout = new QGridLayout(boardWidget);
    boardLayout->setSpacing(0);
    boardLayout->setContentsMargins(0, 0, 0, 0);

    // Create chess board squares
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            QPushButton *button = new QPushButton(this);
            button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

            // Alternate square colors
            if ((row + col) % 2 == 0) {
                button->setStyleSheet("background-color: #f0d9b5;"); // Light
            } else {
                button->setStyleSheet("background-color: #b58863;"); // Dark
            }

            boardLayout->addWidget(button, row, col);
            buttons_[row][col] = button;

            // Connect click handler
            connect(button, &QPushButton::clicked, [this, row, col]() {
                handleSquareClick(row, col);
            });
        }
    }

    boardWidget->setLayout(boardLayout);
    mainLayout->addWidget(boardWidget, 1);

    // Button panel at the bottom
    QHBoxLayout* buttonLayout = new QHBoxLayout();

    // Restart button
    QPushButton* restartButton = new QPushButton("Reset", this);
    restartButton->setStyleSheet("font-size: 16px; padding: 10px;");
    connect(restartButton, &QPushButton::clicked, this, &MainWindow::startGame);
    buttonLayout->addWidget(restartButton);

    // Quit button
    QPushButton* quitButton = new QPushButton("Quit", this);
    quitButton->setStyleSheet("font-size: 16px; padding: 10px;");
    connect(quitButton, &QPushButton::clicked, qApp, &QApplication::quit);
    buttonLayout->addWidget(quitButton);

    mainLayout->addLayout(buttonLayout);

    central->setLayout(mainLayout);
    setCentralWidget(central);

    // Initialize chess game
    startGame();
}

MainWindow::~MainWindow() {}

void MainWindow::startGame() {
    chess_.start_game();
    synchronize();
    updateGameInfo();
}

void MainWindow::updateGameInfo() {
    switch (chess_.get_game_state()) {
        case IN_PROGRESS:
            infoLabel_->setText(chess_.get_current_turn() == WHITE ?
                              "White's turn" : "Black's turn");
            break;
        case WHITE_WIN:
            infoLabel_->setText("White won! Press 'Reset' to play again.");
            break;
        case BLACK_WIN:
            infoLabel_->setText("Black won! Press 'Reset' to play again.");
            break;
        default:
            infoLabel_->setText("Game in progress");
    }
}


QString MainWindow::getPieceImagePath(std::shared_ptr<ChessPiece> piece) {
        if (!piece) return "";  // No image for empty squares

        QString colorPrefix = (piece->get_color() == ChessColor::WHITE) ? "wt" : "bl";
        QString pieceName = QString::fromStdString(piece->get_name());

        return QString(":/pieces/%1-%2-on-%3.png")
                .arg(colorPrefix)
                .arg(pieceName)
                .arg(colorPrefix);
    }

void MainWindow::synchronize() {

   for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            QPushButton* button = buttons_[row][col];
            shared_ptr<ChessPiece> piece = chess_.get_board().get_piece_at(row, col);

            // Clear any existing icon first
            button->setIcon(QIcon());

            if (piece) {
                QString imagePath = getPieceImagePath(piece);
                // Load the image and scale it to fit the button
                QPixmap pixmap(imagePath);
                if (!pixmap.isNull()) {
                    button->setIcon(QIcon(pixmap));
                    button->setIconSize(QSize(64, 64));
                } else {
                    qWarning() << "Failed to load image:" << imagePath;
                }
            }
        }
    }
}


void MainWindow::handleSquareClick(int row, int col) {
    //  If game is over, ignore clicks
    if (chess_.get_game_state() != IN_PROGRESS) {
        return;
    }

    // If no button selected, try to select one
    if (!selectedPiece_) {
        auto piece = chess_.get_board().get_piece_at(row, col);
        if (piece && piece->get_color() == chess_.get_current_turn()) {
            selectedPiece_ = piece;
            selectedCoord_ = {row, col};

            // Higlight all the options to move
            higlightAllowedMoves(piece);
        }
    }
    // If button is already chosen, try to make move
    else {
        // Remove higlights
        resetBoardColors();

        bool moveSuccessful = chess_.make_move(selectedPiece_, {row, col});

        if (moveSuccessful) {
            // Update chess board
            synchronize();
            updateGameInfo();
        }

        // Reset
        selectedPiece_ = nullptr;
        selectedCoord_ = {-1, -1};
    }
}

void MainWindow::higlightAllowedMoves(shared_ptr<ChessPiece> piece) {
    auto moves = piece->get_allowed_moves(chess_.get_board());
            for (const auto& move : moves) {
                buttons_[move.row][move.col]->setStyleSheet("background-color: #aaffaa;");
            }
}

void MainWindow::resetBoardColors() {
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            // Aseta alkuperäiset värit
            if ((row + col) % 2 == 0) {
                buttons_[row][col]->setStyleSheet("background-color: #f0d9b5;");
            } else {
                buttons_[row][col]->setStyleSheet("background-color: #b58863;");
            }
        }
    }
}
