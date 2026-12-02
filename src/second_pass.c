/* This file implements the second pass of the assembler. */

#include "second_pass.h"
#include "parser.h"
#include "symbol_table.h"
#include "errors.h"
#include "first_pass.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* These static arrays act as our computer's memory. We will fill them with the machine code
   words as we generate them. */
static Word instruction_image[MAX_CODE_IMAGE];
static Word data_image[MAX_DATA_IMAGE];

/* This list keeps track of every time an external symbol is used, which is needed for the .ext file. */
ExternalReference g_external_list[MAX_EXTERNAL_REFS];
int g_external_count = 0;


void to_special_base4(unsigned int n, char *out, int digits)
{
    const char base4_chars[] = {'a', 'b', 'c', 'd'};
    int i;
    out[digits] = '\0'; /* We start by placing the null terminator at the end of the output string. */
    /* We build the string from right to left to make the conversion easier. */
    for (i = digits - 1; i >= 0; i--)
    {
        out[i] = base4_chars[n & 3];
        /* We shift the bits to the right by 2 to process the next base 4 digit in the next iteration. */
        n >>= 2;
    }
}

void to_variable_base4(unsigned int n, char *out)
{
    const char base4_chars[] = {'a', 'b', 'c', 'd'};
    char buf[20]; /* We use a temporary buffer because the number is generated in reverse. */
    int i = 0;
    int j = 0;

    if (n == 0)
    {
        out[0] = 'a';
        out[1] = '\0';
        return;
    }

    /* Here, we extract the base 4 digits one by one and store them backward in our buffer. */
    while (n > 0)
    {
        buf[i++] = base4_chars[n & 3];
        n >>= 2;
    }
    buf[i] = '\0';

    /* Now, we copy the digits from the buffer to the final output string in the correct order. */
    while (i > 0)
    {
        out[j++] = buf[--i];
    }
    out[j] = '\0';
}


int sp_get_addressing_kind(const char *s)
{
    if (!s || *s == '\0')
        return A_NON;
    s = trim_space((char *)s);
    if (s[0] == '#')
        return A_IMM;
    if (s[0] == 'r' && isdigit((unsigned char)s[1]) && s[2] == '\0')
        return A_REG;
    if (strchr(s, '['))
        return A_MAT;
    return A_DIR;
}

void record_external_usage(const char *name, long addr, int *err_cnt)
{
    /* This function is called every time an external label is used as an operand.
       We save the label's name and the memory address where it was used. */
    if (g_external_count >= MAX_EXTERNAL_REFS)
    {
        fprintf(stderr, ERR_MAX_EXTERN_REFS, MAX_EXTERNAL_REFS);
        (*err_cnt)++;
        return;
    }
    strncpy(g_external_list[g_external_count].name, name, MAX_LABEL_LEN - 1);
    g_external_list[g_external_count].name[MAX_LABEL_LEN - 1] = '\0';
    g_external_list[g_external_count].address = (unsigned int)addr;
    g_external_count++;
}


Word encode_matrix_registers(const char *operand, int line, int *err_cnt)
{
    int reg1, reg2;
    char temp[MAX_LINE_LEN];
    char *p1, *p2;

    strncpy(temp, operand, sizeof(temp) - 1);
    temp[sizeof(temp) - 1] = '\0';

    /* We find the positions of the two required square brackets. */
    p1 = strchr(temp, '[');
    p2 = p1 ? strchr(p1 + 1, '[') : NULL;

    /* We try to parse the register numbers out of the string, like "r5" from "[r5]". */
    if (!p1 || !p2 || sscanf(p1, "[r%d]", &reg1) != 1 || sscanf(p2, "[r%d]", &reg2) != 1)
    {
        fprintf(stderr, ERR_INVALID_MAT_SYNTAX, line);
        (*err_cnt)++;
        return 0;
    }

    /* The two register numbers are packed into a single machine word using bit-shifting,
       and the A,R,E flag is set to Absolute. */
    return (reg1 << SRC_REGISTER_SHIFT) | (reg2 << DST_REGISTER_SHIFT) | A_ABS;
}

