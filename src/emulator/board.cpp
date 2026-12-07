#include "./board.hpp"

Board::Board() {
        this->pieceBB = new u64[8]{
            C64(0x000000000000FFFF), // nWhite
            C64(0xFFFF000000000000), // nBlack
            C64(0x00FF00000000FF00), // nPawn
            C64(0x4200000000000042), // nKnight
            C64(0x2400000000000024), // nBishop
            C64(0x8100000000000081), // nRook
            C64(0x0800000000000008), // nQueen
            C64(0x1000000000000010)  // nKing
        };

        this->generator = new MoveGenerator();
        this->generator->generate(this->pieceBB, nWhite);
}

Board::Board(std::string fen_notation) {}

Board::~Board() {
        delete[] pieceBB;
        delete generator;
}

enumPiece Board::piece_code(PieceType pt) const {
        switch (pt) {
        case PAWN:
                return nPawn;
        case KNIGHT:
                return nKnight;
        case BISHOP:
                return nBishop;
        case ROOK:
                return nRook;
        case QUEEN:
                return nQueen;
        case KING:
                return nKing;
        }
}

enumPiece Board::color_code(ColorType ct) const {
        switch (ct) {
        case WHITE:
                return nWhite;
        case BLACK:
                return nBlack;
        }
}

u64 Board::get_piece_set(PieceType pt, ColorType ct) const {
        return pieceBB[this->piece_code(pt)] & pieceBB[this->color_code(ct)];
}

Piece Board::get_piece(int pos) const {
        u64 mask = C64(1) << pos;
        ColorType color = WHITE;
        if (this->pieceBB[nBlack] & mask) {
                color = BLACK;
        }
        for (int p = nPawn; p <= nKing; ++p) {
                if (this->pieceBB[p] & mask) {
                        if (this->pieceBB[p] & mask) {
                                return NewPiece(PieceType(p - nPawn), color);
                        }
                }
        }
        return Piece{};
}

bool Board::is_occupied(int pos) const {
        u64 mask = C64(1) << pos;
        return mask & (pieceBB[nWhite] | pieceBB[nBlack]);
}

std::string Board::bb_to_string() const {
        std::string str(64, '.');
        for (int i = 0; i < 64; ++i) {
                if (this->is_occupied(i)) {
                        Piece p = this->get_piece(i);
                        str[i] = p.symbol();
                }
        }
        return str;
}

u64 Board::empty() const {
        return ~(this->pieceBB[nWhite] & this->pieceBB[nBlack]);
}

u64 Board::legal_moves(int pos) {
        if (pos >= 64 || pos < 0) {
                return C64(0);
        }
        if (!this->is_occupied(pos)) {
                return C64(0);
        }

        u64 mask = C64(1) << pos;
        ColorType color = (mask & this->pieceBB[nWhite]) ? WHITE : BLACK;

        if (mask & this->pieceBB[nPawn]) {
                return pawn_legal(mask, this->empty(), color);
        }

        if (mask & this->pieceBB[nKnight]) {
                return knights_attacks(mask, color == WHITE ? pieceBB[nWhite]
                                                            : pieceBB[nBlack]);
        }

        return C64(1);
};

u64 pawn_legal(u64 pawns, u64 empty, ColorType color) {
        switch (color) {
        case WHITE:
                return w_push_1(pawns, empty) | w_push_2(pawns, empty);
        case BLACK:
                return b_push_1(pawns, empty) | b_push_2(pawns, empty);
        }
}

void Board::move(int from, int to) {
        if (!this->is_occupied(from)) {
                return;
        }
        // TODO: check for whose turn it is.

        // Move without capture first :
        // find piece type
        u64 mask_from = C64(1) << from;
        u64 mask_to = C64(1) << to;
        enumPiece pt = nPawn;
        for (int p = nPawn; p <= nKing; ++p) {
                if (this->pieceBB[p] & mask_from) {
                        pt = enumPiece(p);
                        break;
                }
        }
        enumPiece ct = nWhite;
        if (this->pieceBB[nBlack] & mask_from) {
                ct = nBlack;
        }
        this->pieceBB[pt] = (this->pieceBB[pt] & ~mask_from) | mask_to;
        this->pieceBB[ct] = (this->pieceBB[ct] & ~mask_from) | mask_to;

        this->generator->generate(this->pieceBB, enumPiece(1 - ct));
}

std::list<Move> Board::get_moves(int index) {
        return this->generator->get_moves_by_origin(index);
}
