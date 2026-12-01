/* ************************************************************************** */
/*
    @file
        model_ops.c

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#include "model_ops.h"

#include "app_state.h"
#include "shell.h"

#include <stdio.h>  // snprintf
#include <string.h> // memcpy, strchr, strlen

// -----------------------------------------------------------------------------
// Remove model
// -----------------------------------------------------------------------------

void remove_model(const char *name) {
    char cmd[MAX_LINE_LEN];
    char out[MAX_LOG_LEN - 32];

    snprintf(cmd, sizeof(cmd), "ollama rm %s 2>&1", name);

    int ret = run_cmd(cmd, out, sizeof(out));
    if (ret == 0) {
        snprintf(st.logmsg, sizeof(st.logmsg), "Removed model: %s", name);
        snprintf(st.status, sizeof(st.status), "Model removed");
    } else {
        size_t len = strlen(out);
        if (len > 0 && out[len - 1] == '\n') {
            out[len - 1] = '\0';
        }
        snprintf(st.logmsg, sizeof(st.logmsg), "Failed to remove %s: %s", name, out);
        snprintf(st.status, sizeof(st.status), "Delete failed");
    }
}

// -----------------------------------------------------------------------------
// Stop model
// -----------------------------------------------------------------------------

void stop_model(const char *name) {
    char cmd[MAX_LINE_LEN];
    char out[MAX_LOG_LEN - 32];

    snprintf(cmd, sizeof(cmd), "ollama stop %s 2>&1", name);

    int ret = run_cmd(cmd, out, sizeof(out));
    if (ret == 0) {
        snprintf(st.logmsg, sizeof(st.logmsg), "Stopped model: %s", name);
        snprintf(st.status, sizeof(st.status), "Model stopped");
    } else {
        size_t len = strlen(out);
        if (len > 0 && out[len - 1] == '\n') {
            out[len - 1] = '\0';
        }
        snprintf(st.logmsg, sizeof(st.logmsg), "Failed to stop %s: %s", name, out);
        snprintf(st.status, sizeof(st.status), "Stop failed");
    }
}

// -----------------------------------------------------------------------------
// Show info
// -----------------------------------------------------------------------------

void show_info(const char *name) {
    char cmd[MAX_LINE_LEN];

    snprintf(cmd, sizeof(cmd), "ollama show %s 2>&1", name);

    run_cmd(cmd, st.info_out, sizeof(st.info_out));
    st.show_info = 1;
}

// -----------------------------------------------------------------------------
// Fetch username
// -----------------------------------------------------------------------------

bool fetch_username(void) {
    char out[512];

    run_cmd("ollama login 2>&1", out, sizeof(out));

    st.username[0] = '\0';

    const char *p = strchr(out, '\'');
    if (p) {
        p++; /* skip opening quote */
        const char *q = strchr(p, '\'');
        if (q && (size_t)(q - p) < sizeof(st.username)) {
            size_t len = (size_t)(q - p);
            memcpy(st.username, p, len);
            st.username[len] = '\0';
        }
    }

    if (!st.username[0]) {
        return false;
    }

    return true;
}
