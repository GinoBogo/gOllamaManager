/* ************************************************************************** */
/*
    @file
        input.c

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#include "input.h"

#include <ctype.h>   // isprint
#include <ncurses.h> // KEY_*, getmaxyx
#include <pthread.h> // pthread_mutex_lock/unlock, pthread_create
#include <stddef.h>  // NULL
#include <stdio.h>   // fflush, getchar, printf, snprintf
#include <string.h>  // memset, strlen, strstr

#include "app_state.h"
#include "data.h"
#include "model_ops.h"
#include "shell.h"
#include "strutil.h"
#include "ui_dialogs.h"
#include "ui_draw.h"

// -----------------------------------------------------------------------------
// Shared input dialog key handler
// -----------------------------------------------------------------------------

void handle_input_dialog_keys(int *active_flag, void (*draw_fn)(void), void (*enter_fn)(void)) {
    int ch = getch();
    if (ch == 27) { // ESCAPE
        *active_flag = 0;
        memset(st.dialog_input, 0, sizeof(st.dialog_input));
        st.dialog_cursor = 0;
        st.dialog_scroll = 0;
        st.dialog_insert = 1;
        full_update();
        return;
    }
    if (ch == 10 || ch == 13) { // ENTER
        enter_fn();
        return;
    }

    int len         = (int)strlen(st.dialog_input);
    int field_width = 64 - (2 * 11);
    int visible     = field_width - 1;

    switch (ch) {
        case KEY_RESIZE:
            getmaxyx(stdscr, rows, cols);
            resize_term(rows, cols);
            full_update();
            draw_fn();
            refresh();
            break;

        case KEY_LEFT:
            if (st.dialog_cursor > 0) {
                st.dialog_cursor--;
                /* Scroll left when cursor reaches the left edge */
                if (st.dialog_cursor <= st.dialog_scroll) {
                    st.dialog_scroll = st.dialog_cursor;
                }
                if (st.dialog_scroll < 0) {
                    st.dialog_scroll = 0;
                }
                draw_fn();
                refresh();
            }
            break;

        case KEY_RIGHT:
            if (st.dialog_cursor < len) {
                st.dialog_cursor++;
                /* Scroll right when cursor reaches the right edge */
                if (st.dialog_cursor > st.dialog_scroll + visible) {
                    st.dialog_scroll = st.dialog_cursor - visible + 1;
                    if (st.dialog_scroll + visible > len) {
                        st.dialog_scroll = len - visible;
                    }
                    if (st.dialog_scroll < 0) {
                        st.dialog_scroll = 0;
                    }
                }
                draw_fn();
                refresh();
            }
            break;

        case KEY_HOME:
            st.dialog_cursor = 0;
            st.dialog_scroll = 0;
            draw_fn();
            refresh();
            break;

        case KEY_END:
            st.dialog_cursor = len;
            /* Ensure cursor is visible at the right edge */
            if (len > visible) {
                st.dialog_scroll = len - visible;
            } else {
                st.dialog_scroll = 0;
            }
            draw_fn();
            refresh();
            break;

        case KEY_DC: // Delete key (forward delete)
            if (st.dialog_cursor < len) {
                for (int i = st.dialog_cursor; i < len; i++) {
                    st.dialog_input[i] = st.dialog_input[i + 1];
                }
                /* Clamp scroll after text shrinks */
                int new_len = (int)strlen(st.dialog_input);
                if (st.dialog_scroll + visible > new_len) {
                    st.dialog_scroll = new_len - visible;
                    if (st.dialog_scroll < 0) {
                        st.dialog_scroll = 0;
                    }
                }
                draw_fn();
                refresh();
            }
            break;

        case 127:
        case KEY_BACKSPACE:
        case 8: // Backspace
            if (st.dialog_cursor > 0) {
                for (int i = st.dialog_cursor; i <= len; i++) {
                    st.dialog_input[i - 1] = st.dialog_input[i];
                }
                st.dialog_cursor--;
                /* Scroll left when cursor reaches the left edge */
                if (st.dialog_cursor < st.dialog_scroll) {
                    st.dialog_scroll = st.dialog_cursor;
                    if (st.dialog_scroll < 0) {
                        st.dialog_scroll = 0;
                    }
                }
                draw_fn();
                refresh();
            }
            break;

        case KEY_IC: // Insert key – toggle insert/overwrite mode
            st.dialog_insert = !st.dialog_insert;
            draw_fn();
            refresh();
            break;

        default:
            if (ch >= 32 && ch <= 126 && isprint(ch)) {
                if (st.dialog_insert) {
                    // Insert mode: make room for new character
                    if (len < MAX_NAME_LEN - 1) {
                        for (int i = len; i >= st.dialog_cursor; i--) {
                            st.dialog_input[i + 1] = st.dialog_input[i];
                        }
                        st.dialog_input[st.dialog_cursor] = (char)ch;
                        st.dialog_cursor++;
                        /* Scroll right to keep cursor visible */
                        if (st.dialog_cursor > st.dialog_scroll + visible) {
                            st.dialog_scroll = st.dialog_cursor - visible + 1;
                            if (st.dialog_scroll < 0) {
                                st.dialog_scroll = 0;
                            }
                        }
                        draw_fn();
                        refresh();
                    }
                } else {
                    // Overwrite mode
                    if (st.dialog_cursor < len) {
                        st.dialog_input[st.dialog_cursor] = (char)ch;
                        st.dialog_cursor++;
                        /* Scroll right to keep cursor visible */
                        if (st.dialog_cursor > st.dialog_scroll + visible) {
                            st.dialog_scroll = st.dialog_cursor - visible + 1;
                            if (st.dialog_scroll < 0) {
                                st.dialog_scroll = 0;
                            }
                        }
                        draw_fn();
                        refresh();
                    } else if (len < MAX_NAME_LEN - 1) {
                        // At end: append
                        st.dialog_input[len]     = (char)ch;
                        st.dialog_input[len + 1] = '\0';
                        st.dialog_cursor++;
                        /* Scroll right to keep cursor visible */
                        if (st.dialog_cursor > st.dialog_scroll + visible) {
                            st.dialog_scroll = st.dialog_cursor - visible + 1;
                            if (st.dialog_scroll < 0) {
                                st.dialog_scroll = 0;
                            }
                        }
                        draw_fn();
                        refresh();
                    }
                }
            }
            break;
    }
}

