/* ************************************************************************** */
/*
    @file
        unicode.h

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#ifndef UNICODE_H
#define UNICODE_H

#include <stddef.h> // size_t
#include <stdint.h> // uint32_t

// -----------------------------------------------------------------------------
// Unicode / UTF-8 helpers
// -----------------------------------------------------------------------------

/**
 * @brief Convert a fullwidth character (U+FF00–U+FFEF) to its halfwidth ASCII
 * equivalent.
 *
 * @param cp Unicode codepoint.
 * @return Converted codepoint, or original if not in fullwidth range.
 */
uint32_t fullwidth_to_halfwidth(uint32_t cp);

/**
 * @brief Decode one UTF-8 character and return its Unicode codepoint.
 *
 * @param s Pointer to UTF-8 string.
 * @param len Number of bytes consumed (output).
 * @return Unicode codepoint, or 0xFFFD on error.
 */
uint32_t utf8_decode(const char *s, int *len);

/**
 * @brief Encode a Unicode codepoint as UTF-8.
 *
 * @param cp Codepoint.
 * @param buf Output buffer (at least 4 bytes).
 * @return Number of bytes written.
 */
int utf8_encode(uint32_t cp, char *buf);

/**
 * @brief Calculate the length (in terminal columns) of a UTF-8 string.
 *
 * @param str UTF-8 encoded string.
 * @return Number of UTF-8 characters, or fallback to byte count on error.
 */
int utf8_strlen(const char *str);

/**
 * @brief Sanitize a UTF-8 string: convert fullwidth characters to halfwidth.
 *
 * @param dst Output buffer.
 * @param src Input string.
 * @param dst_size Size of output buffer.
 */
void sanitize_fullwidth(char *dst, const char *src, size_t dst_size);

#endif /* UNICODE_H */
