/*
 * This file declares the main function that orchestrates the entire assembly process.
 * It also defines several user facing messages that are printed to the console
 * to show the progress of the assembly stages.
 */
#ifndef ASSEMBLER_H
#define ASSEMBLER_H

/*  User Facing Messages  */
#define MSG_PREASSEMBLER_START "\n--- Pre-Assembler Stage for %s ---\n"
#define MSG_PREASSEMBLER_FAIL "Pre assembler FAILED for '%s'. Halting processing for this file.\n"
#define MSG_PREASSEMBLER_SUCCESS "Pre-assembler SUCCESS for '%s'. Output written to '%s'.\n"
#define MSG_FIRST_PASS_START "\n--- First-Pass Stage for %s ---\n"
#define MSG_FIRST_PASS_FAIL "First pass FAILED with %d error(s).\n"
#define MSG_FIRST_PASS_SUCCESS "First pass SUCCESS! No syntax errors detected.\n"
#define MSG_SECOND_PASS_START "\n--- Second-Pass Stage for %s ---\n"
#define MSG_SECOND_PASS_FAIL "Second pass FAILED with %d error(s).\n"
#define MSG_SECOND_PASS_SUCCESS "Second pass SUCCESS! No semantic errors detected.\n"
#define MSG_ASSEMBLY_FAIL "\nAssembly FAILED for '%s'. No output files were generated.\n"
#define MSG_ASSEMBLY_SUCCESS "\nAssembly completed successfully for '%s'.\n"


/*
 * Processes a single assembly source file through all stages of the assembler.
 * This function coordinates the entire workflow, including the pre assembler,
 * the first pass, and the second pass, for a given source file.
 * @param base_name The base name of the source file, without the .as extension.
 */
void process_file(const char *base_name);

#endif /* ASSEMBLER_H */