// -----------------------------------------------------------------------------
// Pull dialog
// -----------------------------------------------------------------------------

void pull_dialog_enter(void) {
    if (strlen(st.dialog_input)) {
        st.pulling     = 1;
        st.show_dialog = 0;
        full_update();

        execute_pull_model(st.dialog_input);
    }
}

void handle_pull_dialog_keys(void) {
    handle_input_dialog_keys(&st.show_dialog, draw_pull_dialog, pull_dialog_enter);
}

// -----------------------------------------------------------------------------
// Search dialog
// -----------------------------------------------------------------------------

void search_dialog_enter(void) {
    if (strlen(st.dialog_input)) {
        snprintf(st.filter, MAX_NAME_LEN, "%s", st.dialog_input);
        st.sel_ls_model     = 0;
        st.ls_scroll_offset = 0;
    } else {
        st.filter[0] = '\0';
    }
    st.show_search = 0;
    memset(st.dialog_input, 0, sizeof(st.dialog_input));
    st.dialog_cursor = 0;
    st.dialog_scroll = 0;
    st.dialog_insert = 1;
    full_update();
    log_msg("Search filter: %s", strlen(st.filter) ? st.filter : "(cleared)");
}

void handle_search_dialog_keys(void) {
    handle_input_dialog_keys(&st.show_search, draw_search_dialog, search_dialog_enter);
}

// -----------------------------------------------------------------------------
// Confirmation dialog
// -----------------------------------------------------------------------------

