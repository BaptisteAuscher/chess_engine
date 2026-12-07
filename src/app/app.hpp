#include <string>

#include "../emulator/board.hpp"

#ifndef APP_H
#define APP_H

#define COLOR_PAIR_DEFAULT 1
#define COLOR_PAIR_HOVER 2
#define COLOR_PAIR_SELECTED 3
#define COLOR_PAIR_LEGAL_MOVE 4
#define COLOR_PAIR_LEGAL_MOVE_SELECTED 5

struct Quit {};

class App {
        // TODO : change the game engine name by a Graphic class.
      private:
        std::string error_message;
        Board *board;
        int hovered_index;
        int selected_index;
        int selected_move_index;

        // legal_moves[i] is true if i is a legal square to move to for the
        // selected piece.
        bool *legal_moves;
        void setup_colors();
        int find_cell_color(int index) const;

      public:
        App(Board *board);
        ~App();

        // TODO : representation of bitboard => grid; color initialisation;
        // window initialisation/end in constructor/destructor; separation of
        // graphic (printing, ncurses, color, commands handling) and game (turn,
        // can rock, legal moves);
        void draw() const;
        void draw_piece(int i, int j, int color_pair, char p) const;
        void draw_board() const;
        void play();
        void alternate_turn();
        void handle_press(char &p);
        void select(int index);
        void hover_cell(int index);
};
#endif // APP_H
