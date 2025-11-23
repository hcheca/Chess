#include "rook.hh"
#include <vector>

Rook::Rook(ChessColor col): ChessPiece(col, ROOK, "rook") {}

std::set<Coord> Rook::get_allowed_moves(ChessBoard const& board) const {
    std::set<Coord> moves;
       auto [row, col] = get_position();

       // Check all four straight directions
       const std::vector<std::pair<int, int>> directions = {
           {1, 0},  // Down
           {-1, 0}, // Up
           {0, 1},  // Right
           {0, -1}  // Left
       };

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
