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

#include <locale.h>  // setlocale, LC_ALL
#include <ncurses.h> // KEY_RESIZE, getmaxyx
#include <pthread.h> // pthread_mutex_lock/unlock
#include <stdio.h>   // fprintf, snprintf
#include <string.h>  // strlen

#include "app_state.h"
#include "data.h"
#include "input.h"
#include "shell.h"
#include "ui_dialogs.h"
#include "ui_draw.h"
#include "ui_ncurses.h"

// (forward declare initialize_app)
static int initialize_app(void);

// -----------------------------------------------------------------------------
// Application initialization
// -----------------------------------------------------------------------------

static int initialize_app(void) {
    setlocale(LC_ALL, "");
    app_state_init();

    char test[256];
    run_cmd("ollama --version 2>/dev/null", test, sizeof(test));
    if (!strlen(test)) {
        fprintf(stderr, "Error: Ollama not found in PATH.\n");
        return 1;
    }

    // Parse version from "ollama version is <version>"
    char *version_ptr = strstr(test, "is ");
    if (version_ptr) {
        version_ptr += 3; // Move past "is "
        // Remove trailing newline/carriage return
        version_ptr[strcspn(version_ptr, "\r\n")] = 0;
        strncpy(st.ollama_version, version_ptr, sizeof(st.ollama_version) - 1);
    } else {
        // Fallback: strip newline and use whole string if "is " not found
        test[strcspn(test, "\r\n")] = 0;
        strncpy(st.ollama_version, test, sizeof(st.ollama_version) - 1);
    }
    st.ollama_version[sizeof(st.ollama_version) - 1] = '\0';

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

    while (!st.quit) {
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

    /* Wait for any background update before tearing down shared state. */
    pthread_mutex_lock(&st.mutex);
    int       has_update = st.update_tid_valid;
    pthread_t update_tid = st.update_tid;
    pthread_mutex_unlock(&st.mutex);

    if (has_update) {
        pthread_join(update_tid, NULL);
    }

    ui_cleanup();
    printf("\nGoodbye.\n");
    app_state_destroy();
    return 0;
}
