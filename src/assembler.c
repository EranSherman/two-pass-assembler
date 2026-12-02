/* This file organizes the entire assembly process for one source file, acting as the main coordinator for all stages. */
#include "assembler.h"
#include <stdio.h>
#include <string.h>
#include "global.h"
#include "errors.h"
#include "preassembler.h"
#include "first_pass.h"
#include "second_pass.h"
#include "symbol_table.h"

/* track the state for the single file currently being processed. */
extern long code_count, data_count;
extern int g_external_count;


void process_file(const char *base_name)
{
    char src_file[MAX_FILENAME_LEN];
    char am_file[MAX_FILENAME_LEN];
    int errs1 = 0; /* A counter for errors found in the first pass. */
    int errs2 = 0; /* A counter for errors found in the second pass. */
    long final_ic_len; /* Stores the final length of the instructions counter. */
    long final_dc_len; /* Stores the final length of the data counter. */

    /* This flag is used to stop the process if a critical error occurs in any stage. */
    int has_errors = FALSE;

    /* Since this function is called for each file, we must reset all global variables.
       This prevents data from a previous file from affecting the current assembly process. */
    st_clear();
    free_macros();
    g_external_count = 0;
    code_count = 0;
    data_count = 0;

    sprintf(src_file, "%s.as", base_name);
    sprintf(am_file, "%s.am", base_name);

    /* Stage 1: Pre Assembler */
    printf(MSG_PREASSEMBLER_START, src_file);
    if (!run_preassembler(src_file, am_file))
    {
        fprintf(stderr, MSG_PREASSEMBLER_FAIL, src_file);
        has_errors = TRUE; /* If the pre assembler fails we can't proceed. */
    }
    else
    {
        printf(MSG_PREASSEMBLER_SUCCESS, src_file, am_file);
    }

    /* Stage 2: First Pass */
    if (!has_errors)
    {
        printf(MSG_FIRST_PASS_START, am_file);
        if (run_first_pass(am_file, &errs1) == FALSE)
        {
            fprintf(stderr, MSG_FIRST_PASS_FAIL, errs1);
            has_errors = TRUE; /* If syntax errors are found we stop before the second pass. */
        }
        else
        {
            printf(MSG_FIRST_PASS_SUCCESS);
        }
    }

    /* After the first pass, the instruction and data counters have their final values.
       We save these lengths because the symbol table addresses have been adjusted and the second pass
       needs these final counts to generate the output files correctly. */
    final_ic_len = code_count;
    final_dc_len = data_count;

    /* Stage 3: Second Pass */
    if (!has_errors)
    {
        printf(MSG_SECOND_PASS_START, am_file);
        if (run_second_pass(am_file, base_name, final_ic_len, final_dc_len, &errs2) == FALSE)
        {
            fprintf(stderr, MSG_SECOND_PASS_FAIL, errs2);
            has_errors = TRUE; /* Errors here mean the output files will not be created. */
        }
        else
        {
            printf(MSG_SECOND_PASS_SUCCESS);
        }
    }

    free_macros();

    /* Finally we print a status message to the user.
       The output files are only valid if no errors were found in any stage. */
    if (has_errors)
    {
        printf(MSG_ASSEMBLY_FAIL, src_file);
    }
    else
    {
        printf(MSG_ASSEMBLY_SUCCESS, src_file);
    }
}
