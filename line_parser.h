#ifndef LINE_PARSER_H
#define LINE_PARSER_H

#include "symbol_table.h"

typedef enum /* possible kinds of lines in the source file */
{
  LINE_BLANK,      /* empty line, or only spaces and tabs */
  LINE_COMMENT,    /* first non white character is ';' */
  LINE_DIRECTIVE,  /* first non white character is '.' */
  LINE_INSTRUCTION /* anything else */
}Line_kind;

typedef enum /* the directives supported by the assembler */
{
  DIR_DB,     /* .db     one byte per number */
  DIR_DH,     /* .dh     two bytes per number */
  DIR_DW,     /* .dw     four bytes per number */
  DIR_ASCIZ,  /* .asciz  string plus '\0' */
  DIR_ENTRY,  /* .entry  handled in the second pass */
  DIR_EXTERN  /* .extern external symbol */
}Directive;

/*-----prototypes---------*/

/* Checks if the character is a space or a tab. */
int is_white(char ch);

/* Checks if the character is the end of the current line. */
int is_line_end(char ch);

/* Skips spaces and tabs at the start of a line.
   Returns the index of the first real character. */
int skip_white(const char *line);

/* Looks for a label at the start of the line.
   If a label is found, its name is copied into name and the function returns
   the index after the ':'.
   name should have room for MAX_LABEL_LENGTH + 2 chars, so a too-long label
   can still be checked later.
   If there is no label, name is emptied and 0 is returned. */
int find_label(const char *line, char *name);

/* Checks what kind of line this is: blank, comment, directive or instruction. */
Line_kind classify_line(const char *line);

/* Returns a simple text name for a line kind. Used only for tests. */
const char *kind_name(Line_kind kind);

/* Checks which directive appears in the line.
   If the directive is legal, dir gets its type and operands_at gets the index
   where the operands start.
   Returns 1 for a known directive, or 0 for an unknown directive. */
int directive_kind(const char *line, int *operands_at, Directive *dir);

/* Reads one operand from a directive line.
   Returns 1 only if exactly one word was found and nothing extra follows it. */
int single_operand(const char *line, int pos, char *word);

#endif
