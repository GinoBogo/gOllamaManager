/* ************************************************************************** */
/*
    @file
        model_ops.h

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#ifndef MODEL_OPS_H
#define MODEL_OPS_H

#include <stdbool.h> // bool

// -----------------------------------------------------------------------------
// Model operations
// -----------------------------------------------------------------------------

/**
 * @brief Remove a model from the Ollama server.
 *
 * @param[in] name The name of the model to remove.
 */
void remove_model(const char *name);

/**
 * @brief Stop a running model.
 *
 * @param[in] name The name of the running model to stop.
 */
void stop_model(const char *name);

/**
 * @brief Retrieve detailed information about a model and show the info dialog.
 *
 * @param[in] name The name of the model to inspect.
 */
void show_info(const char *name);

/**
 * @brief Extract the signed-in username from `ollama login` output.
 *
 * Handles the typical outputs of `ollama login`, e.g.:
 *   "You are already signed in as user 'ginobogo'"
 * Leaves st.username empty if no username could be parsed (e.g. not signed
 * in, or the login could not complete because no browser is available,
 * such as over an SSH session).
 *
 * @param[in] out Output captured from a single `ollama login` invocation.
 * @return true if a username was parsed, false otherwise.
 */
bool fetch_username(const char *out);

#endif /* MODEL_OPS_H */
