#include "./move.hpp"

Move::Move(unsigned int from, unsigned int to, unsigned int flags) {
        this->move = ((flags & 0xf) << 12) | ((from & 0x3f) << 6) | (to & 0x3f);
}

void Move::operator=(Move a) { this->move = a.move; }

unsigned int Move::get_to() { return this->move & 0x3f; }
unsigned int Move::get_from() { return (this->move >> 6) & 0x3f; }
unsigned int Move::get_flags() { return (this->move >> 12) & 0x0f; }

void Move::set_to(unsigned int to) {
        this->move = this->move & ~0x3f;
        this->move = this->move | (to & 0x3f);
}

void Move::set_from(unsigned int from) {
        this->move = this->move & ~0xfc0;
        this->move = this->move | (from & 0xfc0);
}
