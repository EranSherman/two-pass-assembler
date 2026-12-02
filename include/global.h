/*
 * This file defines constants, enums, and data structures that are used
 * throughout the entire assembler project.
 */

#ifndef GLOBAL_H
#define GLOBAL_H

#include <stddef.h>

/* Decorative Strings  */
#define DECORATION_LINE "========================================\n"
#define MSG_PROCESSING_FILE "Processing file: %s.as\n"

/* This is a simple boolean type used for TRUE/FALSE logic. */
typedef enum {
    FALSE = 0,
    TRUE = 1
} bool;

/* Architectural Constants  */
#define MAX_LINE_LEN 80
#define MAX_LABEL_LEN 31
#define MAX_FILENAME_LEN 256
#define IC_START_ADDRESS 100
#define MAX_DATA_IMAGE 1000
#define MAX_CODE_IMAGE 1000
#define MAX_SYMBOLS 200
#define MAX_EXTERNAL_REFS 200


/* This enum defines the codes for the different operand addressing modes. */
typedef enum {
    A_IMM = 0,
    A_DIR = 1,
    A_MAT = 2,
    A_REG = 3,
    A_NON = 4
} AddressingMode;

/* This enum defines the A,R,E flags used in machine code words. */
typedef enum {
    A_ABS = 0,
    A_EXTERN = 1,
    A_RELOC = 2
} ARE;

/* These are the bit shifts used for encoding the first word of an instruction. */
#define OPCODE_SHIFT 6
#define SRC_OPERAND_SHIFT 4
#define DST_OPERAND_SHIFT 2
#define SRC_REGISTER_SHIFT 6
#define DST_REGISTER_SHIFT 2

/* This enum lists the possible attributes for a symbol in the symbol table. */
typedef enum {
    SYM_CODE,
    SYM_DATA,
    SYM_EXTERN
} SymAttr;

/* This structure represents a single entry in the symbol table. */
typedef struct {
    char name[MAX_LABEL_LEN];
    size_t address;
    SymAttr attr;
    bool is_entry; /* This marks if a symbol is also an entry point. */
} Symbol;

/* This represents a 10 bit machine code word. */
typedef unsigned int Word;

/* This structure defines the properties of a single machine instruction. */
typedef struct {
    const char *name;
    int opcode;
    int operands;
    unsigned int src_mask;
    unsigned int dst_mask;
} OpDef;

/* Global Tables */
extern const OpDef op_table[];
extern const size_t OPC_COUNT;

#endif /* GLOBAL_H */
