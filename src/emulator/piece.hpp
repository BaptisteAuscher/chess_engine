#ifndef PIECE_H
#define PIECE_H

#include "./bitboard.hpp"

enum PieceType { PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };

enum ColorType { WHITE, BLACK };

class Piece {
      private:
        PieceType type; // 0 king, 1
        ColorType color;

      public:
        Piece();
        Piece(PieceType type, ColorType color);
        char symbol();
        virtual u64 moves(u64 pos);
};

class Pawn : public Piece {
      public:
        Pawn(ColorType color);
        u64 moves(u64 pos);
};

class Knight : public Piece {
      public:
        Knight(ColorType color);
};

class Bishop : public Piece {
      public:
        Bishop(ColorType color);
};

class Rook : public Piece {
      public:
        Rook(ColorType color);
};

class Queen : public Piece {
      public:
        Queen(ColorType color);
};

class King : public Piece {
      public:
        King(ColorType color);
};

Piece NewPiece(PieceType type, ColorType color);
#endif // PIECE_H
