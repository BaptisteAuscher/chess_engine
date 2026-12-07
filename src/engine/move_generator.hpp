#ifndef MOVE_GEN_H
#define MOVE_GEN_H

#include "../emulator/bitboard.hpp"
#include "../utils/utils.hpp"
#include "./move.hpp"
#include <list>

class MoveGenerator {

        std::list<Move> moves;

        void _add_p_moves(u64 origin, u64 target, int color, bool is_capture);

        void _add_move(Move m);

        void make_p_moves(u64 pawns, u64 empty, u64 opponent, int color);
        void make_single_p_push_moves(u64 targets, int color);
        void make_double_p_push_moves(u64 targets);
        void make_p_attacks_moves(u64 pawns, u64 targets, int color);

      public:
        void generate(u64 *pieceBB, enumPiece color_draw);
        std::list<Move> get_moves_by_origin(int origin);
};

#endif // MOVE_GEN_H
