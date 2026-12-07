#ifndef BITBOARD_H
#define BITBOARD_H

#ifndef u64
#ifdef WIN32
typedef unsigned __int64 u64;
#else  // !WIN32
typedef unsigned long long u64;
#endif // WIN32
#endif // u64
#define C64(x) x##ULL

const u64 not_A_file = C64(0xfefefefefefefefe);
const u64 not_H_file = C64(0x7f7f7f7f7f7f7f7f);

const u64 rank_1 = C64(0x00000000000000FF);
const u64 rank_4 = C64(0x00000000FF000000);
const u64 rank_5 = C64(0x0000000000FF0000);
const u64 rank_8 = C64(0xFF00000000000000);

u64 shift_no(u64 b);
u64 shift_no_ea(u64 b);
u64 shift_ea(u64 b);
u64 shift_so_ea(u64 b);
u64 shift_so(u64 b);
u64 shift_so_we(u64 b);
u64 shift_we(u64 b);
u64 shift_no_we(u64 b);

int ls1b(u64 b);

u64 w_push_1(u64 wPawns, u64 empty);
u64 w_push_2(u64 wPawns, u64 empty);
u64 b_push_1(u64 bPawns, u64 empty);
u64 b_push_2(u64 bPawns, u64 empty);

u64 single_push_targets(u64 pawns, u64 empty, int color);
u64 double_push_targets(u64 pawns, u64 empty, int color);

u64 knights_attacks(u64 knights, u64 obstacles);

#endif // BITBOARD_H
