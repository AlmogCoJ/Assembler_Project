/* first_pass.c
   The first pass of the assembler.

   Goal: to give every label of the source file the address it will hold in
   memory, so that the second pass can complete the machine code of every
   operand that names a label.

   How it is reached: the file is read once, from its first line to its
   last. Two counters follow the two images of memory. The instruction
   counter starts at 100, the address the code is loaded at, and grows by
   four after every instruction, because every instruction of this machine
   takes four bytes. The data counter starts at zero and grows by the size
   of the data a directive defines. A label that opens a line receives the
   value of the counter that matches the kind of the line, before that
   counter is advanced, and is entered into the symbol table.

   The module holds the parts of the pass that read a single line: the
   helper that skips white space, the one that takes a label definition off
   the front of a line, and the one that decides which of the four kinds of
   statement the line holds. The symbol table itself is a separate module.

   Input : one line of an expanded source file, an .am file, at a time.
   Output: the kind of the line, and the label it defines.

   Assumptions: the macros were already expanded, so no line of the input
   holds mcro or mcroend. Every line was read by fgets, and therefore ends
   with '\0'. A line is at most 80 characters long, not counting the '\n'.
   Labels are not checked for a legal name yet, only for a legal length. */

#include <string.h>
#include "first_pass.h"

#define SPACE_CHAR ' '
#define TAB_CHAR '\t'
#define NEWLINE_CHAR '\n'
#define STR_END '\0'
#define COMMENT_CHAR ';'
#define DIRECTIVE_CHAR '.'
#define LABEL_END_CHAR ':'
#define NO_LABEL 0

/* skip_white
   receives: a source line.
   returns : the index of the first character that is not a space or a tab.
             if the line holds only white space, the index of the character
             that ends the line is returned.
   algorithm: walks forward while the current character is a space or a
             tab. the '\0' that closes every line is neither, and therefore
             stops the walk in every case, which is why no length has to be
             checked. */
int skip_white(const char *line)
{
  int i;

  i = 0;
  while (line[i] == SPACE_CHAR || line[i] == TAB_CHAR)
    {
      i++;
    }
  return i;
}

/* find_label
   receives: a source line, and a buffer to copy the label name into.
             the buffer must hold at least MAX_LABEL_LENGTH + 1 characters.
   returns : the index where the rest of the line begins, that is the first
             character after the ':'. if the line has no label definition,
             NO_LABEL is returned and the buffer is left empty.
             the ':' itself is not copied, it only marks the end of the name.
   algorithm: walks over the first word of the line and stops on the first
             character that can close it. a ':' means the word is a label
             definition, anything else means the line defines no label. the
             buffer is emptied at the start, so that every way out of the
             function leaves it in a defined state. */
int find_label(const char *line, char *name)
{
  int start;
  int pos;
  int length;

  name[0] = STR_END;

  /* the label, if there is one, opens the line */
  start = skip_white(line);
  pos = start;

  /* walk forward until the ':' is found, or until the first word ends */
  while (line[pos] != LABEL_END_CHAR && line[pos] != SPACE_CHAR &&
         line[pos] != TAB_CHAR && line[pos] != NEWLINE_CHAR &&line[pos] != STR_END)
    {
      pos++;
    }

  /* the word ended before a ':' showed up, so this line defines no label */
  if (line[pos] != LABEL_END_CHAR)
    {
      return NO_LABEL;
    }

  length = pos - start;

  /* an empty name, or one that is too long, is reported when the name is
     checked. at this stage the line is treated as having no label. */
  if (length == 0 || length > MAX_LABEL_LENGTH)
    {
      return NO_LABEL;
    }
/* need to handle and print the error */
  strncpy(name, line + start, length);
  name[length] = STR_END;

  return pos + 1; /* the start of the line after the label*/
}

/* classify_line
   receives: a source line.
   returns : the kind of the line - blank, comment, directive or instruction.
             a label definition is not skipped here. to classify a line that
             opens with a label, pass the rest of the line as returned by
             find_label.
   algorithm: the white space that opens the line is skipped , because
             the booklet defines the kind of a line by its first character
             that is not white. the character that is found then decides,
             and an instruction is what remains when none of the three
             others matched. */
Line_kind classify_line(const char *line)
{
  int pos;
  char first;

  pos = skip_white(line);
  first = line[pos];


  if (first == STR_END || first == NEWLINE_CHAR) 
    {
      return LINE_BLANK;
    }
  if (first == COMMENT_CHAR) 
    {
      return LINE_COMMENT; /* its 1 from enum */
    }
  if (first == DIRECTIVE_CHAR) 
    {
      return LINE_DIRECTIVE; /* its 2 from enum */
    }
    return LINE_INSTRUCTION; 
}


/* kind_name
   receives: a line kind.
   returns : a printable name for that kind. used for testing only.
   algorithm: a switch over the four kinds. the last return guards against
             a value that is not one of them, which a cast could produce. */
const char *kind_name(Line_kind kind)
{
  if (kind == LINE_BLANK)
    {
      return "blank";
    }
  if (kind == LINE_COMMENT)
    {
      return "comment";
    }
  if (kind == LINE_DIRECTIVE)
    {
      return "directive";
    }
  return "instruction";
}