void handle_confirm_dialog_keys(void) {
    int ch = getch();
    if (ch == 27) { // ESCAPE
        st.confirm_active = 0;
        full_update();
        return;
    }
    switch (ch) {
        case KEY_RESIZE:
            getmaxyx(stdscr, rows, cols);
            resize_term(rows, cols);
            full_update();
            draw_confirm_dialog();
            refresh();
            break;

        case KEY_LEFT:
            st.confirm_choice = 1;
            draw_confirm_dialog();
            refresh();
            break;
        case KEY_RIGHT:
            st.confirm_choice = 0;
            draw_confirm_dialog();
            refresh();
            break;
        case '\t':
            st.confirm_choice = !st.confirm_choice;
            draw_confirm_dialog();
            refresh();
            break;
        case 10:
        case 13: // ENTER
            st.confirm_active = 0;
            full_update();
            if (st.confirm_choice == 1) {
                if (st.confirm_is_delete) {
                    remove_model(st.confirm_target);
                } else {
                    stop_model(st.confirm_target);
                }
                update_data();
                full_update();
            }
            break;
        default:
            break;
    }
}

// -----------------------------------------------------------------------------
// Selection helpers
// -----------------------------------------------------------------------------

int get_selected_model_name(char *out_buf) {
    int vis   = 0;
    int found = 0;

    pthread_mutex_lock(&st.mutex);
    for (int i = 0; i < st.ls_model_cnt; i++) {
        if (!strlen(st.filter) || str_casestr(st.ls_models[i].name, st.filter)) {
            if (vis == st.sel_ls_model) {
                snprintf(out_buf, MAX_NAME_LEN, "%s", st.ls_models[i].name);
                found = 1;
                break;
            }
            vis++;
        }
    }
    pthread_mutex_unlock(&st.mutex);
    return found;
}

int get_visible_model_count(void) {
    int vis = 0;

    pthread_mutex_lock(&st.mutex);
    for (int i = 0; i < st.ls_model_cnt; i++)
        if (!strlen(st.filter) || str_casestr(st.ls_models[i].name, st.filter)) {
            vis++;
        }
    pthread_mutex_unlock(&st.mutex);
    return vis;
}

// -----------------------------------------------------------------------------
// Execute pull / run
// -----------------------------------------------------------------------------

void execute_pull_model(const char *model_name) {
    const char *argv[] = {"ollama", "pull", model_name, NULL};

    def_prog_mode();
    endwin();
    clear_term();

    printf("\n");
    printf(
        "┌────────────────────────────────────────────────────────────────────"
        "─┐\n");
    printf(
        "│                            PULLING MODEL                           "
        " │\n");
    printf(
        "└────────────────────────────────────────────────────────────────────"
        "─┘\n");
    printf("\n");
    printf("Model: %s\n", model_name);
    printf(
        "─────────────────────────────────────────────────────────────────────"
        "──\n");
    fflush(stdout);

    int ret = run_cmd_argv(argv, NULL, 0);
    if (ret == 0)
        printf("[SUCCESS] Model '%s' pulled successfully.\n", model_name);
    else
        printf("[ERROR] Failed to pull model '%s'\n", model_name);

    printf("\nPress ENTER to continue...");
    fflush(stdout);
    getchar();

    reset_prog_mode();
    keypad(stdscr, TRUE);
    flushinp();
    update_data();
    st.pulling = 0;
    memset(st.dialog_input, 0, sizeof(st.dialog_input));
    st.dialog_cursor = 0;
    st.dialog_scroll = 0;
    st.dialog_insert = 1;
    snprintf(st.status, sizeof(st.status), "Pull complete");
    snprintf(st.logmsg, sizeof(st.logmsg), "Pulled model: %s", model_name);
    full_update();
}

