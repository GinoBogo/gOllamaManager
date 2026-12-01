/* ************************************************************************** */
/*
    @file
        input.h

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#ifndef INPUT_H
#define INPUT_H

#include "config.h"
#include "types.h"

// -----------------------------------------------------------------------------
// Input handling
// -----------------------------------------------------------------------------

/**
 * @brief Shared key-handler core for text-input dialogs.
 *
 * @param[in] active_flag Pointer to the st flag that keeps this dialog open.
 * @param[in] draw_fn Function that redraws the dialog.
 * @param[in] enter_fn Function that handles a confirmed (ENTER) submission.
 */
void handle_input_dialog_keys(int *active_flag, void (*draw_fn)(void),
                             void (*enter_fn)(void));

/**
 * @brief Handle keyboard input for the pull dialog.
 */
void handle_pull_dialog_keys(void);

/**
 * @brief Handle keyboard input for the search dialog.
 */
void handle_search_dialog_keys(void);

/**
 * @brief Handle keyboard input for the confirmation dialog.
 */
void handle_confirm_dialog_keys(void);

/**
 * @brief Get the name of the currently selected model (filtered).
 *
 * @param[out] out_buf Destination buffer (must have at least MAX_NAME_LEN bytes).
 * @return 1 if a name was copied, 0 if none selected.
 */
int get_selected_model_name(char *out_buf);

/**
 * @brief Get the count of visible models (after filtering).
 *
 * @return Number of visible models.
 */
int get_visible_model_count(void);

/**
 * @brief Handle main UI keyboard input.
 */
void handle_main_keys(int ch);

/**
 * @brief Execute the ollama pull command for a model.
 *
 * @param[in] model_name The name of the model to pull.
 */
void execute_pull_model(const char *model_name);

/**
 * @brief Execute the ollama run command for a model.
 *
 * @param[in] model_name The name of the model to run.
 */
void execute_run_model(const char *model_name);

/**
 * @brief Handle the Enter key press in the pull dialog.
 */
void pull_dialog_enter(void);

/**
 * @brief Handle the Enter key press in the search dialog.
 */
void search_dialog_enter(void);

#endif /* INPUT_H */
