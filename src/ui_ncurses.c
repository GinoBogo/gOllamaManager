/* ************************************************************************** */
/*
    @file
        ui_ncurses.c

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#include "ui_ncurses.h"

#include <ncurses.h> // initscr, endwin, getmaxyx

#include "app_state.h"

// -----------------------------------------------------------------------------
// ncurses initialization
// -----------------------------------------------------------------------------

void init_ncurses(void) {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    set_escdelay(100);
    timeout(100);
    curs_set(0);

    if (has_colors()) {
        start_color();
        use_default_colors();
        // clang-format off
        init_pair(CP_DEFAULT      , COLOR_WHITE , -1        );
        init_pair(CP_HEADER       , COLOR_WHITE , COLOR_BLUE);
        init_pair(CP_ACCENT       , COLOR_CYAN  , -1        );
        init_pair(CP_SUCCESS      , COLOR_GREEN , -1        );
        init_pair(CP_DANGER       , COLOR_RED   , -1        );
        init_pair(CP_WARNING      , COLOR_YELLOW, -1        );
        init_pair(CP_RUNNING      , COLOR_GREEN , -1        );
        init_pair(CP_SELECTED     , COLOR_BLACK , COLOR_CYAN);
        init_pair(CP_BORDER       , COLOR_BLUE  , -1        );
        init_pair(CP_DIALOG       , COLOR_WHITE , COLOR_BLUE);
        init_pair(CP_DIALOG_BORDER, COLOR_CYAN  , COLOR_BLUE);
        init_pair(CP_INFO_TEXT    , COLOR_YELLOW, COLOR_BLUE);
        // clang-format on
    }
    getmaxyx(stdscr, rows, cols);
}

// -----------------------------------------------------------------------------
// ncurses cleanup
// -----------------------------------------------------------------------------

void ui_cleanup(void) {
    endwin();
}
