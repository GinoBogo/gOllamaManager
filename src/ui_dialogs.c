/* ************************************************************************** */
/*
    @file
        ui_dialogs.c

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#include "ui_dialogs.h"
#include "app_state.h"
#include "ui_draw.h"
#include "unicode.h"

// -----------------------------------------------------------------------------
// Info dialog
// -----------------------------------------------------------------------------

void draw_info_dialog(void) {
    int w = cols - 4;
    int h = rows - 10;

    // clang-format off
    if (w > 90) { w = 90; }
    if (w < 40) { w = 40; }
    if (h > 30) { h = 30; }
    if (h < 10) { h = 10; }
    // clang-format on

    int sy = (rows - h) / 2;
    int sx = (cols - w) / 2;

    draw_dialog_box(w, h, sy, sx, "MODEL INFORMATION");

    attron(COLOR_PAIR(CP_INFO_TEXT) | A_BOLD);
    int   row     = sy + 2;
    char *saveptr = NULL;
    char *line    = strtok_r(st.info_out, "\n", &saveptr);
    while (line && row < sy + h - 2) {
        char disp[256];
        char sanitized[256];
        snprintf(disp, w - 4, "%s", line);
        sanitize_fullwidth(sanitized, disp, sizeof(sanitized));
        mvprintw(row, sx + 2, "%s", sanitized);
        row++;
        line = strtok_r(NULL, "\n", &saveptr);
    }
    attroff(COLOR_PAIR(CP_INFO_TEXT) | A_BOLD);

    attron(COLOR_PAIR(CP_ACCENT));
    mvprintw(sy + h - 2, sx + (w - 26) / 2, " Press any key to close ");
    attroff(COLOR_PAIR(CP_ACCENT));
}

// -----------------------------------------------------------------------------
// Generic input dialog
// -----------------------------------------------------------------------------

void draw_input_dialog(const char *title, const char *hint) {
    int w  = 64;
    int h  = 6;
    int sy = (rows - h) / 2;
    int sx = (cols - w) / 2;

    draw_dialog_box(w, h, sy, sx, title);

    attron(COLOR_PAIR(CP_DIALOG));
    mvprintw(sy + 2, sx + 3, "Model:");
    attroff(COLOR_PAIR(CP_DIALOG));

    int field_xpad  = 10;
    int field_start = sx + field_xpad;
    int field_width = w - (2 * field_xpad);

    /* Clear input field and print current buffer */
    attron(COLOR_PAIR(CP_ACCENT));
    for (int i = 0; i < field_width; i++) {
        mvaddch(sy + 2, field_start + i, ' ');
    }
    mvprintw(sy + 2, field_start, "%-*.*s", field_width - 1, field_width - 1, st.dialog_input);
    attroff(COLOR_PAIR(CP_ACCENT));

    /* Draw block cursor at dialog_cursor */
    int cursor_pos = st.dialog_cursor;
    if (cursor_pos >= field_width - 1) {
        cursor_pos = field_width - 1;
    }
    attron(A_REVERSE);
    if (cursor_pos < (int)strlen(st.dialog_input)) {
        mvaddch(sy + 2, field_start + cursor_pos, st.dialog_input[cursor_pos]);
    } else {
        mvaddch(sy + 2, field_start + cursor_pos, ' ');
    }
    attroff(A_REVERSE);

    attron(COLOR_PAIR(CP_ACCENT));
    int hint_len = (int)strlen(hint);
    mvprintw(sy + 4, sx + (w - hint_len - 2) / 2, " %s ", hint);
    attroff(COLOR_PAIR(CP_ACCENT));
}

void draw_pull_dialog(void) {
    draw_input_dialog("PULL MODEL", "Press ENTER to pull, ESC to cancel");
}

void draw_search_dialog(void) {
    draw_input_dialog("SEARCH MODEL", "Press ENTER to search, ESC to cancel");
}

// -----------------------------------------------------------------------------
// Confirmation dialog
// -----------------------------------------------------------------------------

void draw_confirm_dialog(void) {
    int msg_len  = strlen(st.confirm_msg);
    int msg_xpad = 2;

    int w = msg_xpad + (1 + msg_len + 1) + msg_xpad;
    if (w < 28)
        w = 28; /* Ensure minimum width for OK/Cancel buttons */
    int h  = 6;
    int sy = (rows - h) / 2;
    int sx = (cols - w) / 2;

    draw_dialog_box(w, h, sy, sx, "WARNING");

    int msg_x = sx + msg_xpad;

    attron(COLOR_PAIR(CP_DEFAULT));
    mvprintw(sy + 2, msg_x, " %s ", st.confirm_msg);
    attroff(COLOR_PAIR(CP_DEFAULT));

    int btn_ok_x     = sx + (w / 2) - 12;
    int btn_cancel_x = sx + (w / 2) + 2;

    attron(COLOR_PAIR(CP_ACCENT) | A_BOLD);
    if (st.confirm_choice == 1) {
        attron(A_REVERSE);
        mvprintw(sy + 4, btn_ok_x, "[   OK   ]");
        attroff(A_REVERSE);
        mvprintw(sy + 4, btn_cancel_x, "[ Cancel ]");
    } else {
        mvprintw(sy + 4, btn_ok_x, "[   OK   ]");
        attron(A_REVERSE);
        mvprintw(sy + 4, btn_cancel_x, "[ Cancel ]");
        attroff(A_REVERSE);
    }
    attroff(COLOR_PAIR(CP_ACCENT) | A_BOLD);
}
