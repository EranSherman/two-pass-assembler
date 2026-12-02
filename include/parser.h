/*
 * This file declares functions for parsing lines of assembly source code.
 * These helpers are used to identify labels, commands, operands, and comments.
 */
#ifndef PARSER_H
#define PARSER_H

#include "global.h"

/*
 * Checks if a line is blank or contains only a comment.
 * @param l The line string to check.
 * @return TRUE if the line is blank or a comment, FALSE otherwise.
 */
bool is_blank_or_comment(const char *l);

/*
 * Validates a label according to the language rules (alphanumeric, starts
 * with a letter, within max length).
 * @param s The label string to validate (without the colon).
 * @return TRUE if the label is valid, FALSE otherwise.
 */
bool is_valid_label(const char *s);

/*
 * Counts the number of commas in a string, correctly ignoring any commas
 * that appear inside double quotes.
 * @param s The string to scan.
 * @return The number of commas found.
 */
int count_commas(const char *s);

/*
 * Trims leading and trailing whitespace from a string, modifying it in place.
 * @param str The string to trim.
 * @return A pointer to the beginning of the trimmed string.
 */
char *trim_space(char *str);

/*
 * Parses a line into its optional label, first token (command/directive),
 * and the rest of the string (operands).
 * @param line The mutable string to parse.
 * @param label Output buffer for the label, if found.
 * @param first Output buffer for the first token, if found.
 * @param rest Output pointer that will be set to the start of the operands.
 * @return TRUE on successful parse.
 */
bool parse_line(char *line, char *label, char *first, char **rest);

/*
 * Skips whitespace characters in a string.
 * @param p Pointer to a character in a string.
 * @return Pointer to the first non-whitespace character.
 */
char *skip_ws(char *p);

#endif /* PARSER_H */
