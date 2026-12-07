#include <iostream>
#include <ncurses.h>

#include "./app/app.hpp"
#include "./emulator/board.hpp"

using namespace std;

// Returns a 0 - 63 index in the chess board array based on the chess notation
// of a position (a1 - h8).
//

int main() {
        Board *board = new Board();
        App *app = new App(board);

        initscr();
        noecho();
        curs_set(0);

        try {
                app->play();
        } catch (Quit) {
                cout << "Exiting !" << endl;
        }
        endwin();

        return 0;
}
