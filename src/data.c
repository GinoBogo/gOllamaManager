/* ************************************************************************** */
/*
    @file
        data.c

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#include "data.h"

#include <pthread.h> // pthread_t, pthread_create, pthread_join, pthread_mutex_lock/unlock
#include <stddef.h>  // NULL
#include <stdio.h>   // snprintf
#include <string.h>  // memcpy

#include "app_state.h"
#include "parser.h"
#include "shell.h"

// -----------------------------------------------------------------------------
// Thread entry points
// -----------------------------------------------------------------------------

void *ls_thread(void *arg) {
    run_cmd("ollama list 2>/dev/null", (char *)arg, MAX_CMD_OUT);
    return NULL;
}

void *ps_thread(void *arg) {
    run_cmd("ollama ps 2>/dev/null", (char *)arg, MAX_CMD_OUT);
    return NULL;
}

// -----------------------------------------------------------------------------
// Data update
// -----------------------------------------------------------------------------

void update_data(void) {
    /* Serialize updates: a background refresh and a synchronous one must not
     * run at the same time (both spawn ls/ps workers and mutate shared state). */
    pthread_mutex_lock(&st.mutex);
    if (st.updating) {
        pthread_mutex_unlock(&st.mutex);
        return;
    }
    st.updating = 1;
    pthread_mutex_unlock(&st.mutex);

    LsModel local_ls_models[MAX_MODELS];
    PsModel local_ps_models[MAX_MODELS];
    int     local_ls_model_cnt = 0;
    int     local_ps_model_cnt = 0;
    int     local_col_name;
    int     local_col_id;
    int     local_col_size;
    int     local_col_date;
    int     local_rcol_name;
    int     local_rcol_id;
    int     local_rcol_size;
    int     local_rcol_proc;
    int     local_rcol_ctx;
    int     local_rcol_runner;
    int     local_rcol_exp;

    char ls_out[MAX_CMD_OUT];
    char ps_out[MAX_CMD_OUT];

    pthread_t t1, t2;
    int       t1_started = (pthread_create(&t1, NULL, ls_thread, ls_out) == 0);
    int       t2_started = (pthread_create(&t2, NULL, ps_thread, ps_out) == 0);

    /* Join whichever workers actually started (never join a failed handle) */
    if (t1_started) {
        pthread_join(t1, NULL);
    }
    if (t2_started) {
        pthread_join(t2, NULL);
    }

    if (!t1_started || !t2_started) {
        pthread_mutex_lock(&st.mutex);
        st.updating = 0;
        snprintf(st.logmsg, sizeof(st.logmsg), "Update failed: could not start worker thread");
        st.need_update = 1;
        pthread_mutex_unlock(&st.mutex);
        return;
    }

    parse_ls_into(ls_out, local_ls_models, &local_ls_model_cnt);

    parse_ps_into(ps_out, local_ps_models, &local_ps_model_cnt);

    compute_widths_from(local_ls_models,
                        local_ls_model_cnt,
                        local_ps_models,
                        local_ps_model_cnt,
                        &local_col_name,
                        &local_col_id,
                        &local_col_size,
                        &local_col_date,
                        &local_rcol_name,
                        &local_rcol_id,
                        &local_rcol_size,
                        &local_rcol_proc,
                        &local_rcol_ctx,
                        &local_rcol_runner,
                        &local_rcol_exp);

    pthread_mutex_lock(&st.mutex);

    memcpy(st.ls_models, local_ls_models, sizeof(LsModel) * local_ls_model_cnt);
    memcpy(st.ps_models, local_ps_models, sizeof(PsModel) * local_ps_model_cnt);

    st.ls_model_cnt = local_ls_model_cnt;
    st.ps_model_cnt = local_ps_model_cnt;
    st.col_name     = local_col_name;
    st.col_id       = local_col_id;
    st.col_size     = local_col_size;
    st.col_date     = local_col_date;
    st.rcol_name    = local_rcol_name;
    st.rcol_id      = local_rcol_id;
    st.rcol_size    = local_rcol_size;
    st.rcol_proc    = local_rcol_proc;
    st.rcol_ctx     = local_rcol_ctx;
    st.rcol_runner  = local_rcol_runner;
    st.rcol_exp     = local_rcol_exp;
    st.need_update  = 1; /* signal main loop to redraw */
    st.updating     = 0; /* update thread finished */

    /* Defensive: clamp scroll offsets after data changes */
    if (st.ls_scroll_offset >= st.ls_model_cnt) {
        st.ls_scroll_offset = (st.ls_model_cnt > 0) ? st.ls_model_cnt - 1 : 0;
    }
    if (st.ps_scroll_offset >= st.ps_model_cnt) {
        st.ps_scroll_offset = (st.ps_model_cnt > 0) ? st.ps_model_cnt - 1 : 0;
    }

    pthread_mutex_unlock(&st.mutex);
}

// -----------------------------------------------------------------------------
// Background update thread
// -----------------------------------------------------------------------------

void *update_thread(void *arg) {
    (void)arg;     /* unused */
    update_data(); /* this sets st.need_update and clears st.updating */
    return NULL;
}
