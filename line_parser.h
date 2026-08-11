#ifndef LINE_PARSER_H
#define LINE_PARSER_H

#include "symbol_table.h"

typedef enum /* the kinds of source lines the first pass recognizes */
{
  LINE_BLANK,      /* empty line, or only spaces and tabs */
  LINE_COMMENT,    /* first non white character is ';' */
  LINE_DIRECTIVE,  /* first non white character is '.' */
  LINE_INSTRUCTION /* anything else */
}Line_kind;

typedef enum /* the six directives the language has */
{
  DIR_DB,     /* .db     one byte per value */
  DIR_DH,     /* .dh     two bytes per value */
  DIR_DW,     /* .dw     four bytes per value */
  DIR_ASCIZ,  /* .asciz  a string and a closing zero */
  DIR_ENTRY,  /* .entry  the second pass marks the symbol */
  DIR_EXTERN  /* .extern a symbol that lives in another source file */
}Directive;

/*-----prototypes---------*/

/* Tells whether a character is a space or a tab.
   receives: one character.
   returns : 1 when it is white space inside a line, 0 when it is not. */
int is_white(char ch);

/* Tells whether a character ends the line.
   receives: one character.
   returns : 1 for '\n', '\r' and '\0', which all mean the line is over. */
int is_line_end(char ch);

/* Skips the spaces and tabs that open a line.
   receives: a source line.
   returns : the index of the first character that is not a space or a tab. */
int skip_white(const char *line);

/* Takes a label definition off the front of a line.
   receives: a line, and a buffer of MAX_LABEL_LENGTH + 1 characters.
   returns : the index where the statement begins, or zero when there is no
             label, and then the buffer is left empty. */
int find_label(const char *line, char *name);

/* Tells which kind of statement a line holds.
   receives: a line, from the index that find_label returned.
   returns : LINE_BLANK, LINE_COMMENT, LINE_DIRECTIVE or LINE_INSTRUCTION. */
Line_kind classify_line(const char *line);

/* Returns a printable name for a line kind. used for testing only.
   receives: a line kind.
   returns : a constant string, which must not be changed. */
const char *kind_name(Line_kind kind);

/* Tells which directive a line holds.
   receives: a line that opens with a '.', the address of an index that
             receives where the operands begin, and the address of a
             Directive that receives which one it is.
   returns : 1 when the name is one of the six directives of the language,
             and 0 when it is not, which the caller reports as an unknown
             directive. on 0 neither of the two addresses is written. */
int directive_kind(const char *line, int *operands_at, Directive *dir);

/* Reads the single operand of a directive.
   receives: a line, the index to start at, and a buffer of
             MAX_LABEL_LENGTH + 2 characters.
   returns : 1 when exactly one word was found, 0 when none was found or
             when more text follows it. */
int single_operand(const char *line, int pos, char *word);

#endif
