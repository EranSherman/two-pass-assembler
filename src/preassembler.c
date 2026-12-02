/* This file contains the logic for the pre assembler stage.*/

#include "preassembler.h"
#include "parser.h"
#include "global.h"
#include "errors.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>


static Macro *macros = NULL;
static int num_macros = 0;
static int macros_capacity = 0;

void free_macros()
{
    int i, j;
    if (!macros)
    {
        return; /* Nothing to free if the array was never used. */
    }

    /* We need to free the memory for each line within each macro first. */
    for (i = 0; i < num_macros; i++)
    {
        for (j = 0; j < macros[i].num_lines; j++)
        {
            free(macros[i].lines[j]);
        }
        /* Then we can free the array of lines for that macro. */
        free(macros[i].lines);
    }
    /* we free the main array that held all the macro structs. */
    free(macros);
    macros = NULL;
    num_macros = 0;
    macros_capacity = 0;
}

/* Before processing a new file, we need a fresh start for our macro storage. */
void init_macro_array()
{
    /* If we're processing a second or third file we need to clear out the old data first. */
    if (macros != NULL)
    {
        free_macros();
    }
    macros_capacity = INITIAL_MACRO_CAPACITY;
    macros = (Macro *)malloc(macros_capacity * sizeof(Macro));
    if (macros == NULL)
    {
        fprintf(stderr, ERR_MALLOC_FAILED);
        exit(EXIT_FAILURE);
    }
    num_macros = 0;
}

/* This allows our macro storage to grow as needed, so we're not limited by a fixed size. */
void resize_macro_array()
{
    macros_capacity *= 2;
    macros = (Macro *)realloc(macros, macros_capacity * sizeof(Macro));
    if (macros == NULL)
    {
        fprintf(stderr, ERR_REALLOC_FAILED);
        exit(EXIT_FAILURE);
    }
}

/* Just like the main array, each macro's internal line storage can also grow dynamically. */
void resize_macro_lines(Macro *macro)
{
    macro->capacity *= 2;
    macro->lines = (char **)realloc(macro->lines, macro->capacity * sizeof(char *));
    if (macro->lines == NULL)
    {
        fprintf(stderr, ERR_REALLOC_FAILED);
        exit(EXIT_FAILURE);
    }
}

/* While defining a macro, each line of its content is added one by one to its storage. */
void add_macro_line(Macro *macro, const char *line)
{
    /* If the macro's line storage is full, we make it bigger before adding the new line. */
    if (macro->num_lines >= macro->capacity)
    {
        resize_macro_lines(macro);
    }
    /* We allocate new memory for the line itself to make a safe copy. */
    macro->lines[macro->num_lines] = (char *)malloc(strlen(line) + 1);
    if (macro->lines[macro->num_lines] == NULL)
    {
        fprintf(stderr, ERR_MALLOC_FAILED);
        exit(EXIT_FAILURE);
    }
    strcpy(macro->lines[macro->num_lines], line);
    macro->num_lines++;
}

Macro *find_macro(const char *name)
{
    int i;
    for (i = 0; i < num_macros; i++)
    {
        if (strcmp(macros[i].name, name) == 0)
        {
            return &macros[i];
        }
    }
    return NULL; /* If we get here no macro with that name was found. */
}

