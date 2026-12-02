/* ************************************************************************** */
/*
    @file
        parser.c

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#include "parser.h"

#include <stdio.h>  // snprintf
#include <string.h> // strcmp, strlen, strtok

#include "strutil.h"

// -----------------------------------------------------------------------------
// `ollama list` parsing
// -----------------------------------------------------------------------------

void parse_ls_into(const char *out, LsModel *dest, int *cnt) {
    char work[MAX_CMD_OUT];
    snprintf(work, sizeof(work), "%s", out);

    char *line = strtok(work, "\n\r");
    int   ln   = 0;
    int   c    = 0;

    while (line && c < MAX_MODELS) {
        if (ln++ == 0) {
            line = strtok(NULL, "\n\r");
            continue; // Skip header row
        }
        if (line[0] == '\0') {
            line = strtok(NULL, "\n\r");
            continue;
        }

        char *tok[20];
        int   n = 0;
        char *save;
        char *p = strtok_r(line, " \t\r", &save);
        while (p && n < 20) {
            tok[n++] = p;
            p        = strtok_r(NULL, " \t\r", &save);
        }

        /* Ollama list v0.31.1
        Cloud models layout:
            [0]NAME [1]ID [2]"-" [3]MODIFIED_DATE_FIRST_TOKEN ...

        Two-token sizes:
            [0]NAME [1]ID [2]SIZE_VAL [3]SIZE_UNIT [4+]MODIFIED_DATE

        Single-token sizes:
            [0]NAME [1]ID [2]SIZE [3+]MODIFIED_DATE
        */
        if (n < 4) {
            line = strtok(NULL, "\n\r");
            continue;
        }

        // 1. NAME
        snprintf(dest[c].name, MAX_NAME_LEN, "%s", tok[0]);

        // 2. ID
        snprintf(dest[c].id, MAX_ID_LEN, "%s", tok[1]);

        // 3. SIZE - Handle cloud models, two-token sizes, and single-token sizes
        int start_index = 3;
        if (strcmp(tok[2], "-") == 0) {
            // Cloud model case: SIZE is just "-"
            snprintf(dest[c].size, MAX_SIZE_LEN, "%s", tok[2]);
        } else if (n >= 5 && is_size_unit(tok[3])) {
            // Regular model case: SIZE is "VALUE UNIT" (e.g., "4.5 GB")
            snprintf(dest[c].size, MAX_SIZE_LEN, "%s %s", tok[2], tok[3]);
            start_index = 4;
        } else {
            // Single-token size (e.g., "4.5GB") or unknown format
            snprintf(dest[c].size, MAX_SIZE_LEN, "%s", tok[2]);
        }

        // 4. MODIFIED DATE (remaining tokens)
        char date_buf[MAX_DATE_LEN] = "";

        int off = 0;
        for (int i = start_index; i < n && off < MAX_DATE_LEN - 1; i++) {
            if (i > start_index) {
                off += snprintf(date_buf + off, MAX_DATE_LEN - off, " ");
            }
            off += snprintf(date_buf + off, MAX_DATE_LEN - off, "%s", tok[i]);
        }
        snprintf(dest[c].date, MAX_DATE_LEN, "%s", date_buf);

        c++;
        line = strtok(NULL, "\n\r");
    }
    *cnt = c;
}

// -----------------------------------------------------------------------------
// `ollama ps` parsing
// -----------------------------------------------------------------------------

void parse_ps_into(const char *out, PsModel *dest, int *cnt) {
    char work[MAX_CMD_OUT];
    snprintf(work, sizeof(work), "%s", out);

    char *line       = strtok(work, "\n\r");
    int   ln         = 0;
    int   c          = 0;
    int   has_runner = 0;

    while (line && c < MAX_MODELS) {
        if (ln == 0) {
            if (str_casestr(line, "RUNNER") != NULL) {
                has_runner = 1;
            }
            line = strtok(NULL, "\n\r");
            ln   = 1;
            continue;
        }

        if (line[0] == '\0') {
            line = strtok(NULL, "\n\r");
            ln++;
            continue;
        }

        if (ln == 1 && !has_runner && str_casestr(line, "RUNNER") != NULL) {
            has_runner = 1;
        }

        char *tok[30];
        int   n = 0;
        char *save;
        char *p = strtok_r(line, " \t\r", &save);

        while (p && n < 30) {
            tok[n++] = p;
            p        = strtok_r(NULL, " \t\r", &save);
        }

        /* Ollama ps layout (newer versions include RUNNER):
           [0]NAME [1]ID
           SIZE may be one or two tokens
           PROCESSOR is two tokens (e.g. "5%/95% CPU/GPU")
           CONTEXT is one token
           RUNNER is one token (only when has_runner)
           EXPIRES/UNTIL is all remaining tokens
        */
        if (n < (has_runner ? 7 : 6)) {
            line = strtok(NULL, "\n\r");
            ln++;
            continue;
        }

        // 1. NAME
        snprintf(dest[c].name, MAX_NAME_LEN, "%s", tok[0]);

        // 2. ID
        snprintf(dest[c].id, MAX_ID_LEN, "%s", tok[1]);

        // 3. SIZE - robust against one- or two-token sizes
        int idx = 2;
        if (idx + 1 < n && is_size_unit(tok[idx + 1])) {
            snprintf(dest[c].size, MAX_SIZE_LEN, "%s %s", tok[idx], tok[idx + 1]);
            idx += 2;
        } else {
            snprintf(dest[c].size, MAX_SIZE_LEN, "%s", tok[idx]);
            idx += 1;
        }

        // 4. PROCESSOR (two tokens)
        if (idx + 1 >= n) {
            line = strtok(NULL, "\n\r");
            ln++;
            continue;
        }
        snprintf(dest[c].proc, MAX_PROC_LEN, "%s %s", tok[idx], tok[idx + 1]);
        idx += 2;

        // 5. CONTEXT
        if (idx >= n) {
            line = strtok(NULL, "\n\r");
            ln++;
            continue;
        }
        snprintf(dest[c].context, MAX_CONTEXT_LEN, "%s", tok[idx]);
        idx++;

        // 6. RUNNER (newer output only)
        dest[c].runner[0] = '\0';
        if (has_runner) {
            if (idx >= n) {
                line = strtok(NULL, "\n\r");
                ln++;
                continue;
            }
            snprintf(dest[c].runner, MAX_RUNNER_LEN, "%s", tok[idx]);
            idx++;
        }

        // 7. EXPIRES / UNTIL (all remaining tokens)
        char exp_buf[MAX_DATE_LEN] = "";

        int off = 0;
        for (int i = idx; i < n && off < MAX_DATE_LEN - 1; i++) {
            if (i > idx) {
                off += snprintf(exp_buf + off, MAX_DATE_LEN - off, " ");
            }
            off += snprintf(exp_buf + off, MAX_DATE_LEN - off, "%s", tok[i]);
        }
        snprintf(dest[c].expires, MAX_DATE_LEN, "%s", exp_buf);

        c++;
        line = strtok(NULL, "\n\r");
        ln++;
    }
    *cnt = c;
}

