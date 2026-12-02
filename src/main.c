/* This file is the main entry point for the assembler program. */
#include <stdio.h>
#include "assembler.h"
#include "errors.h"
#include "global.h"

/*
 * The main function of the assembler. It checks the command line arguments and then
 * calls the main processing function for each input file that is provided.
 * @param argc The number of command line arguments.
 * @param argv An array of strings containing the command line arguments.
 * @return Returns True on successful completion.
 */

int main(int argc, char *argv[])
{
    int i;

    /* The program needs at least one filename to work on. */
    if (argc < 2)
    {
        fprintf(stderr, ERR_USAGE, argv[0]);
        return FALSE;
    }

    /* Process each file given in the command line arguments. */
    for (i = 1; i < argc; ++i)
    {
        printf("\n");
        printf(DECORATION_LINE);
        printf(MSG_PROCESSING_FILE, argv[i]);
        printf(DECORATION_LINE);
        process_file(argv[i]);
    }

    return TRUE;
}
