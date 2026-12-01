/* ************************************************************************** */
/*
    @file
        shell.c

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#include "shell.h"

#include <stdbool.h> // bool
#include <stdio.h>   // fflush, fgets, FILE, printf
#include <stdlib.h>  // system? 
#include <unistd.h>  // chdir, getcwd

// -----------------------------------------------------------------------------
// Terminal helpers
// -----------------------------------------------------------------------------

void clear_term(void) {
    printf("\033[2J\033[H");
    fflush(stdout);
}

// -----------------------------------------------------------------------------
// Working directory helpers
// -----------------------------------------------------------------------------

void chdir2root(void) {
    /* Change current working directory to root */
    if (chdir("/") == -1) {
        /* ignore – best effort */
    }
}

void chdir2home(void) {
    /* Change current working directory to user's home */
    if (chdir(getenv("HOME")) == -1) {
        /* ignore – best effort */
    }
}

void chdir2prev(const char *path) {
    if (chdir(path) == -1) {
        /* ignore – best effort */
    }
}

// -----------------------------------------------------------------------------
// Command execution
// -----------------------------------------------------------------------------

int run_cmd(const char *cmd, char *out, size_t sz) {
    if (!cmd || !out || !sz) {
        return -1;
    }

    out[0] = '\0';

    char old_cwd[4096];
    bool old_cwd_ok = getcwd(old_cwd, sizeof(old_cwd)) != NULL;

    chdir2home(); /* change to user's home for security */

    FILE *fp = popen(cmd, "r");
    if (!fp) {
        if (old_cwd_ok) {
            chdir2prev(old_cwd);
        }
        return -1;
    }

    char   buf[MAX_LINE_LEN];
    size_t len = 0;

    while (fgets(buf, sizeof(buf), fp) && len < sz - 1) {
        for (size_t i = 0; buf[i] != '\0' && len < sz - 1; ++i) {
            out[len++] = buf[i];
        }
    }
    out[len] = '\0';

    int status = pclose(fp);
    if (old_cwd_ok) {
        chdir2prev(old_cwd); /* restore original working directory */
    } else {
        chdir2home(); /* keep user's home if we couldn't get old cwd */
    }

    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }

    return -1;
}
