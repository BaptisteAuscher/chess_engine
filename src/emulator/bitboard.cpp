#include "./bitboard.hpp"

u64 shift_no(u64 b) { return b << 8; }
u64 shift_no_ea(u64 b) { return (b & not_H_file) << 9; }
u64 shift_ea(u64 b) { return (b & not_H_file) << 1; }
u64 shift_so_ea(u64 b) { return (b & not_H_file) >> 7; }
u64 shift_so(u64 b) { return (b) >> 8; }
u64 shift_so_we(u64 b) { return (b & not_A_file) >> 9; }
u64 shift_we(u64 b) { return (b & not_A_file) >> 1; }
u64 shift_no_we(u64 b) { return (b & not_A_file) << 7; }

// returns the position of the least significant 1 bit.
int ls1b(u64 b) {
        // isolation
        u64 lsb_only = b & -b;

        // count position
        int i = 0;
        while (lsb_only) {
                ++i;
                lsb_only = lsb_only >> 1;
        }
        return i;
}

int ls1b_pop(u64 &b) {
        int index = ls1b(b);
        b &= b - 1; // resets least significant 1 bit.
        return index;
}

// Pawns
u64 w_push_1(u64 wPawns, u64 empty) { return shift_no(wPawns) & empty; }
u64 w_push_2(u64 wPawns, u64 empty) {
        u64 rank4 = C64(0x00000000FF000000);
        u64 pushed_once = w_push_1(wPawns, empty);
        return shift_no(pushed_once) & empty & rank4;
}
u64 b_push_1(u64 bPawns, u64 empty) { return shift_so(bPawns) & empty; }
u64 b_push_2(u64 bPawns, u64 empty) {
        u64 rank4 = C64(0x000000FF00000000);
        u64 pushed_once = b_push_1(bPawns, empty);
        return shift_so(pushed_once) & empty & rank4;
}

u64 single_push_targets(u64 pawns, u64 empty, int color) {
        return ((pawns << 8) >> (color << 4)) & empty;
}
u64 double_push_targets(u64 pawns, u64 empty, int color) {
        return single_push_targets(single_push_targets(pawns, empty, color),
                                   empty, color) &
               (rank_4 << (color << 3));
}

// Knights
u64 knights_attacks(u64 knights, u64 obstacles) {
        u64 west, east, attacks;
        east = shift_ea(knights);
        west = shift_we(knights);
        attacks = (east | west) << 16;
        attacks |= (east | west) >> 16;
        east = shift_ea(east);
        west = shift_we(west);
        attacks |= (east | west) << 8;
        attacks |= (east | west) >> 8;
        return attacks & ~obstacles;
}