void encode_operand(const char *operand, long *ic_ptr, int line, int *err_cnt)
{
    const Symbol *sym;
    int idx;
    Word w = 0;
    char symbuf[MAX_LABEL_LEN];
    char *bracket;
    int kind = sp_get_addressing_kind(operand);

    switch (kind)
    {
    case A_IMM:
        /* For immediate addressing, the value itself is encoded. We skip the '#' character,
           convert the number to an integer, and shift it left by 2 bits to make room for the A,R,E flag. */
        w = (atoi(operand + 1) << 2) | A_ABS;
        instruction_image[(*ic_ptr) - IC_START_ADDRESS] = w;
        (*ic_ptr)++;
        break;
    case A_DIR:
        /* For direct addressing, we look up the symbol in the completed symbol table. */
        idx = st_lookup(operand);
        if (idx < 0)
        {
            fprintf(stderr, ERR_UNDEFINED_SYMBOL, line, operand);
            (*err_cnt)++;
            return;
        }
        sym = st_get(idx);
        /* The symbol's address is shifted left by 2 bits. */
        w = (Word)sym->address << 2;
        /* We set the A,R,E flag to either Relocatable or External based on the symbol's attribute. */
        w |= (sym->attr == SYM_EXTERN) ? A_EXTERN : A_RELOC;
        if (sym->attr == SYM_EXTERN)
        {
            record_external_usage(sym->name, *ic_ptr, err_cnt);
        }
        instruction_image[(*ic_ptr) - IC_START_ADDRESS] = w;
        (*ic_ptr)++;
        break;
    case A_MAT:
        /* A matrix operand is encoded into two words. The first word is the base address of the matrix. */
        bracket = strchr(operand, '[');
        strncpy(symbuf, operand, bracket - operand);
        symbuf[bracket - operand] = '\0';
        trim_space(symbuf);

        idx = st_lookup(symbuf);
        if (idx < 0)
        {
            fprintf(stderr, ERR_UNDEFINED_SYMBOL, line, symbuf);
            (*err_cnt)++;
            return;
        }
        sym = st_get(idx);
        w = (Word)sym->address << 2;
        w |= (sym->attr == SYM_EXTERN) ? A_EXTERN : A_RELOC;
        if (sym->attr == SYM_EXTERN)
        {
            record_external_usage(sym->name, *ic_ptr, err_cnt);
        }
        instruction_image[(*ic_ptr) - IC_START_ADDRESS] = w;
        (*ic_ptr)++;

        /* The second word encodes the two registers used for indexing. */
        instruction_image[(*ic_ptr) - IC_START_ADDRESS] = encode_matrix_registers(operand, line, err_cnt);
        (*ic_ptr)++;
        break;
    case A_REG: /* Register operands are handled as a special case by the caller. */
    default:
        break;
    }
}

