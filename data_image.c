/* data_image.c
   Everything the assembler does with the directives that store data:
   .db, .dh, .dw and .asciz.

   The module checks that the operands of such a directive are written
   legally, and stores their bytes in the data image of the file. The first
   pass uses the number of bytes it returns to advance the data counter, and
   the second pass never touches this module again.

   Input : one directive line, from the index at which its operands begin.
   Output: the bytes are added to the image, and the number of bytes is
           returned, or a message that says what is wrong with the line.

   Assumptions: the name of the directive was already taken off the line by
   directive_kind, and the directive itself arrives as a Directive. The line ends
   with '\0', and may hold a '\r' before it. The sizes of the values and the
   order of the bytes come from the machine spec in the course booklet: one
   byte for .db, two for .dh, four for .dw, and the least significant byte of
   a value is stored first. A source file is assumed to store no more than
   MAX_DATA_BYTES bytes of data.

   Every value must fit the signed range of its directive in two's
   complement, which the booklet asks for on page 33. The example on that
   same page, ".dh 0, -60431, 1700, 3, -1", is taken to be an error in the
   booklet: -60431 needs seventeen bits and cannot be held in two bytes,
   and so this assembler reports it. */

#include <ctype.h>
#include <stddef.h>
#include <limits.h>
#include "line_parser.h"
#include "data_image.h"

#define COMMA_CHAR ','
#define QUOTE_CHAR '"'
#define DB_SIZE 1 /* .db keeps one byte per value */
#define DH_SIZE 2 /* .dh keeps two bytes per value */
#define DW_SIZE 4 /* .dw keeps four bytes per value */
#define BITS_IN_BYTE 8
#define DB_MIN_VALUE (-128L)
#define DB_MAX_VALUE 127L
#define DH_MIN_VALUE (-32768L)
#define DH_MAX_VALUE 32767L
#define DW_MIN_VALUE (-2147483647L - 1L)
#define DW_MAX_VALUE 2147483647L
#define ONE_BYTE_MASK 255UL

/* Empties a data image, before a new source file is read. */
void clear_data_image(Data_image *image)
{
  image->count = 0;
}

/* Reads one legal number and moves pos past it. A legal number is an optional
   sign and then decimal digits, and only a separator may touch it, so that
   6.5 is refused as well. A number too large to hold is reported through the
   value, which is then outside every legal range.
   receives: the line, the address of the index, and the address of the value.
   returns : 1 when a legal number was read, 0 when it was not. */
static int read_number(const char *line, int *pos, long *value)
{
  int digits;
  int negative;
  int too_large;
  long number;

  negative = 0;
  if (line[*pos] == '+' || line[*pos] == '-')
    {
      negative = (line[*pos] == '-');
      (*pos)++;
    }

  digits = 0;
  number = 0;
  too_large = 0;
  while (isdigit((unsigned char)line[*pos]))
    {
      /* the test is made before the multiplication, so that the value itself
         never runs over the largest long the machine can hold */
      if (number > (LONG_MAX - (line[*pos] - '0')) / 10)
        {
          too_large = 1;
        }
      else
        {
          number = number * 10 + (line[*pos] - '0');
        }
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

  if (too_large)
    {
      *value = LONG_MAX; /* outside every range, so the size test refuses it */
      return 1;
    }
  if (negative)
    {
      number = -number;
    }
  *value = number;
  return 1;
}

/* Tells whether a value fits in the number of bytes a directive gives it.
   receives: the value, and the size of one value in bytes.
   returns : 1 when it fits, 0 when it does not. */
static int value_fits(long value, int value_size)
{
  if (value_size == DB_SIZE)
    {
      return value >= DB_MIN_VALUE && value <= DB_MAX_VALUE;
    }
  if (value_size == DH_SIZE)
    {
      return value >= DH_MIN_VALUE && value <= DH_MAX_VALUE;
    }
  return value >= DW_MIN_VALUE && value <= DW_MAX_VALUE;
}

/* Stores one value in the image, least significant byte first.
   receives: the image, the value, and the size of one value in bytes.
   returns : 1 when it was stored, 0 when the image is full.
   algorithm: the value is read as an unsigned pattern, so that shifting a
             negative number is not left to the machine to decide. */
static int store_value(Data_image *image, long value, int value_size)
{
  unsigned long bits;
  int i;

  if (image->count + value_size > MAX_DATA_BYTES)
    {
      return 0;
    }

  bits = (unsigned long)value;
  for (i = 0; i < value_size; i++)
    {
      image->bytes[image->count] =
          (unsigned char)((bits >> (BITS_IN_BYTE * i)) & ONE_BYTE_MASK);
      image->count++;
    }
  return 1;
}

/* Stores the values of .db, .dh or .dw. A number and a comma are expected one
   after the other, which refuses a double comma and a comma at either end as
   well.
   receives: the line, the index of the operands, the size of one value, the
             image, and the address of a pointer for a message.
   returns : the number of bytes stored, or zero on an error. */
static int store_number_data(const char *line, int pos, int value_size,
                             Data_image *image, const char **message)
{
  long value;
  int count;

  count = 0;
  for (;;)
    {
      pos += skip_white(line + pos);
      if (!read_number(line, &pos, &value))
        {
          *message = "an integer was expected here";
          return 0;
        }
      if (!value_fits(value, value_size))
        {
          *message = "the number does not fit the size of this directive";
          return 0;
        }
      if (!store_value(image, value, value_size))
        {
          *message = "the data image is full";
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

/* Stores the text of .asciz, one byte per character and a closing zero.
   receives: the line, the index of the operand, the image, and the address of
             a pointer for a message.
   returns : the number of bytes stored, or zero on an error. */
static int store_asciz_data(const char *line, int pos, Data_image *image,
                            const char **message)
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
      if (!store_value(image, (long)line[pos], DB_SIZE))
        {
          *message = "the data image is full";
          return 0;
        }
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

  if (!store_value(image, 0L, DB_SIZE))
    {
      *message = "the data image is full";
      return 0;
    }
  return length + 1; /* one more byte for the closing zero */
}

/* Stores the values of a data directive and checks its operands. */
int store_data(Directive dir, const char *line, int pos,
               Data_image *image, const char **message)
{
  int before;
  int stored;

  *message = NULL;
  before = image->count;

  if (dir == DIR_DB)
    {
      stored = store_number_data(line, pos, DB_SIZE, image, message);
    }
  else if (dir == DIR_DH)
    {
      stored = store_number_data(line, pos, DH_SIZE, image, message);
    }
  else if (dir == DIR_DW)
    {
      stored = store_number_data(line, pos, DW_SIZE, image, message);
    }
  else
    {
      stored = store_asciz_data(line, pos, image, message);
    }

  /* a line that holds an error stores nothing at all */
  if (stored == 0)
    {
      image->count = before;
    }
  return stored;
}
