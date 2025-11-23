#include "king.hh"
#include <vector>

King::King(ChessColor col): ChessPiece(col, KING, "king") {}

std::set<Coord> King::get_allowed_moves(const ChessBoard &board) const {
    std::set<Coord> moves;
    auto [row, col] = get_position();

    // All 8 possible directions king can move
    const std::vector<std::pair<int, int>> directions = {
        {1, 0},   // Down
        {-1, 0},  // Up
        {0, 1},   // Right
        {0, -1},  // Left
        {1, 1},   // Down-right
        {1, -1},  // Down-left
        {-1, 1},  // Up-right
        {-1, -1}  // Up-left
    };

    for (const auto& [row_dir, col_dir] : directions) {
        int new_row = row + row_dir;
        int new_col = col + col_dir;

        // Check if the new position is on the board
        if (new_row >= 0 && new_row < BOARD_SIZE && new_col >= 0 && new_col < BOARD_SIZE) {
            Coord new_pos = {new_row, new_col};
            auto piece = board.get_piece_at(new_pos);

            if (piece == nullptr || piece->get_color() != get_color()) {
                // Empty square or enemy piece, add to moves
                moves.insert(new_pos);
            }
        }
    }

    // TODO: Add castling logic here if you want to implement it later
    return moves;
}

