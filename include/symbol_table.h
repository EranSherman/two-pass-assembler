#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include "global.h"

#define SYMBOL_NOT_FOUND -1
#define SYMBOL_TABLE_EMPTY 0


/*
 * Adds a new symbol to the table.
 * This function checks for duplicates and table capacity before adding.
 * @param label The name of the symbol to add.
 * @param addr The address associated with the symbol.
 * @param attr The attribute of the symbol.
 * @param err A pointer to an error counter, which is incremented on failure.
 * @param line_num The current line number, used for error reporting.
 * @return Returns TRUE on success, or FALSE if the symbol is a duplicate or the table is full.
 */
bool st_add(const char *label, size_t addr, SymAttr attr, int *err, int line_num);

/*
 * Looks up a symbol in the table by its name.
 * @param label The name of the symbol to find.
 * @return The integer index of the symbol in the table if found, otherwise SYMBOL_NOT_FOUND.
 */
int st_lookup(const char *label);

/*
 * Marks an existing symbol as an entry point.
 * This is called during the second pass when a .entry directive is encountered.
 * @param label The name of the symbol to mark as an entry point.
 * @param err A pointer to an error counter, which is incremented on failure.
 * @param line_num The current line number, for error reporting.
 */
void st_mark_entry(const char *label, int *err, int line_num);

/*
 * Shifts the addresses of all data symbols by a given offset.
 * This is a critical step performed at the end of the first pass to place the data
 * segment in memory immediately after the code segment.
 * @param ic_final The final length of the code segment, which is used as the offset.
 */
void st_shift_data(size_t ic_final);

/*
 * Clears the symbol table by resetting its counter.
 * This is necessary to ensure a clean state when processing multiple source files in a single run.
 */
void st_clear(void);

/*
 * Returns the total number of symbols currently stored in the table.
 * @return The current symbol count as a size_t.
 */
size_t st_count(void);

/*
 * Retrieves a read-only pointer to a symbol at a given index.
 * @param index The index of the symbol to retrieve.
 * @return A constant pointer to the Symbol struct, or NULL if the index is out of bounds.
 */
const Symbol *st_get(int index);

#endif /* SYMBOL_TABLE_H */
