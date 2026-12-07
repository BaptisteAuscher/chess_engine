#include <ncurses.h>

#include "./app.hpp"

App::App(Board *board) {
        this->selected_index = -1;
        this->hovered_index = 0;
        this->selected_move_index = -1;
        this->board = board;
        this->error_message = "";
        this->legal_moves = new bool[64];
}

App::~App() {
        delete this->board;
        delete[] this->legal_moves;
}

void App::draw() const {
        refresh();
        clear();
        this->draw_board();
        mvprintw(10, 0, "q to quit");
        mvprintw(11, 0, "h,j,k,l to move");
        mvprintw(12, 0, "s to select, d to deselect");
        mvprintw(13, 0,
                 "m to move a selected piece to the hovered destination");
        mvprintw(14, 0, std::to_string(this->selected_move_index).c_str());
        refresh();
}

void App::draw_piece(int i, int j, int color_pair, char p) const {
        attron(COLOR_PAIR(color_pair));
        mvprintw(8 - i, 4 * (j + 1), " %c ", p);
        attroff(COLOR_PAIR(color_pair));
}

int App::find_cell_color(int index) const {
        if (index == this->selected_index) {
                return COLOR_PAIR_SELECTED;
        }

        if (index == this->hovered_index && this->selected_move_index == -1) {
                return COLOR_PAIR_HOVER;
        }

        if (index == this->selected_move_index) {
                return COLOR_PAIR_LEGAL_MOVE_SELECTED;
        }

        if (this->legal_moves[index]) {
                return COLOR_PAIR_LEGAL_MOVE;
        }

        return COLOR_PAIR_DEFAULT;
}

void App::draw_board() const {
        std::string board = this->board->bb_to_string();
        mvprintw(0, 0, "   | a | b | c | d | e | f | g | h ");
        for (int i = 7; i >= 0; i = i - 1) {
                mvprintw(8 - i, 0, " %d ", i + 1);
                for (int j = 0; j < 8; j = j + 1) {
                        mvprintw(8 - i, 3 + 4 * j, "|");
                        int piece_color_pair = this->find_cell_color(i * 8 + j);
                        this->draw_piece(i, j, piece_color_pair,
                                         board[i * 8 + j]);
                }
        }
}

void App::select(int index) {
        this->selected_index = index;
        for (int i = 0; i < 64; ++i) {
                this->legal_moves[i] = false;
        }
        this->selected_move_index = -1;

        if (index >= 0) {
                std::list<Move> moves = this->board->get_moves(index);
                for (std::list<Move>::iterator it = moves.begin();
                     it != moves.end(); ++it) {
                        this->legal_moves[it->get_to()] = true;
                }
                if (moves.begin() != moves.end()) {
                        this->selected_move_index = moves.begin()->get_to();
                }
        }
}

void App::hover_cell(int index) { this->hovered_index = index; }

void App::setup_colors() {
        start_color();
        init_pair(COLOR_PAIR_DEFAULT, COLOR_WHITE, COLOR_BLACK);
        init_pair(COLOR_PAIR_HOVER, COLOR_BLACK, COLOR_WHITE);
        init_pair(COLOR_PAIR_SELECTED, COLOR_BLACK, COLOR_GREEN);
        init_pair(COLOR_PAIR_LEGAL_MOVE, COLOR_RED, COLOR_BLACK);
        init_pair(COLOR_PAIR_LEGAL_MOVE_SELECTED, COLOR_BLACK, COLOR_RED);
}

void App::play() {
        this->setup_colors();
        printw("Press q to quit, anything to play");
        char ch;
        ch = getch();
        while (ch != 'q') {
                this->draw();
                ch = getch();
                this->handle_press(ch);
        }
}

void App::handle_press(char &p) {
        if (p == 'q') {
                throw Quit();
        } else if (p == 'h') {
                // A gauche, sauf si on est tout à gauche.
                if (this->hovered_index % 8 != 0) {
                        this->hover_cell(this->hovered_index - 1);
                }
        } else if (p == 'j') {
                // En bas, sauf si on est tout en bas.
                if (this->hovered_index >= 8) {
                        this->hover_cell(this->hovered_index - 8);
                }
        } else if (p == 'k') {
                // En haut, sauf si on est tout en haut.
                if (this->hovered_index < 56) {
                        this->hover_cell(this->hovered_index + 8);
                }
        } else if (p == 'l') {
                // A droite, sauf si on est tout à droite.
                if (this->hovered_index % 8 != 7) {
                        this->hover_cell(this->hovered_index + 1);
                }
        } else if (p == 's') {
                this->select(this->hovered_index);
        } else if (p == 'd') {
                // deselect
                this->select(-1);
        } else if (p == 'm') {
                if (this->selected_index != -1) {
                        this->board->move(this->selected_index,
                                          this->hovered_index);
                        this->select(-1);
                }
        } else if (p == 'f') {
                if (this->selected_index != -1) {
                        this->board->move(this->selected_index,
                                          this->hovered_index);
                        this->select(-1);
                } else {
                        this->select(this->hovered_index);
                }
        } else if (p == '\n') {
                if (this->selected_move_index != -1 &&
                    this->selected_index != -1) {
                        this->board->move(this->selected_index,
                                          this->selected_move_index);
                        this->select(-1);
                }
        } else if (p == 'n') {
                if (this->selected_move_index != -1) {
                        for (int i = 1; i < 64; ++i) {
                                int position =
                                    (this->selected_move_index + i) % 64;
                                if (this->legal_moves[position]) {
                                        this->selected_move_index = position;
                                        break;
                                }
                        }
                }
        }
}
