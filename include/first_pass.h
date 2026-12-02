/* This file declares the functions for the first pass of the assembler. */
#ifndef FIRST_PASS_H
#define FIRST_PASS_H
#include "global.h"


/*
 * Runs the first pass of the assembler on a .am source file.
 * This pass is responsible for building the symbol table, validating syntax,
 * and calculating the final lengths of the instruction (IC) and data (DC) counters.
 * @param src The path to the source .am file to process.
 * @param err_count A pointer to an integer that will be updated with the total count of errors found.
 * @return TRUE if the pass completed without any syntax errors, FALSE otherwise.
 */
int run_first_pass(const char *src, int *err_count);

/*
 * Determines the addressing mode of a given operand string based on its syntax.
 * @param operand The operand string to analyze.
 * @return An integer code from the AddressingMode enum.
 */
int fp_get_addressing_kind(const char *operand);

/*
 * Creates a duplicate of a string using dynamic memory allocation (malloc).
 * The caller is responsible for freeing the returned memory to prevent leaks.
 * @param s The null-terminated string to duplicate.
 * @return A pointer to the newly allocated string, or NULL if the input string is NULL.
 */
char *fp_duplicate_string(const char *s);

/*
 * Calculates the number of extra memory words required for a single operand type.
 * This does not include the first word of the instruction itself. For example, a matrix
 * operand requires two extra words: one for its base address and one for its registers.
 * @param kind The addressing mode code of the operand.
 * @return The number of additional memory words the operand will occupy (0, 1, or 2).
 */
size_t words_for_operand(int kind);

/*
 * Calculates the total number of memory words (L) an entire instruction will occupy.
 * This includes the first word for the opcode and any additional words for the operands.
 * It also handles the special case where two register operands are encoded into a single word.
 * @param op_count The number of operands for the instruction (0, 1, or 2).
 * @param op1_str The string of the first (source) operand. Can be NULL if op_count is 0.
 * @param op2_str The string of the second (destination) operand. Can be NULL if op_count is 0 or 1.
 * @return The total number of memory words required for the complete instruction.
 */
size_t words_for(int op_count, const char *op1_str, const char *op2_str);

#endif /* FIRST_PASS_H */
