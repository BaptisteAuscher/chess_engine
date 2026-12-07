#include "./move_generator.hpp"

void MoveGenerator::_add_move(Move m) { this->moves.push_back(m); }

void MoveGenerator::generate(u64 *piecesBB, enumPiece color_draw) {
        // iterate over pieces of the color.
        u64 player = piecesBB[color_draw];
        u64 opponent = piecesBB[1 - color_draw];
        u64 empty = ~(piecesBB[nWhite] | piecesBB[nBlack]);

        // Pawns
        u64 p_colored = piecesBB[nPawn] & player;
        this->make_p_moves(p_colored, empty, opponent, color_draw);

        return;
}

void MoveGenerator::make_p_moves(u64 pawns, u64 empty, u64 opponent,
                                 int color) {
        u64 single_p_push_targets = single_push_targets(pawns, empty, color);
        this->make_single_p_push_moves(single_p_push_targets, color);

        u64 double_p_push_targets = double_push_targets(pawns, empty, color);
        this->make_single_p_push_moves(pawns, double_p_push_targets);

        u64 ea_attack_targets = ((pawns & not_H_file) << 9) >> (color << 4);
        u64 we_attack_targets = ((pawns & not_A_file) << 7) >> (color << 4);
        u64 attack_targets = (ea_attack_targets | we_attack_targets) & opponent;
        this->make_p_attacks_moves(pawns, attack_targets, color);
}

void MoveGenerator::_add_p_moves(u64 origin, u64 target, int color,
                                 bool is_capture) {
        bool is_promotion = (color == 1) ? target & rank_1 : target & rank_8;

        int target_index = ls1b(target);
        int origin_index = ls1b(origin);

        if (!is_promotion) {
                Move::flag f = is_capture ? Move::CAPTURES : Move::QUIET_MOVE;
                this->_add_move(Move(origin_index, target_index, f));
        } else {
                Move::flag f_init = is_capture ? Move::KNIGHT_PROMO_CAPTURE
                                               : Move::KNIGHT_PROMO;
                this->_add_move(Move(origin_index, target_index, f_init));
                this->_add_move(Move(origin_index, target_index, f_init + 1));
                this->_add_move(Move(origin_index, target_index, f_init + 2));
                this->_add_move(Move(origin_index, target_index, f_init + 3));
        }
}

void MoveGenerator::make_single_p_push_moves(u64 targets, int color) {
        while (targets) {
                u64 target = targets & -targets; // ls1b only.
                targets &= targets - 1;          // removes ls1b.

                u64 origin = (target >> 8) << (color >> 4);

                this->_add_p_moves(origin, target, color, false);
        }
}

void MoveGenerator::make_double_p_push_moves(u64 targets) {
        while (targets) {
                u64 target = targets & -targets; // ls1b only.
                targets &= targets - 1;          // removes ls1b.

                u64 origin = target >> 16;
                if (target & rank_5) {
                        origin = target << 16;
                }

                int target_index = ls1b(target);
                int origin_index = ls1b(origin);

                this->_add_move(
                    Move(origin_index, target_index, Move::DOUBLE_PAWN_PUSH));
        }
}

void MoveGenerator::make_p_attacks_moves(u64 pawns, u64 targets, int color) {
        while (targets) {
                u64 target = targets & -targets; // ls1b only.
                targets &= targets - 1;          // removes ls1b.

                u64 origin_ea = (((target & not_H_file) >> 7) << (color << 4)) &
                                pawns; // origin coming from east.
                u64 origin_we = (((target & not_A_file) >> 9) << (color << 4)) &
                                pawns; // origin coming from west.

                if (origin_ea) {
                        this->_add_p_moves(origin_ea, target, color, true);
                }
                if (origin_we) {
                        this->_add_p_moves(origin_we, target, color, true);
                }
        }
}

std::list<Move> MoveGenerator::get_moves_by_origin(int origin) {
        std::list<Move> ret;

        for (std::list<Move>::iterator it = this->moves.begin();
             it != this->moves.end(); ++it) {
                if (it->get_from() == origin) {
                        ret.push_back(*it);
                }
        }
        return ret;
}
