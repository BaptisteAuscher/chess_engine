#include "./piece.hpp"
#include <cctype>

Piece NewPiece(PieceType type, ColorType color) {
        switch (type) {
        case PAWN:
                return Pawn(color);
        case KNIGHT:
                return Knight(color);
        case BISHOP:
                return Bishop(color);
        case ROOK:
                return Rook(color);
        case QUEEN:
                return Queen(color);
        case KING:
                return King(color);
        }
}

Piece::Piece() {};

Piece::Piece(PieceType p, ColorType c) : type(p), color(c) {}

char Piece::symbol() {
        char symbols[6] = {'X', 'N', 'B', 'R', 'Q', 'K'};
        char c = symbols[this->type];
        return this->color == WHITE ? static_cast<char>(std::tolower(c)) : c;
}

u64 Piece::moves(u64 pos) { return C64(1); }

Pawn::Pawn(ColorType color) : Piece(PAWN, color) {}

u64 Pawn::moves(u64 pos) { return C64(2); }

Knight::Knight(ColorType color) : Piece(KNIGHT, color) {}

Bishop::Bishop(ColorType color) : Piece(BISHOP, color) {}

Rook::Rook(ColorType color) : Piece(ROOK, color) {}

Queen::Queen(ColorType color) : Piece(QUEEN, color) {}

King::King(ColorType color) : Piece(KING, color) {}
