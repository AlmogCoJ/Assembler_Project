#ifndef FIRST_PASS_H
#define FIRST_PASS_H

#include "symbol_table.h"

typedef enum /* the kinds of source lines the first pass recognizes */
{
  LINE_BLANK,      /* empty line, or only spaces and tabs */
  LINE_COMMENT,    /* first non white character is ';' */
  LINE_DIRECTIVE,  /* first non white character is '.' */
  LINE_INSTRUCTION /* anything else */
}Line_kind;

/*-----prototypes---------*/

/* Skips the spaces and the tabs that open a line.
   receives: a source line. must not be NULL.
   returns : the index of the first character that is neither a space nor a 
             tab. a line that holds only white space returns the index of
             the character that ends it, so the returned index is always
             inside the line. */
int skip_white(const char *line);

/* Takes the label definition off the front of a line, if there is one.
   receives: a source line, and a buffer that receives the name of the
             label. the buffer must hold at least MAX_LABEL_LENGTH + 1
             characters. neither may be NULL.
   returns : the index at which the rest of the statement begins, that is
             the first character after the ':'. when the line defines no
             label, zero is returned and the buffer is left empty, so the
             caller can always test the buffer to learn whether a label was
             found. the ':' is not part of the name. */
int find_label(const char *line, char *name);

/* Tells which of the four kinds of statement a line holds.
   receives: a source line. must not be NULL. a label definition is not
             skipped here, so a line that opens with one has to be passed
             from the index that find_label returned.
   returns : the kind of the line - blank, comment, directive or
             instruction. */
Line_kind classify_line(const char *line);

/* Returns a printable name for a line kind. used for testing only.
   receives: a line kind.
   returns : a pointer to a constant string, which must not be changed. */
const char *kind_name(Line_kind kind);

#endif
