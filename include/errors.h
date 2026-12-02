/*
 * This file defines all the user facing error messages for the assembler.
 * Centralizing them here makes the code cleaner and easier to maintain.
 */
#ifndef ERRORS_H
#define ERRORS_H

/* General Errors */
#define ERR_USAGE "Usage: %s <file1> <file2> ...\n"
#define ERR_CANNOT_OPEN_FILE "Error: Cannot open file '%s' for reading.\n"
#define ERR_CANNOT_CREATE_FILE "Error: Cannot create file '%s' for writing.\n"
#define ERR_MALLOC_FAILED "Fatal Error: Memory allocation failed.\n"
#define ERR_REALLOC_FAILED "Fatal Error: Memory re-allocation failed.\n"
#define ERR_SYMBOL_TABLE_OVERFLOW "Error line %d: Symbol table overflow. Too many symbols.\n"
#define ERR_MAX_EXTERN_REFS "Error: Exceeded maximum external references (%d).\n"

/* Pre Assembler Errors */
#define ERR_INVALID_MACRO_NAME "Error line %d: Macro name '%s' is invalid.\n"
#define ERR_DUPLICATE_MACRO_NAME "Error line %d: Macro name '%s' is already defined.\n"
#define ERR_MACRO_NAME_IS_KEYWORD "Error line %d: Macro name '%s' cannot be a reserved keyword.\n"
#define ERR_UNCLOSED_MACRO "Error: Macro definition starting on line %d was never closed with 'mcroend'.\n"

/* First Pass Errors */
#define ERR_LINE_TOO_LONG "Error line %d: Line exceeds maximum length of %d characters.\n"
#define ERR_INVALID_LABEL "Error line %d: Label '%s' is invalid.\n"
#define ERR_LABEL_IS_KEYWORD "Error line %d: Label '%s' cannot be a reserved keyword.\n"
#define ERR_DUPLICATE_SYMBOL "Error line %d: Symbol '%s' is already defined.\n"
#define ERR_UNKNOWN_DIRECTIVE "Error line %d: Unknown directive '%s'.\n"
#define ERR_MISSING_ARG_FOR_DIRECTIVE "Error line %d: Missing argument for '%s' directive.\n"
#define ERR_INVALID_STRING "Error line %d: Invalid .string format (must be enclosed in double quotes).\n"
#define ERR_INVALID_MAT_SYNTAX "Error line %d: Invalid .mat syntax (expected .mat [rows][cols] ...).\n"
#define ERR_INVALID_NUMBER "Error line %d: '%s' is not a valid integer.\n"
#define ERR_MISSING_COMMA_IN_DATA "Error line %d: Missing comma between numbers in data list.\n"
#define ERR_EXTRANEOUS_COMMA_IN_DATA "Error line %d: Extraneous comma in data list.\n"
#define ERR_UNKNOWN_OPCODE "Error line %d: Unknown opcode '%s'.\n"
#define ERR_WRONG_OPERAND_COUNT "Error line %d: Wrong number of operands for '%s' (expected %d, got %d).\n"
#define ERR_INVALID_SRC_ADDR_MODE "Error line %d: Invalid addressing mode for source operand.\n"
#define ERR_INVALID_DST_ADDR_MODE "Error line %d: Invalid addressing mode for destination operand.\n"
#define ERR_MISSING_COMMA_BTWN_OPERANDS "Error line %d: Missing comma between operands.\n"
#define ERR_EXTRANEOUS_TEXT "Error line %d: Extraneous text after instruction operands.\n"

/* Second Pass Errors */
#define ERR_UNDEFINED_SYMBOL "Error line %d: Symbol '%s' is not defined.\n"
#define ERR_ENTRY_FOR_UNDEFINED_SYMBOL "Error line %d: Cannot declare entry for undefined symbol '%s'.\n"
#define ERR_ENTRY_FOR_EXTERN_SYMBOL "Error line %d: Cannot declare entry for external symbol '%s'.\n"

#endif /* ERRORS_H */
