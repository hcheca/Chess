#include "queen.hh"

Queen::Queen(ChessColor col): ChessPiece(col, QUEEN, "queen") {}

set<Coord> Queen::get_allowed_moves(const ChessBoard &board) const {
    set<Coord> moves;
    int directions[8][2] = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1},  // pysty- ja vaakasuunnat
        {1, 1}, {-1, -1}, {-1, 1}, {1, -1} // diagonaalit
    };

    auto [row, col] = get_position();

    for (auto [dr, dc] : directions) {
        int r = row + dr, c = col + dc;
        while (board.coord_in_bounds({r, c})) {
            auto p = board.get_piece_at(r, c);
            if (!p) {
                moves.insert({r, c});
            } else {
                if (p->get_color() != get_color()) {
                    moves.insert({r, c});
                }
                break;  // pysähdy jos kohteessa on joku
            }
            r += dr;
            c += dc;
        }
    }
    return moves;
}
