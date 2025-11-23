#include "bishop.hh"
#include <algorithm>
#include <vector>

Bishop::Bishop(ChessColor col): ChessPiece(col, BISHOP, "bishop") {}

set<Coord> Bishop::get_allowed_moves(const ChessBoard &board) const
{
    set<Coord> moves;
    auto [row, col] = get_position();

    // Check all four diagonal directions
    const vector<pair<int, int>> directions = {{1, 1}, {1, -1}, {-1, 1}, {-1, -1}};

    for (const auto& [row_dir, col_dir] : directions) {
        for (int step = 1; step < BOARD_SIZE; ++step) {
            int new_row = row + step * row_dir;
            int new_col = col + step * col_dir;

            // Check if the new position is on the board
            if (new_row < 0 || new_row >= BOARD_SIZE || new_col < 0 || new_col >= BOARD_SIZE) {
                break;
            }

            Coord new_pos = {new_row, new_col};
            auto piece = board.get_piece_at(new_pos);

            if (piece == nullptr) {
                // Empty square, add to moves
                moves.insert(new_pos);
            } else {
                // Occupied square
                if (piece->get_color() != get_color()) {
                    // Enemy piece, can capture
                    moves.insert(new_pos);
                }
                // Stop looking further in this direction
                break;
            }
        }
    }

    return moves;
}