void execute_run_model(const char *model_name) {
    const char *argv[] = {"ollama", "run", model_name, NULL};

    def_prog_mode();
    endwin();
    clear_term();

    printf("\n");
    printf(
        "┌────────────────────────────────────────────────────────────────────"
        "─┐\n");
    printf(
        "│                            RUNNING MODEL                           "
        " │\n");
    printf(
        "└────────────────────────────────────────────────────────────────────"
        "─┘\n");
    printf("\n");
    printf("Model: %s\n", model_name);
    printf(
        "─────────────────────────────────────────────────────────────────────"
        "──\n");
    fflush(stdout);

    int ret = run_cmd_argv(argv, NULL, 0);
    if (ret == 0)
        printf("[SUCCESS] Model '%s' run completed.\n", model_name);
    else
        printf("[ERROR] Failed to run model '%s'\n", model_name);

    printf("\nPress ENTER to continue...");
    fflush(stdout);
    getchar();

    reset_prog_mode();
    keypad(stdscr, TRUE);
    flushinp();
    update_data();
    memset(st.dialog_input, 0, sizeof(st.dialog_input));
    st.dialog_cursor = 0;
    st.dialog_scroll = 0;
    st.dialog_insert = 1;
    snprintf(st.status, sizeof(st.status), "Run complete");
    snprintf(st.logmsg, sizeof(st.logmsg), "Ran model: %s", model_name);
    full_update();
}

// -----------------------------------------------------------------------------
// Main key handler
// -----------------------------------------------------------------------------

