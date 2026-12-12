/* line_parser.h
The header file of line_parser
This module identifies the kind of line, extracts a label if the line starts
with one, and recognizes supported directives.
 */
   
#ifndef LINE_PARSER_H
#define LINE_PARSER_H

#include <stdio.h>
#include "symbol_table.h"

#define MAX_SOURCE_CHARS 80
#define MAX_LINE 82

/* The possible kinds of source lines. */
typedef enum
{
  LINE_BLANK,
  LINE_COMMENT,
  LINE_DIRECTIVE,
  LINE_INSTRUCTION
} Line_kind;

/* The directives supported by the assembler.
   Keep this order the same as the names array in line_parser.c. */
typedef enum
{
  DIR_DB,
  DIR_DH,
  DIR_DW,
  DIR_ASCIZ,
  DIR_ENTRY,
  DIR_EXTERN
} Directive;

/* Returns 1 for a space or tab, otherwise 0. */
int is_white(char ch);

/* Returns 1 when the character ends a line, otherwise 0. */
int is_line_end(char ch);

/* Returns the position after the spaces and tabs. */
int skip_white(const char *line);

/* Copies a label from the start of the line into name.
   name must have room for MAX_LABEL_LENGTH + 2 characters.
   Returns the position after ':', or 0 if there is no label. */
int find_label(const char *line, char *name);

/* Checks if the line is blank, a comment, a directive or an instruction. */
Line_kind classify_line(const char *line);

/* Finds the directive and the position where its operands begin.
   Returns 1 for a known directive, otherwise 0. */
int directive_kind(const char *line, int *operands_at, Directive *dir);

/* Reads exactly one operand from the line.
   word must have room for MAX_LABEL_LENGTH + 2 characters.
   Returns 1 if it is valid, otherwise 0. */
int single_operand(const char *line, int pos, char *word);


#endif
