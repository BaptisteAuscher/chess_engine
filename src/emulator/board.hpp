#include <string>

#ifndef BOARD_H
#define BOARD_H

#include "../engine/move_generator.hpp"
#include "../utils/utils.hpp"
#include "./piece.hpp"

class Board {
      private:
        u64 *pieceBB;

        MoveGenerator *generator;

        bool is_occupied(int pos) const;
        u64 empty() const;

      public:
        // Constructor
        Board();
        Board(std::string fen_notation);
        // Destructor
        ~Board();

        // getters
        Piece get_piece(int index) const;

        // Member functions
        void move(int from, int to);
        std::list<Move> get_moves(int index);

        // Bitboards
        enumPiece color_code(ColorType ct) const;
        enumPiece piece_code(PieceType pt) const;
        u64 get_piece_set(PieceType pt, ColorType ct) const;
        std::string bb_to_string() const;
        u64 legal_moves(int pos);
};

u64 pawn_legal(u64 pawns, u64 empty, ColorType color);

#endif