int encode_instruction_and_operands(const OpDef *op_def, char *ops_str, long *ic_ptr, int line, int *err_cnt)
{
    char *dup = NULL, *o1 = NULL, *o2 = NULL;
    int src_mode = A_NON, dst_mode = A_NON;
    Word first_word;

    /* First, we parse the operand string to separate the source and destination operands. */
    if (ops_str && *ops_str)
    {
        dup = malloc(strlen(ops_str) + 1);
        if (!dup)
        {
            fprintf(stderr, ERR_MALLOC_FAILED);
            exit(1);
        }
        strcpy(dup, ops_str);
        o1 = trim_space(strtok(dup, ","));
        o2 = strtok(NULL, "");
        if (o2)
        {
            o2 = trim_space(o2);
        }
    }

    /* We determine the addressing mode for each operand found. */
    if (op_def->operands == 2)
    {
        src_mode = sp_get_addressing_kind(o1);
        dst_mode = sp_get_addressing_kind(o2);
    }
    else if (op_def->operands == 1)
    {
        dst_mode = sp_get_addressing_kind(o1);
    }

    /* The "first word" of any instruction is always built the same way: by packing the opcode,
       addressing modes, and the A,R,E flag together using bit shifts. */
    first_word = (op_def->opcode << OPCODE_SHIFT) | (src_mode << SRC_OPERAND_SHIFT) | (dst_mode << DST_OPERAND_SHIFT) | A_ABS;
    instruction_image[(*ic_ptr) - IC_START_ADDRESS] = first_word;
    (*ic_ptr)++;

    /* There's a special, optimized case for when both operands are registers. */
    if (src_mode == A_REG && dst_mode == A_REG)
    {
        int r_src = atoi(o1 + 1);
        int r_dst = atoi(o2 + 1);
        /* The two registers are packed into a single additional word. */
        instruction_image[(*ic_ptr) - IC_START_ADDRESS] = (r_src << SRC_REGISTER_SHIFT) | (r_dst << DST_REGISTER_SHIFT) | A_ABS;
        (*ic_ptr)++;
    }
    else
    {
        /* For all other cases, we encode each operand separately. */
        if (op_def->operands == 2)
        {
            encode_operand(o1, ic_ptr, line, err_cnt);
            encode_operand(o2, ic_ptr, line, err_cnt);
        }
        else if (op_def->operands == 1)
        {
            encode_operand(o1, ic_ptr, line, err_cnt);
        }
    }

    if (dup)
        free(dup);
    return (*err_cnt == 0);
}


void generate_assembler_output_files(const char *base, long icf_len, long dcf_len)
{
    char fname[MAX_FILENAME_LEN], addr_b4[20], code_b4[20], icf_b4[20], dcf_b4[20];
    FILE *f;
    long i;
    size_t j, n;
    const Symbol *s;
    int entries_found = 0;

    /* The object file (.ob) contains the machine code for the entire program. */
    sprintf(fname, "%s.ob", base);
    f = fopen(fname, "w");
    if (!f)
    {
        perror("Error creating object file");
        return;
    }

    /* The first line is a header containing the final lengths of the code and data segments. */
    to_variable_base4(icf_len, icf_b4);
    to_variable_base4(dcf_len, dcf_b4);
    fprintf(f, "\t%s %s\n", icf_b4, dcf_b4);

    /* we write out the entire instruction image, one word per line. */
    for (i = 0; i < icf_len; ++i)
    {
        to_special_base4((unsigned int)(i + IC_START_ADDRESS), addr_b4, 4);
        to_special_base4(instruction_image[i], code_b4, 5);
        fprintf(f, "%s %s\n", addr_b4, code_b4);
    }
    /* we write out the data image, which appears after the code in memory. */
    for (i = 0; i < dcf_len; ++i)
    {
        to_special_base4((unsigned int)(icf_len + IC_START_ADDRESS + i), addr_b4, 4);
        to_special_base4(data_image[i], code_b4, 5);
        fprintf(f, "%s %s\n", addr_b4, code_b4);
    }
    fclose(f);

    /* The entries file (.ent) lists all symbols that were declared as entry points. */
    /* We first check if any entry symbols exist before creating the file. */
    n = st_count();
    for (j = 0; j < n; ++j)
    {
        s = st_get((int)j);
        if (s && s->is_entry)
        {
            entries_found = 1;
            break;
        }
    }
    if (entries_found)
    {
        sprintf(fname, "%s.ent", base);
        f = fopen(fname, "w");
        if (f)
        {
            for (j = 0; j < n; ++j)
            {
                s = st_get((int)j);
                if (s && s->is_entry)
                {
                    to_special_base4(s->address, addr_b4, 4);
                    fprintf(f, "%s %s\n", s->name, addr_b4);
                }
            }
            fclose(f);
        }
    }

    /* The externals file (.ext) lists all the memory addresses where external symbols were used. */
    if (g_external_count > 0)
    {
        sprintf(fname, "%s.ext", base);
        f = fopen(fname, "w");
        if (f)
        {
            for (j = 0; j < (size_t)g_external_count; ++j)
            {
                to_special_base4(g_external_list[j].address, addr_b4, 4);
                fprintf(f, "%s %s\n", g_external_list[j].name, addr_b4);
            }
            fclose(f);
        }
    }
}


