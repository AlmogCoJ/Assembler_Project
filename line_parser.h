#ifndef LINE_PARSER_H
#define LINE_PARSER_H

#include "symbol_table.h"

#define MAX_DIRECTIVE_LENGTH 7 /* extern is the longest name, six letters,
                                  and one more so that a longer name cannot
                                  be cut into a legal one */

typedef enum
{
  LINE_BLANK,      /* empty line, or only spaces and tabs */
  LINE_COMMENT,    /* first non white character is ';' */
  LINE_DIRECTIVE,  /* first non white character is '.' */
  LINE_INSTRUCTION /* anything else */
}Line_kind;

/* Tells whether a character is a space or a tab.
   receives: one character.
   returns : 1 when it is white space inside a line, 0 when it is not. */
int is_white(char ch);

/* Tells whether a character ends the line.
   receives: one character.
   returns : 1 for '\n', '\r' and '\0', which all mean the line is over. */
int is_line_end(char ch);
/* Skips the spaces and tabs that open a line. */
int skip_white(const char *line);

/* Finds a label at the start of the line, if there is one. */
int find_label(const char *line, char *name);

/* Tells which kind of source line this is. */
Line_kind classify_line(const char *line);

/* Returns a printable name for a line kind. Used by the test driver. */
const char *kind_name(Line_kind kind);

/* Copies the directive name without the leading dot. */
int directive_name(const char *line, char *name);

/* Reads one word operand from a directive line. */
int single_operand(const char *line, int pos, char *word);

#endif