void handle_main_keys(int ch) {
    switch (ch) {
        case 'q':
        case 'Q':
            st.quit = 1;
            break;

        case 'u':
        case 'U': {
            pthread_mutex_lock(&st.mutex);
            int busy = st.updating;
            pthread_mutex_unlock(&st.mutex);

            if (busy) {
                log_msg("Update already in progress...");
                break;
            }

            /* Reap the previous (finished) background worker, if any. */
            if (st.update_tid_valid) {
                pthread_join(st.update_tid, NULL);
                st.update_tid_valid = 0;
            }

            snprintf(st.status, sizeof(st.status), "Updating...");
            draw_header();
            refresh();

            pthread_t tid;
            if (pthread_create(&tid, NULL, update_thread, NULL) != 0) {
                log_msg("Failed to start update thread");
                full_update();
                break;
            }

            st.update_tid       = tid;
            st.update_tid_valid = 1;
        } break;

        case 'r':
        case 'R':
            if (st.tab == 0 && st.ls_model_cnt) {
                char name_buf[MAX_NAME_LEN];
                if (get_selected_model_name(name_buf)) {
                    execute_run_model(name_buf);
                }
            }
            break;

        case 'i':
        case 'I':
            if (st.tab == 0 && st.ls_model_cnt) {
                char name_buf[MAX_NAME_LEN];
                if (get_selected_model_name(name_buf)) {
                    show_info(name_buf);
                    draw_info_dialog();
                    refresh();
                    log_msg("Info for %s", name_buf);
                }
            }
            break;

        case KEY_UP:
            if (st.tab == 0 && st.ls_model_cnt) {
                int vis = get_visible_model_count();
                if (vis) {
                    st.sel_ls_model = (st.sel_ls_model - 1 + vis) % vis;
                    draw_model_list();
                    refresh();
                }
            } else if (st.tab == 1 && st.ps_model_cnt) {
                st.sel_ps_model = (st.sel_ps_model - 1 + st.ps_model_cnt) % st.ps_model_cnt;
                draw_running_list();
                refresh();
            }
            break;

        case KEY_DOWN:
            if (st.tab == 0 && st.ls_model_cnt) {
                int vis = get_visible_model_count();
                if (vis) {
                    st.sel_ls_model = (st.sel_ls_model + 1) % vis;
                    draw_model_list();
                    refresh();
                }
            } else if (st.tab == 1 && st.ps_model_cnt) {
                st.sel_ps_model = (st.sel_ps_model + 1) % st.ps_model_cnt;
                draw_running_list();
                refresh();
            }
            break;

        case KEY_LEFT:
            if (st.tab == 1) {
                st.tab              = 0;
                st.sel_ls_model     = 0;
                st.ls_scroll_offset = 0;
                st.filter[0]        = '\0';
                full_update();
            }
            break;

        case KEY_RIGHT:
            if (st.tab == 0) {
                st.tab              = 1;
                st.sel_ps_model     = 0;
                st.ps_scroll_offset = 0;
                st.filter[0]        = '\0';
                full_update();
            }
            break;

        case 'd':
        case 'D':
            if (st.tab == 0 && st.ls_model_cnt) {
                char name_buf[MAX_NAME_LEN];
                if (get_selected_model_name(name_buf)) {
                    // clang-format off
                    snprintf(st.confirm_msg   , sizeof(st.confirm_msg), "Delete model '%s' ?", name_buf);
                    snprintf(st.confirm_target, MAX_NAME_LEN          , "%s"                 , name_buf);
                    // clang-format on
                    st.confirm_is_delete = 1;
                    st.confirm_choice    = 1;
                    st.confirm_active    = 1;
                    draw_confirm_dialog();
                    refresh();
                }
            }
            break;

        case 's':
        case 'S':
            if (st.tab == 1 && st.ps_model_cnt) {
                /* Copy name under lock */
                char name_buf[MAX_NAME_LEN];

                pthread_mutex_lock(&st.mutex);
                if (st.sel_ps_model < st.ps_model_cnt) {
                    snprintf(name_buf, MAX_NAME_LEN, "%s", st.ps_models[st.sel_ps_model].name);
                } else {
                    name_buf[0] = '\0';
                }
                pthread_mutex_unlock(&st.mutex);

                if (name_buf[0]) {
                    // clang-format off
                    snprintf(st.confirm_msg   , sizeof(st.confirm_msg), "Stop model '%s' ?", name_buf);
                    snprintf(st.confirm_target, MAX_NAME_LEN          , "%s"               , name_buf);
                    // clang-format on
                    st.confirm_is_delete = 0;
                    st.confirm_choice    = 1;
                    st.confirm_active    = 1;
                    draw_confirm_dialog();
                    refresh();
                }
            }
            break;

        case 'p':
        case 'P':
            memset(st.dialog_input, 0, sizeof(st.dialog_input));
            st.dialog_cursor = 0;
            st.dialog_scroll = 0;
            st.dialog_insert = 1;
            st.show_dialog   = 1;
            draw_pull_dialog();
            refresh();
            break;

        case 'l':
        case 'L': {
            char out[512];
            if (st.username[0]) {
                // Logout
                int ret = run_cmd("ollama logout 2>&1", out, sizeof(out));
                if (ret == 0) {
                    st.username[0] = '\0';
                    log_msg("Logged out successfully");
                } else {
                    log_msg("Logout failed");
                }
            } else {
                // Login
                int ret = run_cmd("ollama login 2>&1", out, sizeof(out));
                if (ret == 0) {
                    if (fetch_username(out)) {
                        log_msg("Logged in as: %s", st.username);
                    } else if (strstr(out, "no method available for opening") || strstr(out, "xdg-open")) {
                        log_msg("Login needs a browser - not available over SSH");
                    } else {
                        log_msg("Login completed");
                    }
                } else {
                    log_msg("Login failed - run 'ollama login' in a terminal");
                }
            }
            draw_hints_bar();
            refresh();
            break;
        }

        case '/':
            memset(st.dialog_input, 0, sizeof(st.dialog_input));
            st.dialog_cursor = 0;
            st.dialog_scroll = 0;
            st.dialog_insert = 1;
            st.show_search   = 1;
            draw_search_dialog();
            refresh();
            break;

        case KEY_RESIZE:
            getmaxyx(stdscr, rows, cols);
            resize_term(rows, cols);
            full_update();
            break;

        default:
            break;
    }
}
