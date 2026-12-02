/*
 * This file contains a collection of utility functions designed for parsing and manipulating
 * the strings from an assembly source file.
*/
#include "parser.h"
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

char *skip_ws(char *p)
{

    while (*p && isspace((unsigned char)*p))
    {
        ++p;
    }
    /* The loop stops when a non whitespace character or the end of the string is found.
       We return the pointer at its new position. */
    return p;
}


char *trim_space(char *str)
{
    char *end;

    /* If the input string is a null pointer, there's nothing to do. */
    if (!str)
    {
        return NULL;
    }

    /* To trim leading space, we simply need to move the start pointer of the string forward
       until it points to the first non whitespace character. */
    while (isspace((unsigned char)*str))
    {
        str++;
    }

    /* If the string is empty (it was either empty to begin with or contained only spaces),
       we can return it as is currently. */
    if (*str == 0)
    {
        return str;
    }

    /* To trim trailing space, we first find the end of the string. The 'end' pointer
       is set to the very last character. */
    end = str + strlen(str) - 1;
    /* We then move this 'end' pointer backward as long as it points to a whitespace character. */
    while (end > str && isspace((unsigned char)*end))
    {
        end--;
    }

    /* we "cut off" the trailing whitespace by placing a null
       terminator right after the last non whitespace character. */
    *(end + 1) = '\0';

    return str;
}


bool is_blank_or_comment(const char *l)
{
    const char *p = l;
    /* First we skip any leading whitespace to get to the first meaningful character. */
    p = (char *)skip_ws((char *)p);

    /* After skipping whitespace if we are at the end of the string or if the
       first character is a semicolon then the line is considered ignorable. */
    if (*p == '\0' || *p == ';')
    {
        return TRUE;
    }

    return FALSE;
}


bool is_valid_label(const char *s)
{
    size_t i;
    /* A label must exist and must begin with an alphabetic character. */
    if (!s || !isalpha((unsigned char)s[0]))
    {
        return FALSE;
    }

    /* All characters after the first one must be either a letter or a number. */
    for (i = 1; s[i]; ++i)
    {
        if (!isalnum((unsigned char)s[i]))
        {
            return FALSE;
        }
    }

    /* The label's length must not exceed the maximum allowed length. */
    if (strlen(s) < MAX_LABEL_LEN)
    {
        return TRUE;
    }

    return FALSE;
}


int count_commas(const char *s)
{
    int c = 0; /* comma counter. */

    /* This variable acts as a toggle or a state flag. 0 means we are outside a quote,
       1 means we are inside one. */
    int in_quote = 0;

    for (; *s; ++s)
    {
        /* If we encounter a double quote we flip the state. */
        if (*s == '\"')
        {
            in_quote = !in_quote;
        }
        /* We only count a comma if we are currently NOT inside a double quote. */
        else if (*s == ',' && !in_quote)
        {
            ++c;
        }
    }
    return c;
}


bool parse_line(char *line, char *label, char *first, char **rest)
{
    char *current_pos, *cmt, *token_start, *label_end, *first_token_end;

    /* we clear the output buffers to ensure they don't contain old data. */
    if (label)
    {
        *label = '\0';
    }
    if (first)
    {
        *first = '\0';
    }
    if (rest)
    {
        *rest = NULL;
    }

    current_pos = line;

    /* we find the comment character and replace it with a null terminator. */
    cmt = strchr(current_pos, ';');
    if (cmt)
    {
        *cmt = '\0';
    }

    /* After removing the comment, we skip any whitespace. If the line is now empty, we're done. */
    current_pos = skip_ws(current_pos);
    if (*current_pos == '\0')
    {
        return TRUE;
    }

    token_start = current_pos;

    /* Next we check if the line starts with a label definition.
       A potential label must start with a letter. */
    if (label && isalpha((unsigned char)*current_pos))
    {
        label_end = current_pos;
        /* We find the end of the potential label name (which must be alphanumeric). */
        while (isalnum((unsigned char)*label_end))
        {
            label_end++;
        }
        /* If the character immediately after the name is a colon, we've found a valid label. */
        if (*label_end == ':')
        {
            /* We remove the label from the main string by replacing the colon with a null terminator. */
            *label_end = '\0';
            /* We copy the label into the provided output buffer. */
            strncpy(label, token_start, MAX_LABEL_LEN - 1);
            label[MAX_LABEL_LEN - 1] = '\0';

            /* We then advance our position in the line to just after the label, ready for the next token. */
            current_pos = skip_ws(label_end + 1);
            token_start = current_pos;
        }
    }

    /* It's possible for a line to contain only a label, so we check again if we're at the end. */
    if (*current_pos == '\0')
    {
        return TRUE;
    }

    /* Now, we extract the first token after the label .
       A token ends at the first whitespace or comma. */
    if (first)
    {
        first_token_end = current_pos;
        while (*first_token_end && !isspace((unsigned char)*first_token_end) && *first_token_end != ',')
        {
            first_token_end++;
        }
        /* We copy this token into the 'first' output buffer. */
        strncpy(first, token_start, first_token_end - token_start);
        first[first_token_end - token_start] = '\0';
        first[MAX_LABEL_LEN - 1] = '\0';
        current_pos = first_token_end;
    }


    if (rest && *current_pos)
    {
        *rest = skip_ws(current_pos);
        trim_space(*rest);
    }

    return TRUE;
}
