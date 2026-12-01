/* ************************************************************************** */
/*
    @file
        parser.h

    @date
        December, 2026

    @author
        Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)

    @license
        MIT
*/
/* ************************************************************************** */

#ifndef PARSER_H
#define PARSER_H

#include "types.h"

// -----------------------------------------------------------------------------
// Parsing helpers
// -----------------------------------------------------------------------------

/**
 * @brief Parse the output of `ollama list` into a local LsModel array.
 *
 * @param[in] out The raw text output from `ollama list`.
 * @param[out] dest Destination LsModel array.
 * @param[out] cnt Number of models parsed (set by the function).
 */
void parse_ls_into(const char *out, LsModel *dest, int *cnt);

/**
 * @brief Parse the output of `ollama ps` into a local PsModel array.
 *
 * @param[in] out The raw text output from `ollama ps`.
 * @param[out] dest Destination PsModel array.
 * @param[out] cnt Number of running models parsed (set by the function).
 */
void parse_ps_into(const char *out, PsModel *dest, int *cnt);

/**
 * @brief Compute optimal column widths from local arrays.
 *
 * @param[in]  ls_models    Array of installed models.
 * @param[in]  ls_model_cnt Number of installed models.
 * @param[in]  ps_models    Array of running models.
 * @param[in]  ps_model_cnt Number of running models.
 * @param[out] col_name     Installed tab: width for model name.
 * @param[out] col_id       Installed tab: width for ID.
 * @param[out] col_size     Installed tab: width for size.
 * @param[out] col_date     Installed tab: width for date.
 * @param[out] rcol_name    Running tab: width for model name.
 * @param[out] rcol_id      Running tab: width for ID.
 * @param[out] rcol_size    Running tab: width for size.
 * @param[out] rcol_proc    Running tab: width for processor.
 * @param[out] rcol_ctx     Running tab: width for context.
 * @param[out] rcol_runner  Running tab: width for runner.
 * @param[out] rcol_exp     Running tab: width for expires.
 */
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
                         int           *rcol_exp);

#endif /* PARSER_H */
