/* ************************************************************************** */
/*
    @file
        shell.h

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#ifndef SHELL_H
#define SHELL_H

#include "config.h"

#include <stddef.h> // size_t

// -----------------------------------------------------------------------------
// Shell / process helpers
// -----------------------------------------------------------------------------

/**
 * @brief Clear the terminal screen using ANSI escape codes.
 *
 * Sends the clear-screen and home-cursor sequence to stdout.
 */
void clear_term(void);

/**
 * @brief Change current working directory to root ("/")
 *
 * This function attempts to change the process's working directory to root. If
 * the operation fails, it is ignored (best effort).
 */
UNUSED_FUNC
void chdir2root(void);

/**
 * @brief Change current working directory to user's home ("/home/user")
 *
 * This function attempts to change the process's working directory to the
 * user's home directory. If the operation fails, it is ignored (best effort).
 */
void chdir2home(void);

/**
 * @brief Change current working directory to a specified path, ignoring errors.
 *
 * This function attempts to change the process's working directory to the given
 * path. If the operation fails, it is ignored (best effort). Useful for
 * restoring a previous working directory when we don't care about success.
 *
 * @param[in] path The directory to change to.
 */
void chdir2prev(const char *path);

/**
 * @brief Run a shell command and capture its standard output.
 *
 * @param[in] cmd The shell command to execute.
 * @param[out] out Buffer to store the command's stdout (may be NULL).
 * @param[in] sz Size of the output buffer (ignored if out is NULL).
 * @return Exit status of the command, or -1 if popen() fails.
 */
int run_cmd(const char *cmd, char *out, size_t sz);

#endif /* SHELL_H */
