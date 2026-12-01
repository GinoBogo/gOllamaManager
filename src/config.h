/* ************************************************************************** */
/*
    @file
        config.h

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#ifndef CONFIG_H
#define CONFIG_H

#define _XOPEN_SOURCE 600 // POSIX.1-2001 (or use 700 for newer)
//
#include <ctype.h>   // isprint, tolower
#include <locale.h>  // LC_ALL, setlocale
#include <ncurses.h> // ACS_HLINE, ACS_LLCORNER, ACS_LRCORNER, ACS_LTEE, ACS_RTEE ...
#include <pthread.h> // pthread_create, pthread_detach, pthread_mutex_destroy, ...
#include <stdarg.h>  // va_list, va_start, va_end
#include <stdbool.h> // bool, false, true
#include <stdint.h>  // uint8_t, uint32_t
#include <stdio.h>   // FILE, fflush, fgets, fprintf, getchar, ...
#include <stdlib.h>  // WEXITSTATUS, WIFEXITED, exit, getenv, mbstowcs, system
#include <string.h>  // memcpy, memset, strcmp, strlen, strtok, ...
#include <strings.h> // strcasecmp
#include <unistd.h>  // NULL, chdir, getcwd
#include <wchar.h>   // wchar_t, wcswidth

// -----------------------------------------------------------------------------
// Constants
// -----------------------------------------------------------------------------

#define MAX_MODELS      256
#define MAX_NAME_LEN    128
#define MAX_ID_LEN      64
#define MAX_SIZE_LEN    32
#define MAX_DATE_LEN    64
#define MAX_PROC_LEN    64
#define MAX_CONTEXT_LEN 16
#define MAX_RUNNER_LEN  32
#define MAX_LINE_LEN    1024
#define MAX_LOG_LEN     512
#define MIN_COL_PAD     2
#define MAX_COL_WIDTH   64
#define MAX_CMD_OUT     32768

// -----------------------------------------------------------------------------
// Defines
// -----------------------------------------------------------------------------

#define UNUSED_FUNC __attribute__((__unused__)) // "unused function" warning remover

#if defined(__GNUC__) && !defined(__clang__)
#define OPTIMIZE_FUNC(level) __attribute__((optimize(level)))
#else
#define OPTIMIZE_FUNC(level)
#endif

#define OPTIMIZE_O2 OPTIMIZE_FUNC(2)
#define OPTIMIZE_O3 OPTIMIZE_FUNC(3)
#define APP_VERSION "1.5"

// -----------------------------------------------------------------------------
// `ncurses` Color Pairs
// -----------------------------------------------------------------------------

enum {
    CP_DEFAULT = 1,
    CP_HEADER,
    CP_ACCENT,
    CP_SUCCESS,
    CP_DANGER,
    CP_WARNING,
    CP_RUNNING,
    CP_SELECTED,
    CP_BORDER,
    CP_DIALOG,
    CP_DIALOG_BORDER,
    CP_INFO_TEXT
};

#endif /* CONFIG_H */
