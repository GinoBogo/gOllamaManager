/* ************************************************************************** */
/*
    @file
        strutil.c

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#include "strutil.h"

#include <ctype.h>   // tolower
#include <ncurses.h> // mvprintw
#include <stddef.h>  // NULL
#include <stdint.h>  // uint8_t
#include <string.h>  // strlen
#include <strings.h> // strcasecmp

#include "app_state.h"
#include "unicode.h"

// -----------------------------------------------------------------------------
// Case-insensitive string helpers
// -----------------------------------------------------------------------------

OPTIMIZE_O3
int str_ncasecmp(const char *s1, const char *s2, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        uint8_t c1 = (uint8_t)s1[i];
        uint8_t c2 = (uint8_t)s2[i];

        if (c1 == '\0' && c2 == '\0') {
            return 0;
        }
        if (c1 == '\0' || c2 == '\0') {
            return c1 - c2;
        }

        uint8_t u1 = tolower(c1);
        uint8_t u2 = tolower(c2);

        if (u1 != u2) {
            return u1 - u2;
        }
    }
    return 0;
}

OPTIMIZE_O3
char *str_casestr(const char *haystack, const char *needle) {
    // Handle NULL pointers
    if (!haystack || !needle) {
        return NULL;
    }

    // Empty needle matches at start (POSIX behavior)
    if (*needle == '\0') {
        return (char *)haystack;
    }

    size_t n_len = strlen(needle);
    size_t h_len = strlen(haystack);

    // Check if the needle is longer than the haystack
    if (n_len > h_len) {
        return NULL;
    }

    for (size_t i = 0; i <= h_len - n_len; ++i) {
        if (str_ncasecmp(&haystack[i], needle, n_len) == 0) {
            return (char *)&haystack[i];
        }
    }
    return NULL;
}

// -----------------------------------------------------------------------------
// Size unit check
// -----------------------------------------------------------------------------

bool is_size_unit(const char *s) {
    if (!s)
        return false;
    static const char *units[] = {"B", "KB", "MB", "GB", "TB", NULL};
    for (int i = 0; units[i]; i++) {
        if (strcasecmp(s, units[i]) == 0)
            return true;
    }
    return false;
}

// -----------------------------------------------------------------------------
// Hint printing
// -----------------------------------------------------------------------------

void print_hint(int *x, const int y, const char *text, bool active) {
    if (active) {
        attron(COLOR_PAIR(CP_ACCENT));
    } else {
        attron(COLOR_PAIR(CP_ACCENT) | A_DIM);
    }

    mvprintw(y, *x, "%s", text);
    attroff(COLOR_PAIR(CP_ACCENT) | A_DIM);

    *x += (int)utf8_strlen(text) + 2;
    if (cols > 0 && *x >= cols) {
        *x = cols - 1;
    }
}
