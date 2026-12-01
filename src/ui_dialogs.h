/* ************************************************************************** */
/*
    @file
        ui_dialogs.h

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#ifndef UI_DIALOGS_H
#define UI_DIALOGS_H

#include "config.h"

// -----------------------------------------------------------------------------
// Dialog drawing
// -----------------------------------------------------------------------------

/**
 * @brief Draw the model information dialog.
 */
void draw_info_dialog(void);

/**
 * @brief Draw a generic text-input dialog with a title and a footer hint.
 *
 * @param[in] title Null-terminated title string.
 * @param[in] hint  Null-terminated footer hint string.
 */
void draw_input_dialog(const char *title, const char *hint);

/**
 * @brief Draw the pull model dialog with text input.
 */
void draw_pull_dialog(void);

/**
 * @brief Draw the search dialog with text input.
 */
void draw_search_dialog(void);

/**
 * @brief Draw a confirmation dialog with OK and Cancel buttons.
 */
void draw_confirm_dialog(void);

#endif /* UI_DIALOGS_H */
