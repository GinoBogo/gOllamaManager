/* ************************************************************************** */
/*
    @file
        ui_draw.h

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#ifndef UI_DRAW_H
#define UI_DRAW_H

#include "config.h"
#include "types.h"

// -----------------------------------------------------------------------------
// Drawing primitives
// -----------------------------------------------------------------------------

/**
 * @brief Draw a dialog box with background and border.
 *
 * @param[in] w Dialog width.
 * @param[in] h Dialog height.
 * @param[in] sy Starting Y position (row).
 * @param[in] sx Starting X position (column).
 * @param[in] title Null-terminated title string.
 */
void draw_dialog_box(int w, int h, int sy, int sx, const char *title);

/**
 * @brief Draw the application header with title and status.
 */
void draw_header(void);

/**
 * @brief Draw the hints bar with navigation and command hints.
 */
void draw_hints_bar(void);

/**
 * @brief Draw the tab bar (INSTALLED MODELS / RUNNING MODELS).
 */
void draw_tabs(void);

/**
 * @brief Draw the search filter indicator.
 */
void draw_search(void);

/**
 * @brief Draw the list of installed models with dynamic columns and scrolling.
 */
void draw_model_list(void);

/**
 * @brief Draw the list of running models with dynamic columns and scrolling.
 */
void draw_running_list(void);

/**
 * @brief Draw the status bar (log area) at the bottom of the screen.
 */
void draw_status_bar(void);

/**
 * @brief Draw the main content area (tabs, search, and current list).
 */
void draw_content(void);

/**
 * @brief Perform a full screen update (redraw everything).
 */
void full_update(void);

/**
 * @brief Update the log message area with a formatted message.
 *
 * @param[in] fmt printf-style format string.
 * @param[in] ... Variable arguments for the format string.
 */
void log_msg(const char *fmt, ...);

#endif /* UI_DRAW_H */
