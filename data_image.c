/* data_image.c
   Stores the data from .db, .dh, .dw and .asciz in the data image. */

#include <ctype.h>
#include <stddef.h>
#include <limits.h>
#include "line_parser.h"
#include "data_image.h"

/* Special characters that are used in data lines. */
#define COMMA_CHAR ','
#define QUOTE_CHAR '"'

/* Number of bytes used by each data type. */
#define DB_SIZE 1
#define DH_SIZE 2
#define DW_SIZE 4
#define BITS_IN_BYTE 8

/* Smallest and largest number for each data type.
L makes the numbers long, like the number variable below. */
#define DB_MIN_VALUE (-128L)
#define DB_MAX_VALUE 127L
#define DH_MIN_VALUE (-32768L)
#define DH_MAX_VALUE 32767L
#define DW_MIN_VALUE (-2147483647L - 1L)
#define DW_MAX_VALUE 2147483647L

/* 255 is 11111111 in binary, so this keeps only one byte.
 UL makes it unsigned long, like the bits variable below. */
#define ONE_BYTE_MASK 255UL

/* Makes the data image empty before reading a new file. */
void clear_data_image(Data_image *image)
{
  image->count = 0;
}

/* Reads one whole number from the line.
pos is a pointer because the caller needs its new place after the number.
value is a pointer because the function puts the number there.
The function returns 1 if it found a number, or 0 if it didnt. */
static int read_number(const char *line, int *pos, long *value)
{
  int digits;
  int negative;
  int too_large;
  long number;

  negative = 0;
  if (line[*pos] == '+' || line[*pos] == '-')
    {
      if (line[*pos] == '-')
        {
          negative = 1;
        }
      (*pos)++;
    }

  digits = 0;
  number = 0;
  too_large = 0;

  while (isdigit((unsigned char)line[*pos]) != 0)
    {
        /* Check before multiplying, so the value does not become too large. */
       
      /* Check before multiplying, so number does not overflow. */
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

  /* Only a space, comma or line ending may come after a number. */
  if (is_white(line[*pos]) == 0 && line[*pos] != COMMA_CHAR &&
      is_line_end(line[*pos]) == 0)
    {
      return 0;
    }

  if (too_large == 1)
    {
/* Too large to hold. LONG_MAX is returned so that value_fits rejects */
       *value = LONG_MAX;
      return 1;
    }

  if (negative == 1)
    {
      number = -number;
    }

  *value = number;
  return 1;
}

/* Checks if value can fit in 1, 2 or 4 bytes.
   value is long because .dw can hold large numbers.
   value_size is int because it only holds 1, 2 or 4. */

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

/* Store one value in the data image, one byte at a time. */
static int store_value(Data_image *image, long value, int value_size)
{
  unsigned long bits;
  int i;

  if (image->count + value_size > MAX_DATA_BYTES)
    {
      return 0;
    }

  /* Using unsigned makes shifting negative values well defined. */
  bits = (unsigned long)value;

  for (i = 0; i < value_size; i++)
    {
      image->bytes[image->count] =
          (unsigned char)((bits >> (BITS_IN_BYTE * i)) & ONE_BYTE_MASK);
      image->count++;
    }

  return 1;
}

/* Store the list of numbers from .db, .dh or .dw. */
static int store_number_data(const char *line, int pos, int value_size,
                             Data_image *image, const char **message)
{
  long value;
  int values_count;

  values_count = 0;

  while (1)
    {
      pos += skip_white(line + pos);

      if (read_number(line, &pos, &value) == 0)
        {
          *message = "an integer was expected here";
          return 0;
        }

      if (value_fits(value, value_size) == 0)
        {
          *message = "the number does not fit the size of this directive";
          return 0;
        }

      if (store_value(image, value, value_size) == 0)
        {
          *message = "the data image is full";
          return 0;
        }

      values_count++;
      pos += skip_white(line + pos);

      if (is_line_end(line[pos]) == 1)
        {
          return values_count * value_size;
        }

      if (line[pos] != COMMA_CHAR)
        {
          *message = "a comma was expected between the numbers";
          return 0;
        }

      pos++;
    }
}

/* Store the text from .asciz and add zero after its last character. */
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
  while (line[pos] != QUOTE_CHAR && is_line_end(line[pos]) == 0)
    {
       if (isprint((unsigned char)line[pos]) == 0)
      {
        *message = "the string may contain printable characters only";
        return 0;
      }

       
      if (store_value(image, (long)line[pos], DB_SIZE) == 0)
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
  if (is_line_end(line[pos]) == 0)
    {
      *message = "there is text after the string";
      return 0;
    }
   
   /* .asciz always adds one zero byte after the string. */
  if (store_value(image, 0L, DB_SIZE) == 0)
    {
      *message = "the data image is full";
      return 0;
    }

  return length + 1;
}

/* Checks and saves one data directive.
   dir says which directive was found.
   line and pos show where its data starts.
   message gets an error message if the data is not valid. */

int store_data(Directive dir, const char *line, int pos,Data_image *image, const char **message)
{
  int count_before;
  int stored;

  *message = NULL;
  count_before = image->count;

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

  /* If the line has an error, remove everything stored from this line. */
  if (stored == 0)
    {
      image->count = count_before;
    }

  return stored;
}
