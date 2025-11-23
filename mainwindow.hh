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

#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

#include <QMainWindow>
#include <QPushButton>
#include <QGridLayout>
#include <QLabel>
#include <memory>

#include "chessboard.hh"
#include "chess.hh"

using namespace std;

/**
 * @brief The MainWindow class provides the graphical user interface for the Chess
          game.
 *
 * The class creates an interactive chessboard using Qt widgets. It manages user
 * interaction, displays the current game state, and synchronizes the visual board
 * with the internal game logic handled by the Chess classes.
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief MainWindow Constructor.
     * @param parent Optional QWidget parent.
     */
    MainWindow(QWidget *parent = nullptr);

    /**
     * @brief ~MainWindow Destructor.
     */
    ~MainWindow();

private:
    QGridLayout* boardLayout; /**< Layout to arrange the chessboard buttons. */

    /**
     * @brief buttons_ 2D array of QPushButton pointers representing the chessboard.
     */
    QPushButton* buttons_[BOARD_SIZE][BOARD_SIZE];

    Chess chess_; /**< Object managing the game logic. */

    /**
     * @brief selectedPiece_ Pointer to the currently selected chess piece.
     */
    shared_ptr<ChessPiece> selectedPiece_ = nullptr;

    /**
     * @brief selectedCoord_ Coordinates of the selected piece on the board.
     */
    Coord selectedCoord_ = {-1, -1};

    QLabel* infoLabel_; /**< Displays game information (e.g., turn, win message). */

    /**
     * @brief getPieceImagePath Returns the file path to the image representing
              the given piece.
     * @param piece Shared pointer to the ChessPiece.
     * @return QString Path to image resource.
     */
    QString getPieceImagePath(std::shared_ptr<ChessPiece> piece);

    /**
     * @brief synchronize Updates the GUI to reflect the current game state.
     */
    void synchronize();

    /**
     * @brief handleSquareClick Processes a user click on the chessboard at the
              given coordinates.
     * @param row Row index of the clicked square.
     * @param col Column index of the clicked square.
     */
    void handleSquareClick(int row, int col);

    /**
     * @brief startGame Initializes or resets the game and GUI elements.
     */
    void startGame();

    /**
     * @brief updateGameInfo Updates the infoLabel to show the current player's
              turn or win message.
     */
    void updateGameInfo();

    /**
     * @brief resetBoardColors Restores the board square colors to their default values.
     */
    void resetBoardColors();

    /**
     * @brief higlightAllowedMoves Highlights valid move squares for the selected piece.
     * @param piece Shared pointer to the ChessPiece whose moves are being highlighted.
     */
    void higlightAllowedMoves(shared_ptr<ChessPiece> piece);
};

#endif // MAINWINDOW_HH