bool run_second_pass(const char *am_filename, const char *base_name, long final_ic_len, long final_dc_len, int *err_out)
{
    FILE *fin;
    long ic_ptr = IC_START_ADDRESS, dc_ptr = 0;
    char line[MAX_LINE_LEN + 2], lbl[MAX_LABEL_LEN], op[MAX_LABEL_LEN], *rest = NULL;
    int ln = 0;
    size_t i;
    char *copy, *tok, *p, *start, *end;
    char name[MAX_LABEL_LEN];

    fin = fopen(am_filename, "r");
    if (!fin)
    {
        fprintf(stderr, ERR_CANNOT_OPEN_FILE, am_filename);
        (*err_out)++;
        return FALSE;
    }

    /* We read the macro-expanded .am file one line at a time. */
    while (fgets(line, sizeof(line), fin))
    {
        ln++;
        if (is_blank_or_comment(line))
        {
            continue;
        }
        parse_line(line, lbl, op, &rest);

        if (op[0] == '.')
        { /* This section handles directives. */
            if (strcmp(op, ".entry") == 0)
            {
                /* In the second pass, we finally act on .entry directives by marking the
                   symbol in our now-complete symbol table. */
                if (rest && sscanf(rest, "%s", name) == 1)
                {
                    st_mark_entry(name, err_out, ln);
                }
                else
                {
                    fprintf(stderr, ERR_MISSING_ARG_FOR_DIRECTIVE, ln, ".entry");
                    (*err_out)++;
                }
            }
            else if (strcmp(op, ".data") == 0 || strcmp(op, ".mat") == 0)
            {
                /* For data directives, we now read the actual numbers and store their
                   binary representation in our data_image memory array. */
                copy = fp_duplicate_string(rest);
                if (strcmp(op, ".mat") == 0)
                {
                    p = strchr(copy, ']');
                    p = p ? strchr(p + 1, ']') : NULL;
                    p = p ? p + 1 : copy; /* We start looking for numbers after the dimensions. */
                }
                else
                {
                    p = copy;
                }
                tok = strtok(p, ", \t\n");
                while (tok)
                {
                    if (dc_ptr < MAX_DATA_IMAGE)
                        data_image[dc_ptr++] = (Word)atoi(trim_space(tok));
                    tok = strtok(NULL, ", \t\n");
                }
                free(copy);
            }
            else if (strcmp(op, ".string") == 0)
            {
                /* We convert each character in the string to its ASCII value and store it
                   in the data_image memory array. */
                start = strchr(rest, '"');
                end = start ? strrchr(rest, '"') : NULL;
                if (start && end && end > start)
                {
                    for (p = start + 1; p < end; ++p)
                        if (dc_ptr < MAX_DATA_IMAGE)
                            data_image[dc_ptr++] = (Word)*p;
                }
                if (dc_ptr < MAX_DATA_IMAGE)
                    data_image[dc_ptr++] = 0; /* We must add a null terminator at the end of the string. */
            }
        }
        else
        { /* If it's not a directive, it's an instruction that needs to be encoded. */
            for (i = 0; i < OPC_COUNT; ++i)
                if (strcmp(op, op_table[i].name) == 0)
                    break;
            if (i < OPC_COUNT)
            {
                /* We call our main encoding function to convert this line into one or more machine code words. */
                encode_instruction_and_operands(&op_table[i], rest, &ic_ptr, ln, err_out);
            }
        }
    }
    fclose(fin);

    /* If any errors occurred during this pass, we must not generate the output files. */
    if (*err_out > 0)
        return FALSE;

    generate_assembler_output_files(base_name, final_ic_len, final_dc_len);
    return TRUE;
}
