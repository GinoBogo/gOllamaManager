/* ************************************************************************** */
/*
    @file
        ui_ncurses.h

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#ifndef UI_NCURSES_H
#define UI_NCURSES_H

#include "config.h"

// -----------------------------------------------------------------------------
// ncurses initialization & cleanup
// -----------------------------------------------------------------------------

/**
 * @brief Initialize ncurses environment and color pairs.
 */
void init_ncurses(void);

/**
 * @brief Clean up ncurses and restore terminal state.
 */
void ui_cleanup(void);

#endif /* UI_NCURSES_H */
