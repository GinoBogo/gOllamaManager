/* ************************************************************************** */
/*
    @file
        unicode.c

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#include "unicode.h"

#include <stddef.h> // size_t
#include <stdlib.h> // mbstowcs
#include <string.h> // strlen
#include <wchar.h>  // wchar_t, mbstowcs, wcswidth

#include "config.h"

// -----------------------------------------------------------------------------
// Fullwidth conversion
// -----------------------------------------------------------------------------

uint32_t fullwidth_to_halfwidth(uint32_t cp) {
    // Fullwidth ! " # $ % & ' ( ) * + , - . / 0-9 : ; < = > ? @ A-Z [ \ ] ^ _ ` a-z { | } ~
    if (cp >= 0xFF01 && cp <= 0xFF5E) {
        return cp - 0xFF01 + 0x21;
    }
    // Specific override for U+FF5C (fullwidth vertical bar) – ensure it becomes '|'
    if (cp == 0xFF5C) {
        return '|';
    }
    // Fullwidth cent, pound, etc. (optional)
    if (cp == 0xFFE0) { // cent
        return 0xA2;
    }
    if (cp == 0xFFE1) { // pound
        return 0xA3;
    }
    if (cp == 0xFFE5) { // yen
        return 0xA5;
    }
    // Everything else stays as is
    return cp;
}

// -----------------------------------------------------------------------------
// UTF-8 codec
// -----------------------------------------------------------------------------

uint32_t utf8_decode(const char *s, int *len) {
    unsigned char c = (unsigned char)s[0];

    if (c < 0x80) {
        *len = 1;
        return c;
    }

    if ((c & 0xE0) == 0xC0 && //
        (s[1] & 0xC0) == 0x80) {
        *len = 2;
        return ((c & 0x1F) << 6) | (s[1] & 0x3F);
    }

    if ((c & 0xF0) == 0xE0 &&    //
        (s[1] & 0xC0) == 0x80 && //
        (s[2] & 0xC0) == 0x80) {
        *len = 3;
        return ((c & 0x0F) << 12) | ((s[1] & 0x3F) << 6) | (s[2] & 0x3F);
    }

    if ((c & 0xF8) == 0xF0 &&    //
        (s[1] & 0xC0) == 0x80 && //
        (s[2] & 0xC0) == 0x80 && //
        (s[3] & 0xC0) == 0x80) {
        *len = 4;
        return ((c & 0x07) << 18) | ((s[1] & 0x3F) << 12) | ((s[2] & 0x3F) << 6) | (s[3] & 0x3F);
    }

    *len = 1;
    return 0xFFFD; // replacement character
}

int utf8_encode(uint32_t cp, char *buf) {
    if (cp < 0x80) {
        buf[0] = (char)cp;
        return 1;
    }

    if (cp < 0x800) {
        buf[0] = (char)(0xC0 | (cp >> 6));
        buf[1] = (char)(0x80 | (cp & 0x3F));
        return 2;
    }

    if (cp < 0x10000) {
        buf[0] = (char)(0xE0 | (cp >> 12));
        buf[1] = (char)(0x80 | ((cp >> 6) & 0x3F));
        buf[2] = (char)(0x80 | (cp & 0x3F));
        return 3;
    }

    buf[0] = (char)(0xF0 | (cp >> 18));
    buf[1] = (char)(0x80 | ((cp >> 12) & 0x3F));
    buf[2] = (char)(0x80 | ((cp >> 6) & 0x3F));
    buf[3] = (char)(0x80 | (cp & 0x3F));
    return 4;
}

int utf8_strlen(const char *str) {
    if (!str || !*str)
        return 0;

    // Convert UTF-8 to wide characters for width calculation
    wchar_t wc[MAX_LINE_LEN];
    size_t  len = mbstowcs(wc, str, MAX_LINE_LEN - 1);

    if (len == (size_t)-1) {
        // Fallback: return byte count if conversion fails
        return (int)strlen(str);
    }
    wc[len] = L'\0';

    // wcswidth returns display columns (handles CJK, emojis, etc.)
    int width = wcswidth(wc, (int)len);
    return (width < 0) ? (int)strlen(str) : width;
}

// -----------------------------------------------------------------------------
// Fullwidth sanitizer
// -----------------------------------------------------------------------------

void sanitize_fullwidth(char *dst, const char *src, size_t dst_size) {
    size_t di = 0;

    while (*src && di < dst_size - 4) { // room for worst-case 4 bytes
        int len;

        uint32_t cp = utf8_decode(src, &len);
        if (cp == 0xFFFD) {
            // invalid sequence: copy raw byte as '?'
            dst[di++] = '?';
            src++;
            continue;
        }

        uint32_t converted = fullwidth_to_halfwidth(cp);
        if (converted != cp) {
            char buf[4];
            int  n = utf8_encode(converted, buf);
            for (int i = 0; i < n && di < dst_size - 1; i++) {
                dst[di++] = buf[i];
            }
        } else {
            // keep original UTF-8 bytes
            for (int i = 0; i < len && di < dst_size - 1; i++) {
                dst[di++] = src[i];
            }
        }
        src += len;
    }
    dst[di] = '\0';
}
