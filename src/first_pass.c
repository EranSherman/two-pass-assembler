/* This file implements the first pass of the assembler. */
#include "first_pass.h"
#include "parser.h"
#include "symbol_table.h"
#include "errors.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* These are the global counters for the instruction and data images. */
long code_count = 0;
long data_count = 0;

/* This table defines every valid instruction in the assembly language. For each instruction, it stores:
   - The string name
   - The numeric opcode (0-15)
   - The expected number of operands (0, 1, or 2)
   - Bitmasks representing the valid addressing modes for the source and destination operands. */
const OpDef op_table[] = {
    {"mov", 0, 2, ((1U << A_IMM) | (1U << A_DIR) | (1U << A_MAT) | (1U << A_REG)), ((1U << A_NON) | (1U << A_DIR) | (1U << A_MAT) | (1U << A_REG))},
    {"cmp", 1, 2, ((1U << A_IMM) | (1U << A_DIR) | (1U << A_MAT) | (1U << A_REG)), ((1U << A_IMM) | (1U << A_DIR) | (1U << A_MAT) | (1U << A_REG))},
    {"add", 2, 2, ((1U << A_IMM) | (1U << A_DIR) | (1U << A_MAT) | (1U << A_REG)), ((1U << A_NON) | (1U << A_DIR) | (1U << A_MAT) | (1U << A_REG))},
    {"sub", 3, 2, ((1U << A_IMM) | (1U << A_DIR) | (1U << A_MAT) | (1U << A_REG)), ((1U << A_NON) | (1U << A_DIR) | (1U << A_MAT) | (1U << A_REG))},
    {"not", 4, 1, 0, ((1U << A_NON) | (1U << A_DIR) | (1U << A_MAT) | (1U << A_REG))},
    {"clr", 5, 1, 0, ((1U << A_NON) | (1U << A_DIR) | (1U << A_MAT) | (1U << A_REG))},
    {"lea", 6, 2, ((1U << A_NON) | (1U << A_DIR) | (1U << A_MAT) | (1U << A_NON)), ((1U << A_NON) | (1U << A_DIR) | (1U << A_MAT) | (1U << A_REG))},
    {"inc", 7, 1, 0, ((1U << A_NON) | (1U << A_DIR) | (1U << A_MAT) | (1U << A_REG))},
    {"dec", 8, 1, 0, ((1U << A_NON) | (1U << A_DIR) | (1U << A_MAT) | (1U << A_REG))},
    {"jmp", 9, 1, 0, ((1U << A_NON) | (1U << A_DIR) | (1U << A_MAT) | (1U << A_REG))},
    {"bne", 10, 1, 0, ((1U << A_NON) | (1U << A_DIR) | (1U << A_MAT) | (1U << A_REG))},
    {"red", 11, 1, 0, ((1U << A_NON) | (1U << A_DIR) | (1U << A_MAT) | (1U << A_REG))},
    {"prn", 12, 1, 0, ((1U << A_IMM) | (1U << A_DIR) | (1U << A_MAT) | (1U << A_REG))},
    {"jsr", 13, 1, 0, ((1U << A_NON) | (1U << A_DIR) | (1U << A_MAT) | (1U << A_REG))},
    {"rts", 14, 0, 0, 0},
    {"stop", 15, 0, 0, 0}
};
const size_t OPC_COUNT = sizeof(op_table) / sizeof(op_table[0]);

int fp_get_addressing_kind(const char *operand)
{
    if (!operand || *operand == '\0')
    {
        return A_NON; /* An empty operand has no addressing mode. */
    }

    operand = trim_space((char *)operand);

    if (*operand == '#')
    {
        return A_IMM; /* Immediate addressing starts with a '#' symbol. */
    }
    if (operand[0] == 'r' && isdigit((unsigned char)operand[1]) && operand[2] == '\0')
    {
        return A_REG; /* Register addressing is 'r' followed by a single digit (0-7). */
    }
    if (strchr(operand, '['))
    {
        return A_MAT; /* Matrix addressing contains square brackets. */
    }

    return A_DIR; /* If it's none of the above, it must be direct addressing (a label). */
}

size_t words_for_operand(int kind)
{
    if (kind == A_MAT)
    {
        /* A matrix operand needs two extra words: one for the base address of the matrix
           and a second to encode the two registers used for indexing. */
        return 2;
    }
    if (kind == A_NON)
    {
        return 0; /* No operand means no extra words. */
    }
    /* Immediate, direct, and register operands each require one extra word. */
    return 1;
}

