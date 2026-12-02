/* second_pass.h - Declares functions and types for the second pass. */
#ifndef SECOND_PASS_H
#define SECOND_PASS_H

#include "global.h"
/*
 * @struct ExternalReference
 * This structure holds the necessary information for an external symbol reference,
 * which is used to create the .ext output file.
 */
typedef struct {
    char         name[MAX_LABEL_LEN];
    unsigned int address;
} ExternalReference;

/*
 * This is the main function that drives the second pass of the assembler.
 * By this stage, the symbol table is complete. This function reads the intermediate
 * .am file, translates the assembly instructions into their final machine code, and
 * generates the required output files (.ob, .ent, .ext).
 * @param am_filename The path to the macro-expanded source file (.am).
 * @param base_name The base name of the original file, used for creating output files.
 * @param final_ic_len The final instruction count, as determined by the first pass.
 * @param final_dc_len The final data count, as determined by the first pass.
 * @param error_count_out A pointer to an integer that will be updated with the count of errors found.
 * @return Returns TRUE if the pass completes without errors, otherwise returns FALSE.
 */
bool run_second_pass(const char *am_filename,
                     const char *base_name,
                     long        final_ic_len,
                     long        final_dc_len,
                     int        *error_count_out);

/*
 * Determines the addressing mode of an operand by analyzing its syntax.
 * This is a second-pass specific version to avoid any conflicts with the first pass.
 * @param s The operand string (e.g., "#5", "r3", "my_label").
 * @return An integer code from the AddressingMode enum that represents the operand's type.
 */
int sp_get_addressing_kind(const char *s);

/*
 * Converts an integer into a special base 4 representation using the characters 'a' through 'd'.
 * The output is always a fixed number of digits, padded with 'a's if necessary.
 * @param n The unsigned integer to convert.
 * @param out A character buffer to store the resulting base-4 string.
 * @param digits The exact number of digits the output string should have.
 */
void to_special_base4(unsigned int n, char *out, int digits);

/*
 * Converts an integer into a special base 4 representation, similar to to_special_base4.
 * However, this version produces a variable-length string with no leading padding.
 * @param n The unsigned integer to convert.
 * @param out A character buffer to store the resulting base-4 string.
 */
void to_variable_base4(unsigned int n, char *out);

/**
 * Records every instance where an external symbol is used in the code.
 * This information is collected to generate the .ext file at the end.
 * @param name The name of the external symbol that was used.
 * @param addr The memory address (IC) where the external symbol was referenced.
 * @param err_cnt A pointer to an error counter, which is incremented if the reference limit is exceeded.
 */
void record_external_usage(const char *name, long addr, int *err_cnt);

/*
 * Generates all the final output files (.ob, .ent, .ext) after the code has been fully processed.
 * This function should only be called if the second pass completes with no errors.
 * @param base The base name for the output files.
 * @param icf_len The final length of the instruction code segment.
 * @param dcf_len The final length of the data segment.
 */
void generate_assembler_output_files(const char *base, long icf_len, long dcf_len);

/*
 * Encodes a single line of an assembly instruction into its machine code equivalent.
 * This function is responsible for creating the "first word" of the instruction and then
 * calling other helpers to encode the operand words.
 * @param op_def A pointer to the definition of the operation.
 * @param ops_str The string containing the operands for the instruction.
 * @param ic_ptr A pointer to the current instruction counter, which will be advanced.
 * @param line The current line number, for error reporting.
 * @param err_cnt A pointer to an error counter.
 * @return Returns TRUE if the encoding was successful, otherwise FALSE.
 */
int encode_instruction_and_operands(const OpDef *op_def, char *ops_str, long *ic_ptr, int line, int *err_cnt);

/*
 * Specifically encodes the machine code word for a matrix operand's registers.
 * @param operand The full matrix operand string.
 * @param line The current line number, for error reporting.
 * @param err_cnt A pointer to an error counter.
 * @return The encoded machine code `Word` containing the packed register numbers.
 */
Word encode_matrix_registers(const char* operand, int line, int *err_cnt);

/*
 * Encodes a single operand into one or two machine code words and stores them in the instruction image.
 * This function handles immediate values, direct labels, and matrix addressing.
 * @param operand The operand string to encode.
 * @param ic_ptr A pointer to the instruction counter, which this function will advance.
 * @param line The current line number, for error reporting.
 * @param err_cnt A pointer to an error counter.
 */
void encode_operand(const char *operand, long *ic_ptr, int line, int *err_cnt);

#endif /* SECOND_PASS_H */
