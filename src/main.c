/* ************************************************************************** */
/*
    @file
        main.c

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#include "app_state.h"
#include "data.h"
#include "input.h"
#include "shell.h"
#include "ui_dialogs.h"
#include "ui_draw.h"
#include "ui_ncurses.h"

#include <locale.h>  // setlocale, LC_ALL
#include <ncurses.h> // KEY_RESIZE, getmaxyx
#include <pthread.h> // pthread_mutex_lock/unlock
#include <stdio.h>   // fprintf, snprintf
#include <string.h>  // strlen

// (forward declare initialize_app)
static int initialize_app(void);

// -----------------------------------------------------------------------------
// Application initialization
// -----------------------------------------------------------------------------

static int initialize_app(void) {
    setlocale(LC_ALL, "");

    char test[256];
    run_cmd("ollama --version 2>/dev/null", test, sizeof(test));
    if (!strlen(test)) {
        fprintf(stderr, "Error: Ollama not found in PATH.\n");
        return 1;
    }

    app_state_init();
    st.dialog_insert    = 1; // default to insert mode
    st.ls_scroll_offset = 0;
    st.ps_scroll_offset = 0;

    init_ncurses();

    update_data();
    snprintf(st.status, sizeof(st.status), "Updated");
    snprintf(st.logmsg, sizeof(st.logmsg), "Loaded %d model(s), %d running", st.ls_model_cnt, st.ps_model_cnt);
    full_update();

    return 0;
}

// -----------------------------------------------------------------------------
// Entry point
// -----------------------------------------------------------------------------

int main(void) {
    if (initialize_app() != 0) {
        return 1;
    }

    int ch;

    while (1) {
        pthread_mutex_lock(&st.mutex);
        int need_update = st.need_update;
        pthread_mutex_unlock(&st.mutex);

        if (need_update) {
            pthread_mutex_lock(&st.mutex);
            st.need_update = 0;
            pthread_mutex_unlock(&st.mutex);

            snprintf(st.status, sizeof(st.status), "Updated");
            snprintf(st.logmsg, sizeof(st.logmsg), "Loaded %d model(s), %d running", st.ls_model_cnt, st.ps_model_cnt);
            full_update();
        }

        if (st.show_info) {
            ch = getch();
            if (ch == KEY_RESIZE) {
                getmaxyx(stdscr, rows, cols);
                resize_term(rows, cols);
                full_update();
                draw_info_dialog(); // declared in ui_dialogs.h; include below
                refresh();
                continue;
            }
            if (ch != ERR) {
                st.show_info = 0;
                full_update();
            }
            continue;
        }

        if (st.show_dialog) {
            handle_pull_dialog_keys();
            continue;
        }

        if (st.show_search) {
            handle_search_dialog_keys();
            continue;
        }

        if (st.confirm_active) {
            handle_confirm_dialog_keys();
            continue;
        }

        ch = getch();
        if (ch == ERR)
            continue;

        handle_main_keys(ch);
    }

    ui_cleanup();
    app_state_destroy();
    return 0;
}