size_t words_for(int op_count, const char *op1_str, const char *op2_str)
{
    int kind1, kind2;
    if (op_count == 0)
    {
        /* Instructions with no operands always take exactly one word. */
        return 1;
    }

    if (op_count == 1)
    {
        kind1 = fp_get_addressing_kind(op1_str);
        /* A one-operand instruction takes one word for the opcode plus extra words for the operand. */
        return 1 + words_for_operand(kind1);
    }

    if (op_count == 2)
    {
        kind1 = fp_get_addressing_kind(op1_str);
        kind2 = fp_get_addressing_kind(op2_str);

        /* if both operands are registers, they can be
           encoded together into a single extra word instead of two separate ones. */
        if (kind1 == A_REG && kind2 == A_REG)
        {
            return 2; /* 1 for opcode, 1 for both registers. */
        }
        /* Otherwise, it's one word for the opcode plus the words for each operand. */
        return 1 + words_for_operand(kind1) + words_for_operand(kind2);
    }
    return 1; /* This line should not be reached in normal operation. */
}

char *fp_duplicate_string(const char *s)
{
    char *copy;
    if (!s)
    {
        return NULL;
    }

    copy = malloc(strlen(s) + 1);
    if (!copy)
    {
        fprintf(stderr, ERR_MALLOC_FAILED);
        exit(EXIT_FAILURE);
    }
    return strcpy(copy, s);
}

