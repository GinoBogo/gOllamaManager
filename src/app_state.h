/* ************************************************************************** */
/*
    @file
        app_state.h

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#ifndef APP_STATE_H
#define APP_STATE_H

#include "types.h"

// -----------------------------------------------------------------------------
// Global application state (defined in app_state.c)
// -----------------------------------------------------------------------------

extern AppState st;
extern int      rows;
extern int      cols;

/**
 * @brief Initialize the global application state.
 *
 * Zeroes the state, applies default field values and initializes the mutex.
 */
void app_state_init(void);

/**
 * @brief Destroy the global application state resources.
 *
 * Destroys the mutex. Must be called before program exit.
 */
void app_state_destroy(void);

#endif /* APP_STATE_H */
