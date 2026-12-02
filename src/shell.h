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
 * @brief Run a shell command and capture its standard output.
 *
 * Use this only for constant command strings. For commands that embed
 * user/model-supplied values, use run_cmd_argv() to avoid shell injection.
 *
 * @param[in] cmd The shell command to execute.
 * @param[out] out Buffer to store the command's stdout (may be NULL).
 * @param[in] sz Size of the output buffer (ignored if out is NULL).
 * @return Exit status of the command, or -1 if popen() fails.
 */
int run_cmd(const char *cmd, char *out, size_t sz);

/**
 * @brief Run a program without a shell, optionally capturing its output.
 *
 * The @p argv array must be NULL-terminated and argv[0] is the program name.
 * When @p out is non-NULL the child's combined stdout/stderr is captured into
 * the buffer; otherwise the child inherits the calling terminal (needed for
 * interactive commands such as `ollama pull`/`ollama run`).
 *
 * @param[in]  argv NULL-terminated argument vector.
 * @param[out] out  Buffer for combined output, or NULL to inherit terminal.
 * @param[in]  sz   Size of @p out (ignored when @p out is NULL).
 * @return Exit status of the program, or -1 on failure.
 */
int run_cmd_argv(const char *const argv[], char *out, size_t sz);

#endif /* SHELL_H */
