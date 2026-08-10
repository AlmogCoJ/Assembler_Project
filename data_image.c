/* data_image.c
   Everything the assembler does with the directives that store data:
   .db, .dh, .dw and .asciz.

   For now the module only measures how much memory such a directive takes,
   and checks that its operands are written legally, so that the first pass
   can advance the data counter and report a bad line. Later it will also
   hold the bytes themselves, in the order the machine expects them.

   Input : one directive line, from the index at which its operands begin.
   Output: the number of bytes the directive stores, or an error message.

   Assumptions: the name of the directive was already taken off the line by
   directive_name, so it arrives here without its leading dot. The line ends
   with '\0', and may hold a '\r' before it. The sizes of the values come
   from the machine spec in the course booklet: one byte for .db, two for
   .dh and four for .dw. */

#include <ctype.h>
#include <string.h>
#include "line_parser.h"
#include "data_image.h"

#define COMMA_CHAR ','
#define QUOTE_CHAR '"'
#define DB_SIZE 1 /* .db keeps one byte per value */
#define DH_SIZE 2 /* .dh keeps two bytes per value */
#define DW_SIZE 4 /* .dw keeps four bytes per value */

/* Reads one legal number and moves pos past it. A legal number is an optional
   sign and then decimal digits, and only a separator may touch it, so that
   6.5 is refused as well.
   receives: the line, and the address of the index to read from.
   returns : 1 when a legal number was read, 0 when it was not. */
static int read_number(const char *line, int *pos)
{
  int digits;

  if (line[*pos] == '+' || line[*pos] == '-')
    {
      (*pos)++;
    }

  digits = 0;
  while (isdigit((unsigned char)line[*pos]))
    {
      (*pos)++;
      digits++;
    }
  if (digits == 0)
    {
      return 0;
    }
  if (!is_white(line[*pos]) && line[*pos] != COMMA_CHAR &&
      !is_line_end(line[*pos]))
    {
      return 0;
    }
  return 1;
}

/* Counts the bytes of .db, .dh or .dw. A number and a comma are expected one
   after the other, which refuses a double comma and a comma at either end as
   well.
   receives: the line, the index where the operands begin, the size of one
             value in bytes, and the address of a pointer for a message.
   returns : the total number of bytes, or zero on an error. */
static int count_number_data(const char *line, int pos, int value_size,
                             const char **message)
{
  int count;

  count = 0;
  for (;;)
    {
      pos += skip_white(line + pos);
      if (!read_number(line, &pos))
        {
          *message = "an integer was expected here";
          return 0;
        }
      count++;

      pos += skip_white(line + pos);
      if (is_line_end(line[pos]))
        {
          return count * value_size;
        }
      if (line[pos] != COMMA_CHAR)
        {
          *message = "a comma was expected between the numbers";
          return 0;
        }
      pos++;
    }
}

/* Counts the bytes of .asciz, the text itself and its closing zero.
   receives: the line, the index where the operand begins, and the address of
             a pointer for a message.
   returns : the number of bytes, or zero on an error. */
static int count_asciz_data(const char *line, int pos, const char **message)
{
  int length;

  pos += skip_white(line + pos);
  if (line[pos] != QUOTE_CHAR)
    {
      *message = "the text must open with a quotation mark";
      return 0;
    }
  pos++;

  length = 0;
  while (line[pos] != QUOTE_CHAR && !is_line_end(line[pos]))
    {
      length++;
      pos++;
    }
  if (line[pos] != QUOTE_CHAR)
    {
      *message = "the text was not closed";
      return 0;
    }
  pos++;

  pos += skip_white(line + pos);
  if (!is_line_end(line[pos]))
    {
      *message = "there is text after the string";
      return 0;
    }
  return length + 1; /* one more byte for the closing zero */
}

/* Counts the memory a data directive takes, and checks its operands. */
int count_data(const char *name, const char *line, int pos,
               const char **message)
{
  *message = NULL;

  if (strcmp(name, "db") == 0)
    {
      return count_number_data(line, pos, DB_SIZE, message);
    }
  if (strcmp(name, "dh") == 0)
    {
      return count_number_data(line, pos, DH_SIZE, message);
    }
  if (strcmp(name, "dw") == 0)
    {
      return count_number_data(line, pos, DW_SIZE, message);
    }
  if (strcmp(name, "asciz") == 0)
    {
      return count_asciz_data(line, pos, message);
    }
  return 0; /* not a data directive, and the message stays NULL */
}
