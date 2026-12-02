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

#include <stdio.h>     // fflush, fgets, FILE, printf
#include <string.h>    // memcpy
#include <sys/types.h> // pid_t, ssize_t
#include <sys/wait.h>  // waitpid, WIFEXITED, WEXITSTATUS
#include <unistd.h>    // close, dup2, fork, read, STDOUT_FILENO

#include "config.h"

// -----------------------------------------------------------------------------
// Terminal helpers
// -----------------------------------------------------------------------------

void clear_term(void) {
    printf("\033[2J\033[H");
    fflush(stdout);
}

// -----------------------------------------------------------------------------
// Command execution
// -----------------------------------------------------------------------------

int run_cmd(const char *cmd, char *out, size_t sz) {
    if (!cmd || !out || !sz) {
        return -1;
    }

    out[0] = '\0';

    FILE *fp = popen(cmd, "r");
    if (!fp) {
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

    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }

    return -1;
}

int run_cmd_argv(const char *const argv[], char *out, size_t sz) {
    if (!argv || !argv[0]) {
        return -1;
    }

    int capture = (out != NULL && sz > 0);
    if (capture) {
        out[0] = '\0';
    }

    int pipefd[2] = {-1, -1};
    if (capture && pipe(pipefd) == -1) {
        return -1;
    }

    pid_t pid = fork();
    if (pid == -1) {
        if (capture) {
            close(pipefd[0]);
            close(pipefd[1]);
        }
        return -1;
    }

    if (pid == 0) {
        /* Child */
        if (capture) {
            close(pipefd[0]);
            dup2(pipefd[1], STDOUT_FILENO);
            dup2(pipefd[1], STDERR_FILENO);
            close(pipefd[1]);
        }
        /* execvp takes char *const[]; the array itself is const-qualified */
        execvp(argv[0], (char *const *)argv);
        _exit(127);
    }

    /* Parent */
    if (capture) {
        close(pipefd[1]);

        char    buf[4096];
        size_t  len = 0;
        ssize_t n;

        while ((n = read(pipefd[0], buf, sizeof(buf))) > 0) {
            if (len < sz - 1) {
                size_t room = sz - 1 - len;
                size_t copy = ((size_t)n < room) ? (size_t)n : room;
                memcpy(out + len, buf, copy);
                len += copy;
            }
        }
        out[len] = '\0';
        close(pipefd[0]);
    }

    int status = 0;
    if (waitpid(pid, &status, 0) == -1) {
        return -1;
    }

    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }

    return -1;
}
