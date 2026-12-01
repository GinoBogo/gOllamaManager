/* ************************************************************************** */
/*
    @file
        data.h

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#ifndef DATA_H
#define DATA_H

#include "types.h"

// -----------------------------------------------------------------------------
// Data update
// -----------------------------------------------------------------------------

/**
 * @brief Thread function to execute the ollama list command.
 *
 * This function runs the 'ollama list' command and outputs the result to the
 * specified buffer.
 *
 * @param[out] arg Pointer to the buffer where the output will be stored.
 * @return NULL Always returns NULL.
 */
void *ls_thread(void *arg);

/**
 * @brief Executes the 'ollama ps' command and stores the output.
 *
 * This function runs the command 'ollama ps' and redirects any error messages
 * to /dev/null. The output is stored in the buffer provided by the caller,
 * which must have a size of at least MAX_CMD_OUT.
 *
 * @param[out] arg Pointer to the buffer where the output will be stored.
 * @return NULL Always returns NULL.
 */
void *ps_thread(void *arg);

/**
 * @brief Update model and running data by invoking ollama commands.
 *
 * This function fetches fresh data into local buffers, then locks the mutex
 * only to memcpy the results into the global state. This minimizes UI stutter.
 */
void update_data(void);

/**
 * @brief Background thread function to update data without blocking the UI.
 *
 * @param[in] arg Unused thread argument.
 * @return NULL.
 */
void *update_thread(void *arg);

#endif /* DATA_H */
