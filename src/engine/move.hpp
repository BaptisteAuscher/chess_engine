#ifndef MOVE_H
#define MOVE_H

struct Move {
        enum flag {
                QUIET_MOVE = 0,
                DOUBLE_PAWN_PUSH,
                KING_CASTLE,
                QUEEN_CASTLE,
                CAPTURES,
                EN_PASSANT_CAPTURE,
                KNIGHT_PROMO,
                BISHOP_PROMO,
                ROOK_PROMO,
                QUEEN_PROMO,
                KNIGHT_PROMO_CAPTURE,
                BISHOP_PROMO_CAPTURE,
                ROOK_PROMO_CAPTURE,
                QUEEN_PROMO_CAPTURE,
        };
        Move(unsigned int from, unsigned int to, unsigned int flags);

        void operator=(Move a);

        unsigned int get_to();
        unsigned int get_from();
        unsigned int get_flags();

        void set_to(unsigned int);
        void set_from(unsigned int);

        // add flags and helpers
        bool is_capture();

      protected:
        unsigned int move;
};

#endif // MOVE_H