int run_first_pass(const char *src, int *err_out)
{
    FILE *fp;
    char line[MAX_LINE_LEN + 2];
    size_t IC = 0; /* The Instructions Counter, starts at 0. */
    size_t DC = 0; /* The Data Counter, starts at 0. */
    int err = 0, ln = 0; /* Error and line number counters. */
    char lbl[MAX_LABEL_LEN], tok[MAX_LABEL_LEN], *rest; /* Buffers for parsed line parts. */
    char *copy, *qs, *qe, *token, *endptr, *comma;
    char name[MAX_LABEL_LEN];
    size_t i;
    char *o1_str = NULL, *o2_str = NULL; /* Buffers for operand strings. */
    int operand_count, rows, cols;

    fp = fopen(src, "r");
    if (!fp)
    {
        fprintf(stderr, ERR_CANNOT_OPEN_FILE, src);
        return FALSE;
    }

    /* This is the main loop that reads the source file one line at a time. */
    while (fgets(line, sizeof(line), fp))
    {
        ln++;
        /* First, we perform some basic line validation. */
        if (strlen(line) > MAX_LINE_LEN && line[MAX_LINE_LEN] != '\n')
        {
            fprintf(stderr, ERR_LINE_TOO_LONG, ln, MAX_LINE_LEN);
            err++;
            /* If a line is too long, we read characters until we find the end of it
               to prevent the rest of the long line from causing more errors. */
            while (fgets(line, sizeof(line), fp) && !strchr(line, '\n'));
            continue;
        }
        if (is_blank_or_comment(line))
        {
            continue; /* We just ignore empty or commented lines. */
        }

        /* The parser function breaks the line into its main parts: label, token, and the rest. */
        parse_line(line, lbl, tok, &rest);

        /* If a label was found on this line, we check if it's a valid name. */
        if (*lbl)
        {
            if (!is_valid_label(lbl))
            {
                fprintf(stderr, ERR_INVALID_LABEL, ln, lbl);
                err++;
            }
        }

        /* A token starting with a dot indicates an assembler directive. */
        if (tok[0] == '.')
        {
            if (strcmp(tok, ".data") == 0 || strcmp(tok, ".mat") == 0)
            {
                /* If there's a label, we add it to the symbol table as a DATA symbol.
                   Its address is the current value of the Data Counter (DC). */
                if (*lbl)
                {
                    st_add(lbl, DC, SYM_DATA, &err, ln);
                }
                if (!rest)
                {
                    fprintf(stderr, ERR_MISSING_ARG_FOR_DIRECTIVE, ln, tok);
                    err++;
                    continue;
                }
                copy = fp_duplicate_string(rest);
                if (strcmp(tok, ".mat") == 0)
                {
                    /* For .mat, we parse the dimensions [rows][cols]. */
                    if (sscanf(copy, " [%d] [%d]", &rows, &cols) != 2)
                    {
                        fprintf(stderr, ERR_INVALID_MAT_SYNTAX, ln);
                        err++;
                    }
                    else
                    {
                        /* We advance the Data Counter by the total number of matrix elements. */
                        DC += (rows * cols);
                    }
                }
                else
                { /* For .data, we parse the list of numbers. */
                    token = strtok(copy, ", \t\n");
                    while (token)
                    {
                        strtol(token, &endptr, 10);
                        if (endptr == token || *trim_space(endptr) != '\0')
                        {
                            fprintf(stderr, ERR_INVALID_NUMBER, ln, token);
                            err++;
                        }
                        DC++; /* The Data Counter is incremented for each number. */
                        token = strtok(NULL, ", \t\n");
                    }
                }
                free(copy);
            }
            else if (strcmp(tok, ".string") == 0)
            {
                if (*lbl)
                {
                    st_add(lbl, DC, SYM_DATA, &err, ln);
                }
                qs = strchr(rest, '"');
                qe = qs ? strrchr(rest, '"') : NULL;
                if (!qs || qs == qe)
                {
                    fprintf(stderr, ERR_INVALID_STRING, ln);
                    err++;
                }
                else
                {
                    /* We advance DC by the number of characters in the string. */
                    DC += (qe - qs);
                }
            }
            else if (strcmp(tok, ".extern") == 0)
            {
                if (!rest || sscanf(rest, "%s", name) != 1)
                {
                    fprintf(stderr, ERR_MISSING_ARG_FOR_DIRECTIVE, ln, tok);
                    err++;
                }
                else
                {
                    /* External symbols are added to the table with a special attribute and address 0. */
                    st_add(name, 0, SYM_EXTERN, &err, ln);
                }
            }
            else if (strcmp(tok, ".entry") == 0)
            {
                if (!rest || sscanf(rest, "%s", name) != 1)
                {
                    fprintf(stderr, ERR_MISSING_ARG_FOR_DIRECTIVE, ln, tok);
                    err++;
                }
            }
            else
            {
                fprintf(stderr, ERR_UNKNOWN_DIRECTIVE, ln, tok);
                err++;
            }
        }
        else
        {
            /* If the token is not a directive, it must be an instruction. */
            /* We search the op_table to find the instruction's definition. */
            for (i = 0; i < OPC_COUNT; i++)
            {
                if (strcmp(tok, op_table[i].name) == 0)
                {
                    break;
                }
            }
            if (i == OPC_COUNT)
            {
                fprintf(stderr, ERR_UNKNOWN_OPCODE, ln, tok);
                err++;
                continue;
            }

            /* If there's a label, it's a CODE symbol. Its address is the current IC value,
               offset by the starting address of the code segment. */
            if (*lbl)
            {
                st_add(lbl, IC + IC_START_ADDRESS, SYM_CODE, &err, ln);
            }

            operand_count = 0;
            o1_str = NULL;
            o2_str = NULL;
            copy = NULL;

            /* This logic splits the rest of the line into one or two operands. */
            if (rest && *rest != '\0')
            {
                copy = fp_duplicate_string(rest);
                comma = strchr(copy, ',');
                if (comma)
                {
                    *comma = '\0'; /* We split the string at the comma. */
                    o1_str = copy;
                    o2_str = comma + 1;
                    operand_count = 2;
                }
                else
                {
                    o1_str = copy;
                    operand_count = 1;
                }
            }

            /* We validate the number of operands found against what the instruction expects. */
            if (operand_count != op_table[i].operands)
            {
                fprintf(stderr, ERR_WRONG_OPERAND_COUNT, ln, tok, op_table[i].operands, operand_count);
                err++;
            }
            else
            {
                /* calculate how many words the instruction will take up
                   and advance the Instructions Counter (IC) by that amount. */
                IC += words_for(op_table[i].operands, o1_str, o2_str);
            }
            if (copy)
            {
                free(copy);
            }
        }
    }

    if (err == 0)
    {
        /* Once we know the final size of the code (IC),
           we update the addresses of all DATA symbols to place them in memory right after the code. */
        st_shift_data(IC + IC_START_ADDRESS);
    }

    /* We save the final IC and DC values in the global counters for other modules to use. */
    code_count = IC;
    data_count = DC;

    fclose(fp);
    *err_out = err;
    return (err == 0); /* The pass is successful only if zero errors were found. */
}
