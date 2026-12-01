/* ************************************************************************** */
/*
    @file
        strutil.h

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#ifndef STRUTIL_H
#define STRUTIL_H

#include "config.h"

#include <stddef.h>  // size_t
#include <stdbool.h> // bool

// -----------------------------------------------------------------------------
// String helpers
// -----------------------------------------------------------------------------

/**
 * @brief Case-insensitive string comparison for a specified number of
 * characters.
 *
 * @param[in] s1 First string to compare.
 * @param[in] s2 Second string to compare.
 * @param[in] n Maximum number of characters to compare.
 * @return int Zero if the strings are equal, negative if s1 is less than s2,
 * positive if s1 is greater than s2.
 */
OPTIMIZE_O3
int str_ncasecmp(const char *s1, const char *s2, size_t n);

/**
 * @brief Case-insensitive substring search (portable replacement for
 * strcasestr).
 *
 * @param[in] haystack String to search in.
 * @param[in] needle Substring to search for.
 * @return Pointer to the first occurrence of needle within haystack, or NULL if
 * not found.
 */
OPTIMIZE_O3
char *str_casestr(const char *haystack, const char *needle);

/**
 * @brief Check if a string is a recognized binary size unit.
 *
 * @param[in] s String to test.
 * @return true if s is a known unit (B, KB, MB, GB, TB).
 */
bool is_size_unit(const char *s);

/**
 * @brief Prints a styled hint at position (x,y) that may adjust the cursor
 * position based on the text length. The hint is displayed with either normal
 * or dimmed styling depending on the 'active' flag.
 *
 * @param[in] x Pointer to integer containing current X position.
 * @param[in] y Y coordinate for the print position (used by mvprintw).
 * @param[in] text Message to display.
 * @param[in] active Boolean flag that enables or disables normal styling.
 */
void print_hint(int *x, const int y, const char *text, bool active);

#endif /* STRUTIL_H */
