/* ************************************************************************** */
/*
    @file
        app_state.c

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#include "app_state.h"

#include <pthread.h> // pthread_mutex_init, pthread_mutex_destroy
#include <stddef.h>  // NULL
#include <string.h>  // memset

// -----------------------------------------------------------------------------
// Global application state definition
// -----------------------------------------------------------------------------

AppState st;
int      rows;
int      cols;

// -----------------------------------------------------------------------------
// Initialization / cleanup
// -----------------------------------------------------------------------------

void app_state_init(void) {
    memset(&st, 0, sizeof(st));
    st.dialog_insert    = 1; // default to insert mode
    st.ls_scroll_offset = 0;
    st.ps_scroll_offset = 0;
    pthread_mutex_init(&st.mutex, NULL);
}

void app_state_destroy(void) {
    pthread_mutex_destroy(&st.mutex);
}
