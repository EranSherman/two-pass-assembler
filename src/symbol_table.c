/* This file implements all the functions needed to manage the assembler's symbol table. */
#include "symbol_table.h"
#include "errors.h"
#include <string.h>
#include <stdio.h>

static Symbol symbol_table[MAX_SYMBOLS];
static size_t symbol_count = SYMBOL_TABLE_EMPTY;


bool st_add(const char *l, size_t a, SymAttr at, int *e, int ln)
{
    int i;
    /* we check if there's any room left in our fixed size table. */
    if (symbol_count >= MAX_SYMBOLS)
    {
        fprintf(stderr, ERR_SYMBOL_TABLE_OVERFLOW, ln);
        (*e)++;
        return FALSE;
    }

    /* Before adding a new symbol we must make sure one with the same name doesn't already exist. */
    for (i = 0; i < (int)symbol_count; ++i)
    {
        if (strcmp(symbol_table[i].name, l) == 0)
        {
            fprintf(stderr, ERR_DUPLICATE_SYMBOL, ln, l);
            (*e)++;
            return FALSE;
        }
    }

    /* If all checks pass, we add the new symbol to the next available spot in the array. */
    strncpy(symbol_table[symbol_count].name, l, MAX_LABEL_LEN - 1);
    symbol_table[symbol_count].name[MAX_LABEL_LEN - 1] = '\0'; /* We ensure the string is null-terminated. */
    symbol_table[symbol_count].address = a;
    symbol_table[symbol_count].attr = at; /* This can be code, data, or external. */
    symbol_table[symbol_count].is_entry = FALSE; /* A symbol is not an entry point by default. */
    symbol_count++; /* We increment the counter for the total number of symbols. */

    return TRUE;
}

int st_lookup(const char *l)
{
    size_t i;
    /* This function performs a simple linear search through the table. */
    for (i = 0; i < symbol_count; i++)
    {
        if (strcmp(symbol_table[i].name, l) == 0)
        {
            /* If we find a match, we return its index in the array. */
            return (int)i;
        }
    }
    /* If the loop finishes without finding a match, the symbol is not in the table. */
    return SYMBOL_NOT_FOUND;
}

void st_mark_entry(const char *l, int *e, int ln)
{
    /* This function is called during the second pass when we find an ".entry" directive. */
    int i = st_lookup(l);
    if (i == SYMBOL_NOT_FOUND)
    {
        /* It's an error to declare an entry point for a label that was never defined. */
        fprintf(stderr, ERR_ENTRY_FOR_UNDEFINED_SYMBOL, ln, l);
        (*e)++;
    }
    else if (symbol_table[i].attr == SYM_EXTERN)
    {
        /* An external symbol is defined in another file, so it can't be an entry point for this one. */
        fprintf(stderr, ERR_ENTRY_FOR_EXTERN_SYMBOL, ln, l);
        (*e)++;
    }
    else
    {
        /* If the symbol exists and is valid, we just flip its 'is_entry' flag to true. */
        symbol_table[i].is_entry = TRUE;
    }
}

void st_shift_data(size_t icf)
{
    size_t i;
    /* data symbols are given addresses starting from 0. Once we know the
       final size of the code (icf), we must update the addresses of all data symbols
       to place them in memory after the code segment. */
    for (i = 0; i < symbol_count; i++)
    {
        if (symbol_table[i].attr == SYM_DATA)
        {
            symbol_table[i].address += icf;
        }
    }
}

void st_clear(void)
{
    /* To process multiple files, we need to clear the table between each one. Since the table
       is a static array, we don't need to free any memory; we just reset the counter to zero. */
    symbol_count = SYMBOL_TABLE_EMPTY;
}

size_t st_count(void)
{
    return symbol_count;
}

const Symbol *st_get(int index)
{
    /* This function provides safe access to a symbol at a specific index. */
    /* We must check if the requested index is within the valid range of the array. */
    if (index < 0 || (size_t)index >= symbol_count)
    {
        return NULL;
    }
    return &symbol_table[index];
}