// -----------------------------------------------------------------------------
// Dynamic column width calculation
// -----------------------------------------------------------------------------

void compute_widths_from(const LsModel *ls_models,
                         int            ls_model_cnt,
                         const PsModel *ps_models,
                         int            ps_model_cnt,
                         int           *col_name,
                         int           *col_id,
                         int           *col_size,
                         int           *col_date,
                         int           *rcol_name,
                         int           *rcol_id,
                         int           *rcol_size,
                         int           *rcol_proc,
                         int           *rcol_ctx,
                         int           *rcol_runner,
                         int           *rcol_exp) {
    // clang-format off
    int w_name = strlen("MODEL NAME");
    int w_id   = strlen("ID"        );
    int w_size = strlen("SIZE"      );
    int w_date = strlen("MODIFIED"  );

    for (int i = 0, l; i < ls_model_cnt; i++) {
        l = strlen(ls_models[i].name); if (l > w_name) { w_name = l; }
        l = strlen(ls_models[i].id  ); if (l > w_id  ) { w_id   = l; }
        l = strlen(ls_models[i].size); if (l > w_size) { w_size = l; }
        l = strlen(ls_models[i].date); if (l > w_date) { w_date = l; }
    }
    w_name += 2; /* for the "* " prefix on running models */

    if (w_name > MAX_COL_WIDTH) { w_name = MAX_COL_WIDTH; }
    if (w_id   > MAX_COL_WIDTH) { w_id   = MAX_COL_WIDTH; }
    if (w_size > MAX_COL_WIDTH) { w_size = MAX_COL_WIDTH; }
    if (w_date > MAX_COL_WIDTH) { w_date = MAX_COL_WIDTH; }

    *col_name = w_name + MIN_COL_PAD;
    *col_id   = w_id   + MIN_COL_PAD;
    *col_size = w_size + MIN_COL_PAD;
    *col_date = w_date + MIN_COL_PAD;

    /* Running tab columns */
    w_name     = strlen("MODEL NAME");
    w_id       = strlen("ID"        );
    w_size     = strlen("SIZE"      );
    int w_proc = strlen("PROCESSOR" );
    int w_ctx  = strlen("CONTEXT"   );
    int w_run  = strlen("RUNNER"    );
    int w_exp  = strlen("EXPIRES"   );

    for (int i = 0, l; i < ps_model_cnt; i++) {
        l = strlen(ps_models[i].name   ); if (l > w_name) { w_name = l; }
        l = strlen(ps_models[i].id     ); if (l > w_id  ) { w_id   = l; }
        l = strlen(ps_models[i].size   ); if (l > w_size) { w_size = l; }
        l = strlen(ps_models[i].proc   ); if (l > w_proc) { w_proc = l; }
        l = strlen(ps_models[i].context); if (l > w_ctx ) { w_ctx  = l; }
        l = strlen(ps_models[i].runner ); if (l > w_run ) { w_run  = l; }
        l = strlen(ps_models[i].expires); if (l > w_exp ) { w_exp  = l; }
    }

    if (w_name > MAX_COL_WIDTH) { w_name = MAX_COL_WIDTH; }
    if (w_id   > MAX_COL_WIDTH) { w_id   = MAX_COL_WIDTH; }
    if (w_size > MAX_COL_WIDTH) { w_size = MAX_COL_WIDTH; }
    if (w_proc > MAX_COL_WIDTH) { w_proc = MAX_COL_WIDTH; }
    if (w_ctx  > MAX_COL_WIDTH) { w_ctx  = MAX_COL_WIDTH; }
    if (w_run  > MAX_COL_WIDTH) { w_run  = MAX_COL_WIDTH; }
    if (w_exp  > MAX_COL_WIDTH) { w_exp  = MAX_COL_WIDTH; }

    *rcol_name = w_name + MIN_COL_PAD;
    *rcol_id   = w_id   + MIN_COL_PAD;
    *rcol_size = w_size + MIN_COL_PAD;
    *rcol_proc = w_proc + MIN_COL_PAD;
    *rcol_ctx  = w_ctx  + MIN_COL_PAD;
    *rcol_runner = w_run + MIN_COL_PAD;
    *rcol_exp  = w_exp  + MIN_COL_PAD;
    // clang-format on
}
