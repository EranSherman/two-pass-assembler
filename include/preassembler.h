#ifndef PREASSEMBLER_H
#define PREASSEMBLER_H

#include "global.h"


/* The initial number of macros the program can store before needing to reallocate memory. */
#define INITIAL_MACRO_CAPACITY 10

/* The initial number of lines a single macro can store before needing to reallocate memory. */
#define INITIAL_LINES_CAPACITY 10

/* A placeholder string used in an error message when a macro is defined without a name. */
#define MACRO_DEFAULT_MISSING_NAME "(missing name)"


/*
 * This structure represents a single macro definition.
 */
typedef struct Macro {
    char name[MAX_LABEL_LEN];
    char **lines;
    int num_lines;
    int capacity;
    int start_line; /* This stores the line number where 'mcro' was declared, which helps in error reporting. */
} Macro;


/*
 * Runs the pre assembler pass to expand all macros from a source file.
 * It reads the input .as file, processes all 'mcro' and 'mcroend' definitions,
 * expands any macro calls, and writes the resulting code to a .am file.
 * @param src The path to the input source file .
 * @param dst The path where the output file will be created.
 * @return TRUE if the pre assembly completes successfully, FALSE if any errors occur.
 */
bool run_preassembler(const char *src, const char *dst);

/*
 * Frees all memory allocated for storing macro definitions.
 * This function should be called after processing each file to prevent memory leaks
 * by deallocating the global macro storage array and all of its contents.
 */
void free_macros(void);

/*
 * Initializes the global macro storage array for a new assembly process.
 * If any macros from a previous file exist in memory, this function will free them
 * before allocating a new, empty array.
 */
void init_macro_array(void);

/*
 * Resizes the global macros array when its capacity is reached.
 * This function typically doubles the allocated memory to accommodate more macro
 * definitions, allowing the pre-assembler to handle an arbitrary number of macros.
 */
void resize_macro_array(void);

/*
 * Adds a single line of code to a macro's body during its definition.
 * This function handles memory allocation for the new line and resizes the
 * macro's internal line storage if necessary.
 * @param macro A pointer to the Macro object being defined.
 * @param line The line of text to add to the macro's content.
 */
void add_macro_line(Macro *macro, const char *line);

/*
 * Resizes a specific macro's internal line storage array when its capacity is reached.
 * This allows a single macro to contain an arbitrarily large number of lines.
 * @param macro A pointer to the Macro object that needs more line capacity.
 */
void resize_macro_lines(Macro *macro);

/*
 * Searches the global storage for a macro by its name.
 * This is used to check for duplicate definitions and to retrieve a macro for expansion.
 * @param name The name of the macro to find.
 * @return A pointer to the corresponding Macro object if it exists, otherwise NULL.
 */
Macro *find_macro(const char *name);

#endif /* PREASSEMBLER_H */
