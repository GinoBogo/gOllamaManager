/* ************************************************************************** */
/*
    @file
        ui_draw.c

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#include "ui_draw.h"

#include <ncurses.h> // ACS_*, mvprintw
#include <pthread.h> // pthread_mutex_lock/unlock
#include <stdarg.h>  // va_list, va_start, va_end
#include <stddef.h>  // NULL
#include <stdio.h>   // snprintf
#include <string.h>  // strcmp, strlen

#include "app_state.h"
#include "strutil.h"

// -----------------------------------------------------------------------------
// Dialog box
// -----------------------------------------------------------------------------

void draw_dialog_box(int w, int h, int sy, int sx, const char *title) {
    // Background fill (solid block)
    attron(COLOR_PAIR(CP_DIALOG));
    for (int i = 0; i < h; i++) {
        mvhline(sy + i, sx, ' ', w);
    }
    attroff(COLOR_PAIR(CP_DIALOG));

    // Border
    attron(COLOR_PAIR(CP_DIALOG_BORDER));
    // clang-format off
    mvhline(sy        , sx        , ACS_HLINE, w);
    mvhline(sy + h - 1, sx        , ACS_HLINE, w);
    mvvline(sy        , sx        , ACS_VLINE, h);
    mvvline(sy        , sx + w - 1, ACS_VLINE, h);

    mvaddch(sy        , sx        , ACS_ULCORNER);
    mvaddch(sy        , sx + w - 1, ACS_URCORNER);
    mvaddch(sy + h - 1, sx        , ACS_LLCORNER);
    mvaddch(sy + h - 1, sx + w - 1, ACS_LRCORNER);
    // clang-format on
    attroff(COLOR_PAIR(CP_DIALOG_BORDER));

    // Title
    if (title != NULL && strlen(title) > 0) {
        int title_len = (int)strlen(title);
        attron(COLOR_PAIR(CP_HEADER) | A_BOLD);
        mvprintw(sy, sx + (w - title_len - 2) / 2, " %s ", title);
        attroff(A_BOLD | COLOR_PAIR(CP_HEADER));
    }
}

// -----------------------------------------------------------------------------
// Header
// -----------------------------------------------------------------------------

void draw_header(void) {
    attron(COLOR_PAIR(CP_HEADER));
    {
        attron(A_BOLD);
        // Clear row 0 and row 3 with spaces
        mvhline(0, 0, ' ', cols);
        mvhline(3, 0, ' ', cols);
        mvprintw(1, 2, " OLLAMA (%s) MODELS MANAGER v%s ", st.ollama_version, APP_VERSION);
        attroff(A_BOLD);

        if (strlen(st.status)) {
            attron(COLOR_PAIR(CP_SUCCESS));
            mvprintw(1, cols - strlen(st.status) - 3, " %s ", st.status);
            attroff(COLOR_PAIR(CP_SUCCESS));
        }
    }
    attroff(COLOR_PAIR(CP_HEADER));

    attron(COLOR_PAIR(CP_BORDER));
    {
        mvhline(3, 0, ACS_HLINE, cols);
        mvaddch(3, 0, ACS_LTEE);
        mvaddch(3, cols - 1, ACS_RTEE);
    }
    attroff(COLOR_PAIR(CP_BORDER));
}

// -----------------------------------------------------------------------------
// Hints bar
// -----------------------------------------------------------------------------

void draw_hints_bar(void) {
    int x = 2;
    int y = rows - 4;

    attron(COLOR_PAIR(CP_BORDER));
    mvhline(y, 0, ACS_HLINE, cols);
    mvaddch(y, 0, ACS_LTEE);
    mvaddch(y, cols - 1, ACS_RTEE);
    attroff(COLOR_PAIR(CP_BORDER));

    y += 1;
    // Clear the hint line to avoid artifacts when text length changes
    move(y, 0);
    clrtoeol();
    // Always available
    print_hint(&x, y, "[▲/▼] Nav", true);
    print_hint(&x, y, "[◀/▶] Tabs", true);
    // Tab 0 only (and requires installed models)
    print_hint(&x, y, "[I] Info", st.tab == 0 && st.ls_model_cnt);
    print_hint(&x, y, "[D] Delete", st.tab == 0 && st.ls_model_cnt);
    print_hint(&x, y, "[R] Run", st.tab == 0 && st.ls_model_cnt);
    // Tab 1 only (and requires running models)
    print_hint(&x, y, "[S] Stop", st.tab == 1 && st.ps_model_cnt);
    // Always available
    print_hint(&x, y, "[P] Pull", true);
    print_hint(&x, y, "[U] Update", true);
    print_hint(&x, y, "[/] Search", true);
    // Login/Logout
    print_hint(&x, y, st.username[0] ? "[L] Logout" : "[L] Login", true);
    print_hint(&x, y, "[Q] Quit", true);

    if (st.pulling) {
        attron(COLOR_PAIR(CP_WARNING));
        mvprintw(y, cols - 22, " Pull in progress... ");
        attroff(COLOR_PAIR(CP_WARNING));
    }
}

// -----------------------------------------------------------------------------
// Tabs
// -----------------------------------------------------------------------------

void draw_tabs(void) {
    int y = 5;

    if (st.tab == 0) {
        attron(COLOR_PAIR(CP_SELECTED) | A_BOLD);
    } else {
        attron(COLOR_PAIR(CP_ACCENT));
    }

    mvprintw(y, 2, " INSTALLED MODELS ");
    attroff(A_BOLD | COLOR_PAIR(CP_SELECTED) | COLOR_PAIR(CP_ACCENT));

    if (st.tab == 1) {
        attron(COLOR_PAIR(CP_SELECTED) | A_BOLD);
    } else {
        attron(COLOR_PAIR(CP_ACCENT));
    }

    mvprintw(y, 22, " RUNNING MODELS ");
    attroff(A_BOLD | COLOR_PAIR(CP_SELECTED) | COLOR_PAIR(CP_ACCENT));
}

// -----------------------------------------------------------------------------
// Search indicator
// -----------------------------------------------------------------------------

void draw_search(void) {
    const int x = 60;
    const int y = 5;

    attron(COLOR_PAIR(CP_ACCENT));
    mvprintw(y, x, "Search:");
    attroff(COLOR_PAIR(CP_ACCENT));

    attron(COLOR_PAIR(CP_DEFAULT));
    if (strlen(st.filter)) {
        attron(COLOR_PAIR(CP_SUCCESS));
        mvprintw(y, x + 8, "%-30s", st.filter);
        attroff(COLOR_PAIR(CP_SUCCESS));
    } else {
        mvprintw(y, x + 8, "%-30s", "(none)");
    }
    attroff(COLOR_PAIR(CP_DEFAULT));
}

// -----------------------------------------------------------------------------
// Installed model list
// -----------------------------------------------------------------------------

void draw_model_list(void) {
    int yh      = 7;
    int ylist   = yh + 2;
    int maxrows = rows - yh - 11;
    if (maxrows < 1)
        maxrows = 1;
    int x_name = 2;
    int x_id   = x_name + st.col_name;
    int x_size = x_id + st.col_id;
    int x_date = x_size + st.col_size;

    for (int i = yh; i <= ylist + maxrows; i++) {
        move(i, 2);
        clrtoeol();
    }

    attron(COLOR_PAIR(CP_ACCENT) | A_BOLD);
    // clang-format off
    mvprintw(yh, x_name, "MODEL NAME");
    mvprintw(yh, x_id  , "ID"        );
    mvprintw(yh, x_size, "SIZE"      );
    mvprintw(yh, x_date, "MODIFIED"  );
    // clang-format on
    attroff(A_BOLD | COLOR_PAIR(CP_ACCENT));

    attron(COLOR_PAIR(CP_BORDER));
    mvhline(yh + 1, 2, ACS_HLINE, cols - 4);
    attroff(COLOR_PAIR(CP_BORDER));

    for (int i = 0; i < maxrows; i++) mvprintw(ylist + i, 2, "%*s", cols - 4, "");

    pthread_mutex_lock(&st.mutex);

    // Count visible (filtered) models
    int visible_count = 0;
    for (int i = 0; i < st.ls_model_cnt; i++) {
        if (!strlen(st.filter) || str_casestr(st.ls_models[i].name, st.filter))
            visible_count++;
    }

    // Clamp selection to valid range
    if (st.sel_ls_model >= visible_count)
        st.sel_ls_model = visible_count ? visible_count - 1 : 0;
    if (st.sel_ls_model < 0)
        st.sel_ls_model = 0;

    // Adjust scroll offset to keep selection visible
    if (st.sel_ls_model < st.ls_scroll_offset) {
        st.ls_scroll_offset = st.sel_ls_model;
    } else if (st.sel_ls_model >= st.ls_scroll_offset + maxrows) {
        st.ls_scroll_offset = st.sel_ls_model - maxrows + 1;
    }
    if (st.ls_scroll_offset < 0)
        st.ls_scroll_offset = 0;
    if (visible_count > maxrows && st.ls_scroll_offset > visible_count - maxrows) {
        st.ls_scroll_offset = visible_count - maxrows;
    }
    if (visible_count <= maxrows) {
        st.ls_scroll_offset = 0;
    }

    // Scroll indicators
    if (st.ls_scroll_offset > 0) {
        attron(COLOR_PAIR(CP_ACCENT));
        mvprintw(yh + 1, cols - 4, " ▲");
        attroff(COLOR_PAIR(CP_ACCENT));
    }
    if (st.ls_scroll_offset + maxrows < visible_count) {
        attron(COLOR_PAIR(CP_ACCENT));
        mvprintw(ylist + maxrows, cols - 4, " ▼");
        attroff(COLOR_PAIR(CP_ACCENT));
    }

    int disp = 0, row = ylist;

    for (int i = 0; i < st.ls_model_cnt && row < rows - 9; i++) {
        int running = 0;

        for (int j = 0; j < st.ps_model_cnt; j++)
            if (strcmp(st.ls_models[i].name, st.ps_models[j].name) == 0) {
                running = 1;
                break;
            }

        if (strlen(st.filter) && !str_casestr(st.ls_models[i].name, st.filter)) {
            continue;
        }

        // Skip items above the scroll window
        if (disp < st.ls_scroll_offset) {
            disp++;
            continue;
        }

        // Stop if we've filled the visible window
        if (row >= ylist + maxrows)
            break;

        if (disp == st.sel_ls_model && st.tab == 0) {
            attron(COLOR_PAIR(CP_SELECTED));
        } else if (running) {
            attron(COLOR_PAIR(CP_RUNNING));
        } else {
            attron(COLOR_PAIR(CP_DEFAULT));
        }

        char disp_name[MAX_NAME_LEN + 3];
        snprintf(disp_name, sizeof(disp_name), "%s%s", running ? "* " : "  ", st.ls_models[i].name);
        // clang-format off
        mvprintw(row, x_name, "%-*.*s", st.col_name - 1, st.col_name - 1, disp_name        );
        mvprintw(row, x_id  , "%-*.*s", st.col_id   - 1, st.col_id   - 1, st.ls_models[i].id  );
        mvprintw(row, x_size, "%-*.*s", st.col_size - 1, st.col_size - 1, st.ls_models[i].size);
        mvprintw(row, x_date, "%-*.*s", st.col_date - 1, st.col_date - 1, st.ls_models[i].date);
        // clang-format on
        attroff(COLOR_PAIR(CP_SELECTED) | COLOR_PAIR(CP_RUNNING) | COLOR_PAIR(CP_DEFAULT));

        row++;
        disp++;
    }

    if (disp == 0) {
        attron(COLOR_PAIR(CP_WARNING));
        if (strlen(st.filter)) {
            mvprintw(ylist, 2, "No models match filter: %s", st.filter);
        } else {
            mvprintw(ylist, 2, "No models found. Press 'P' to pull.");
        }
        attroff(COLOR_PAIR(CP_WARNING));
    }
    pthread_mutex_unlock(&st.mutex);
}

// -----------------------------------------------------------------------------
// Running model list
// -----------------------------------------------------------------------------

void draw_running_list(void) {
    int yh      = 7;
    int ylist   = yh + 2;
    int maxrows = rows - yh - 11;
    if (maxrows < 1)
        maxrows = 1;
    int x_name = 2;
    int x_id   = x_name + st.rcol_name;
    int x_size = x_id + st.rcol_id;
    int x_proc = x_size + st.rcol_size;
    int x_ctx  = x_proc + st.rcol_proc;
    int x_run  = x_ctx + st.rcol_ctx;
    int x_exp  = x_run + st.rcol_runner;

    for (int i = yh; i <= ylist + maxrows; i++) {
        move(i, 2);
        clrtoeol();
    }

    attron(COLOR_PAIR(CP_ACCENT) | A_BOLD);
    // clang-format off
    mvprintw(yh, x_name, "MODEL NAME");
    mvprintw(yh, x_id  , "ID"        );
    mvprintw(yh, x_size, "SIZE"      );
    mvprintw(yh, x_proc, "PROCESSOR" );
    mvprintw(yh, x_ctx , "CONTEXT"   );
    mvprintw(yh, x_run , "RUNNER"    );
    mvprintw(yh, x_exp , "EXPIRES"   );
    // clang-format on
    attroff(A_BOLD | COLOR_PAIR(CP_ACCENT));

    attron(COLOR_PAIR(CP_BORDER));
    mvhline(yh + 1, 2, ACS_HLINE, cols - 4);
    attroff(COLOR_PAIR(CP_BORDER));

    for (int i = 0; i < maxrows; i++) mvprintw(ylist + i, 2, "%*s", cols - 4, "");

    pthread_mutex_lock(&st.mutex);

    // Clamp selection to valid range
    if (st.sel_ps_model >= st.ps_model_cnt)
        st.sel_ps_model = st.ps_model_cnt ? st.ps_model_cnt - 1 : 0;
    if (st.sel_ps_model < 0)
        st.sel_ps_model = 0;

    // Adjust scroll offset to keep selection visible
    if (st.sel_ps_model < st.ps_scroll_offset) {
        st.ps_scroll_offset = st.sel_ps_model;
    } else if (st.sel_ps_model >= st.ps_scroll_offset + maxrows) {
        st.ps_scroll_offset = st.sel_ps_model - maxrows + 1;
    }
    if (st.ps_scroll_offset < 0)
        st.ps_scroll_offset = 0;
    if (st.ps_model_cnt > maxrows && st.ps_scroll_offset > st.ps_model_cnt - maxrows) {
        st.ps_scroll_offset = st.ps_model_cnt - maxrows;
    }
    if (st.ps_model_cnt <= maxrows) {
        st.ps_scroll_offset = 0;
    }

    // Scroll indicators
    if (st.ps_scroll_offset > 0) {
        attron(COLOR_PAIR(CP_ACCENT));
        mvprintw(yh + 1, cols - 4, " ▲");
        attroff(COLOR_PAIR(CP_ACCENT));
    }
    if (st.ps_scroll_offset + maxrows < st.ps_model_cnt) {
        attron(COLOR_PAIR(CP_ACCENT));
        mvprintw(ylist + maxrows, cols - 4, " ▼");
        attroff(COLOR_PAIR(CP_ACCENT));
    }

    int row = ylist;

    for (int i = 0; i < st.ps_model_cnt && row < rows - 9; i++) {
        if (i < st.ps_scroll_offset)
            continue;
        if (row >= ylist + maxrows)
            break;

        if (i == st.sel_ps_model && st.tab == 1) {
            attron(COLOR_PAIR(CP_SELECTED));
        } else {
            attron(COLOR_PAIR(CP_DEFAULT));
        }
        // clang-format off
        mvprintw(row, x_name, "%-*.*s", st.rcol_name - 1, st.rcol_name - 1, st.ps_models[i].name   );
        mvprintw(row, x_id  , "%-*.*s", st.rcol_id   - 1, st.rcol_id   - 1, st.ps_models[i].id     );
        mvprintw(row, x_size, "%-*.*s", st.rcol_size - 1, st.rcol_size - 1, st.ps_models[i].size   );
        mvprintw(row, x_proc, "%-*.*s", st.rcol_proc - 1, st.rcol_proc - 1, st.ps_models[i].proc   );
        mvprintw(row, x_ctx , "%-*.*s", st.rcol_ctx  - 1, st.rcol_ctx  - 1, st.ps_models[i].context);
        mvprintw(row, x_run , "%-*.*s", st.rcol_runner - 1, st.rcol_runner - 1, st.ps_models[i].runner   );
        mvprintw(row, x_exp , "%-*.*s", st.rcol_exp  - 1, st.rcol_exp  - 1, st.ps_models[i].expires);
        // clang-format on
        attroff(COLOR_PAIR(CP_SELECTED) | COLOR_PAIR(CP_DEFAULT));
        row++;
    }
    if (st.ps_model_cnt == 0) {
        attron(COLOR_PAIR(CP_WARNING));
        mvprintw(ylist, 2, "No running models.");
        attroff(COLOR_PAIR(CP_WARNING));
    }
    pthread_mutex_unlock(&st.mutex);
}

// -----------------------------------------------------------------------------
// Status bar
// -----------------------------------------------------------------------------

void draw_status_bar(void) {
    int y = rows - 2;

    attron(COLOR_PAIR(CP_BORDER));
    // clang-format off
    mvhline(y, 0       , ACS_HLINE, cols);
    mvaddch(y, 0       , ACS_LTEE);
    mvaddch(y, cols - 1, ACS_RTEE);
    // clang-format on
    attroff(COLOR_PAIR(CP_BORDER));

    attron(COLOR_PAIR(CP_ACCENT));
    mvprintw(y + 1, 2, "Log:");
    attroff(COLOR_PAIR(CP_ACCENT));

    /* Reserve space on the right of the line for the "User:" indicator */
    const int user_field_w = 24; /* width of the username value */
    const int user_label_w = 6;  /* "User: " */

    int user_x = cols - user_field_w - user_label_w - 2;
    if (user_x < 0) {
        user_x = 0;
    }
    int log_w = user_x - 7 - 2; /* remaining width for the log message */
    if (log_w < 0) {
        log_w = 0;
    }

    attron(COLOR_PAIR(CP_DEFAULT));
    mvprintw(y + 1, 7, "%-*.*s", log_w, log_w, st.logmsg);
    attroff(COLOR_PAIR(CP_DEFAULT));

    attron(COLOR_PAIR(CP_ACCENT));
    mvprintw(y + 1, user_x, "User:");
    attroff(COLOR_PAIR(CP_ACCENT));

    attron(COLOR_PAIR(CP_DEFAULT));
    if (strlen(st.username)) {
        attron(COLOR_PAIR(CP_SUCCESS));
        mvprintw(y + 1, user_x + user_label_w, "%-*.*s", user_field_w, user_field_w, st.username);
        attroff(COLOR_PAIR(CP_SUCCESS));
    } else {
        mvprintw(y + 1, user_x + user_label_w, "%-*.*s", user_field_w, user_field_w, "(not signed in)");
    }
    attroff(COLOR_PAIR(CP_DEFAULT));
}

// -----------------------------------------------------------------------------
// Content
// -----------------------------------------------------------------------------

void draw_content(void) {
    draw_tabs();
    draw_search();

    if (st.tab == 0) {
        draw_model_list();
    } else {
        draw_running_list();
    }
}

// -----------------------------------------------------------------------------
// Full update & logging
// -----------------------------------------------------------------------------

void full_update(void) {
    werase(stdscr); // clear logical screen only
    draw_header();
    draw_content();
    draw_hints_bar();
    draw_status_bar();
    wnoutrefresh(stdscr); // queue updates
    doupdate();           // apply all updates at once
}

void log_msg(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(st.logmsg, sizeof(st.logmsg), fmt, ap);
    va_end(ap);

    draw_status_bar();
    refresh(); // immediate refresh for log messages
}
