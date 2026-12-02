/* ************************************************************************** */
/*
    @file
        types.h

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#ifndef TYPES_H
#define TYPES_H

#include <pthread.h> // pthread_mutex_t

#include "config.h"

// -----------------------------------------------------------------------------
// Data Structures
// -----------------------------------------------------------------------------

/**
 * @brief Represents an installed model.
 */
typedef struct {
    char name[MAX_NAME_LEN]; /**< Model name */
    char id[MAX_ID_LEN];     /**< Model identifier (hash) */
    char size[MAX_SIZE_LEN]; /**< Human-readable size */
    char date[MAX_DATE_LEN]; /**< Last modified date */
} LsModel;

/**
 * @brief Represents a running model instance.
 */
typedef struct {
    char name[MAX_NAME_LEN];       /**< Model name */
    char id[MAX_ID_LEN];           /**< Model identifier */
    char size[MAX_SIZE_LEN];       /**< Size of the model */
    char proc[MAX_PROC_LEN];       /**< Processor usage (percentage + CPU/GPU) */
    char context[MAX_CONTEXT_LEN]; /**< Context window size */
    char runner[MAX_RUNNER_LEN];   /**< Runner engine */
    char expires[MAX_DATE_LEN];    /**< Expiration time */
} PsModel;

/**
 * @brief Global application state.
 */
typedef struct {
    LsModel         ls_models[MAX_MODELS];           /**< Array of installed models */
    PsModel         ps_models[MAX_MODELS];           /**< Array of running models */
    char            filter[MAX_NAME_LEN];            /**< Search filter string */
    int             sel_ls_model;                    /**< Selected index in installed list */
    int             sel_ps_model;                    /**< Selected index in running list */
    int             ls_model_cnt;                    /**< Number of installed models */
    int             ps_model_cnt;                    /**< Number of running models */
    int             tab;                             /**< 0 = installed, 1 = running */
    int             pulling;                         /**< Non-zero if a pull operation is in progress */
    char            status[MAX_LOG_LEN];             /**< Status message displayed in header */
    char            logmsg[MAX_LOG_LEN];             /**< Log message displayed at bottom */
    int             need_update;                     /**< Set to 1 to request a UI update (protected by mutex) */
    int             updating;                        /**< Non-zero if an update thread is running (protected by mutex) */
    pthread_t       update_tid;                      /**< Handle of the latest background update thread */
    int             update_tid_valid;                /**< Non-zero if update_tid must be joined */
    int             quit;                            /**< Non-zero to leave the main loop */
    int             show_dialog;                     /**< Pull dialog active flag */
    int             show_info;                       /**< Info dialog active flag */
    int             show_search;                     /**< Search dialog active flag */
    int             confirm_active;                  /**< Confirmation dialog active flag */
    int             confirm_choice;                  /**< 0 = Cancel, 1 = OK */
    char            confirm_msg[256];                /**< Message to show in confirmation dialog */
    char            confirm_target[MAX_NAME_LEN];    /**< Model name for delete/stop */
    int             confirm_is_delete;               /**< 1 = delete, 0 = stop */
    char            dialog_input[MAX_NAME_LEN];      /**< Input buffer for dialogs */
    int             dialog_cursor;                   /**< Current cursor position in dialog_input */
    int             dialog_scroll;                   /**< Characters scrolled in input field */
    int             dialog_insert;                   /**< 1 = insert mode, 0 = overwrite mode */
    char            info_out[8192];                  /**< Output buffer for `ollama show` */
    char            username[MAX_NAME_LEN];          /**< Signed-in Ollama username (from `ollama login`) */
    char            ollama_version[MAX_VERSION_LEN]; /**< Captured Ollama version string */
    pthread_mutex_t mutex;                           /**< Mutex for thread-safe data access */

    /* Dynamic column widths for installed tab */
    int col_name, col_id, col_size, col_date;
    /* Dynamic column widths for running tab */
    int rcol_name, rcol_id, rcol_size, rcol_proc, rcol_ctx, rcol_runner, rcol_exp;

    /* Scroll offsets for long lists */
    int ls_scroll_offset; /**< Scroll offset for installed list */
    int ps_scroll_offset; /**< Scroll offset for running list */
} AppState;

#endif /* TYPES_H */