bool run_preassembler(const char *src, const char *dst)
{
    FILE *src_file, *dst_file;
    char original_line[MAX_LINE_LEN + 2]; /* A buffer to hold the raw line from the file. */
    char line[MAX_LINE_LEN + 2];          /* A clean, mutable copy of the line to work with. */
    char first[MAX_LABEL_LEN];            /* A buffer for the first token on the line. */
    char *rest;
    char mname[MAX_LABEL_LEN];
    int line_num = 0;
    int i;
    /* This pointer tracks which macro we are currently defining. If it's NULL,
       we are not in "macro definition mode". */
    Macro *current_macro_def = NULL;
    Macro *called_macro = NULL;
    int errors_found = 0;

    init_macro_array();

    src_file = fopen(src, "r");
    if (!src_file)
    {
        fprintf(stderr, ERR_CANNOT_OPEN_FILE, src);
        return FALSE;
    }

    dst_file = fopen(dst, "w");
    if (!dst_file)
    {
        fprintf(stderr, ERR_CANNOT_CREATE_FILE, dst);
        fclose(src_file);
        return FALSE;
    }

    /* We read the source file one line at a time until we reach the end. */
    while (fgets(original_line, sizeof(original_line), src_file) != NULL)
    {
        line_num++;
        /* We prepare a clean copy of the line for parsing. */
        strncpy(line, original_line, sizeof(line) - 1);
        line[sizeof(line) - 1] = '\0';
        line[strcspn(line, "\n")] = 0; /* Remove trailing newline character. */

        parse_line(line, NULL, first, &rest);

        /* This is the main state check: are we currently inside a macro definition? */
        if (current_macro_def)
        {
            /* If we find 'mcroend', it's the signal to exit "macro definition mode". */
            if (strcmp(first, "mcroend") == 0)
            {
                current_macro_def = NULL;
            }
            else
            {
                /* Otherwise, we are still inside the macro, so we add the current line to its content. */
                add_macro_line(current_macro_def, original_line);
            }
        }
        else
        {
            /* If we're not defining a macro, we check if a new one is starting. */
            if (strcmp(first, "mcro") == 0)
            {
                /* We perform several checks to make sure the macro definition is valid. */
                if (!rest || sscanf(rest, "%s", mname) != 1)
                {
                    fprintf(stderr, ERR_INVALID_MACRO_NAME, line_num, MACRO_DEFAULT_MISSING_NAME);
                    errors_found++;
                }
                else if (!is_valid_label(mname))
                {
                    fprintf(stderr, ERR_INVALID_MACRO_NAME, line_num, mname);
                    errors_found++;
                }
                else if (find_macro(mname) != NULL)
                {
                    fprintf(stderr, ERR_DUPLICATE_MACRO_NAME, line_num, mname);
                    errors_found++;
                }
                else
                {
                    /* If everything is valid, we create the new macro and enter "macro definition mode". */
                    if (num_macros >= macros_capacity)
                    {
                        resize_macro_array();
                    }
                    macros[num_macros].lines = (char **)malloc(INITIAL_LINES_CAPACITY * sizeof(char *));
                    if (macros[num_macros].lines == NULL)
                    {
                        fprintf(stderr, ERR_MALLOC_FAILED);
                        exit(EXIT_FAILURE);
                    }
                    strncpy(macros[num_macros].name, mname, MAX_LABEL_LEN - 1);
                    macros[num_macros].name[MAX_LABEL_LEN - 1] = '\0';
                    macros[num_macros].num_lines = 0;
                    macros[num_macros].capacity = INITIAL_LINES_CAPACITY;
                    macros[num_macros].start_line = line_num;
                    current_macro_def = &macros[num_macros];
                    num_macros++;
                }
            }
            else
            {
                /* If it's not a macro definition, it must be a regular line of code or a macro call. */
                called_macro = find_macro(first);
                if (called_macro)
                {
                    /* If we found a matching macro, we expand it by writing its stored lines to the output file. */
                    for (i = 0; i < called_macro->num_lines; i++)
                    {
                        fprintf(dst_file, "%s", called_macro->lines[i]);
                    }
                }
                else
                {
                    /* If it's not a known macro, it's just a regular line, so we copy it as-is. */
                    fprintf(dst_file, "%s", original_line);
                }
            }
        }
    }

    /* A final check after reading the whole file to make sure a 'mcro' wasn't left unclosed. */
    if (current_macro_def)
    {
        fprintf(stderr, ERR_UNCLOSED_MACRO, current_macro_def->start_line);
        errors_found++;
    }

    fclose(src_file);
    fclose(dst_file);

    /* If we found any errors during the process, we must delete the incomplete .am file
       to prevent the next stage of the assembler from using a corrupted file. */
    if (errors_found > 0)
    {
        remove(dst);
        return FALSE;
    }

    return TRUE;
}
