/* line_parser.c
   Small functions that help read one line from the .am file. */

#include <string.h>
#include "line_parser.h"

#define SPACE_CHAR ' '
#define TAB_CHAR '\t'
#define NEWLINE_CHAR '\n'
#define CARRIAGE_RETURN_CHAR '\r'
#define STR_END '\0'
#define COMMENT_CHAR ';'
#define DIRECTIVE_CHAR '.'
#define LABEL_END_CHAR ':'
#define NO_LABEL 0

int is_white(char ch)
{
  if (ch == SPACE_CHAR || ch == TAB_CHAR)
    {
      return 1;
    }
  return 0;
}

int is_line_end(char ch)
{
  if (ch == NEWLINE_CHAR || ch == CARRIAGE_RETURN_CHAR || ch == STR_END)
    {
      return 1;
    }
  return 0;
}

/* Skips spaces and tabs and returns the next position. */
int skip_white(const char *line)
{
  int pos;

  pos = 0;
  while (is_white(line[pos]) == 1)
    {
      pos++;
    }
  return pos;
}

/* Finds a label at the start of a line and copies its name. */
int find_label(const char *line, char *name)
{
  int start;
  int pos;
  int length;
  int copy_length;

  name[0] = STR_END;
  start = skip_white(line);
  pos = start;

  while (line[pos] != LABEL_END_CHAR &&
         is_white(line[pos]) == 0 &&
         is_line_end(line[pos]) == 0)
    {
      pos++;
    }

  if (line[pos] != LABEL_END_CHAR)
    {
      return NO_LABEL;
    }

  length = pos - start;
  copy_length = length;

  /* One extra character is enough to notice that the label is too long. */
  if (copy_length > MAX_LABEL_LENGTH + 1)
    {
      copy_length = MAX_LABEL_LENGTH + 1;
    }

  strncpy(name, line + start, copy_length);
  name[copy_length] = STR_END;

  return pos + 1;
}

/* Checks what kind of line this is. */
Line_kind classify_line(const char *line)
{
  int pos;
  char first;

  pos = skip_white(line);
  first = line[pos];

  if (is_line_end(first) == 1)
    {
      return LINE_BLANK;
    }
  if (first == COMMENT_CHAR)
    {
      return LINE_COMMENT;
    }
  if (first == DIRECTIVE_CHAR)
    {
      return LINE_DIRECTIVE;
    }
  return LINE_INSTRUCTION;
}

/* Finds which directive appears at the start of the line. */
int directive_kind(const char *line, int *operands_at, Directive *dir)
{
  /* This order must stay the same as the Directive enum. */
  const char *names[] = {
    "db", "dh", "dw", "asciz", "entry", "extern", NULL
  };
  int pos;
  int length;
  int i;

  pos = skip_white(line);
  if (line[pos] != DIRECTIVE_CHAR)
    {
      return 0;
    }

  pos++; /* Skip the dot before the directive name. */

  for (i = 0; names[i] != NULL; i++)
    {
      length = (int)strlen(names[i]);

      if (strncmp(line + pos, names[i], length) == 0 &&
          (is_white(line[pos + length]) == 1 ||
           is_line_end(line[pos + length]) == 1))
        {
          *dir = (Directive)i;
          *operands_at = pos + length;
          return 1;
        }
    }

  return 0;
}

/* Reads one operand and makes sure there is nothing after it. */
int single_operand(const char *line, int pos, char *word)
{
  int length;

  word[0] = STR_END;
  pos += skip_white(line + pos);
  length = 0;

  while (is_white(line[pos]) == 0 && is_line_end(line[pos]) == 0)
    {
      if (length <= MAX_LABEL_LENGTH)
        {
          word[length] = line[pos];
          length++;
        }
      pos++;
    }

  word[length] = STR_END;

  if (length == 0)
    {
      return 0;
    }

  pos += skip_white(line + pos);
  if (is_line_end(line[pos]) == 0)
    {
      return 0;
    }

  return 1;
}


/* Checks if a source line has more than 80 characters. */
int line_too_long(const char *line)
{
  int length;

  length = 0;
  while (is_line_end(line[length]) == 0)
    {
      length++;
    }

  if (length > MAX_SOURCE_CHARS)
    {
      return 1;
    }
  return 0;
}

/* Checks if fgets stopped before reading the whole line. */
static int line_was_cut(const char *line)
{
  int pos;

  pos = 0;
  while (line[pos] != '\0')
    {
      if (line[pos] == '\n')
        {
          return 0;
        }
      pos++;
    }

  if (pos == FIRST_PASS_MAX_LINE - 1)
    {
      return 1;
    }
  return 0;
}

/* Throws away the part of a long line that did not fit in the buffer. */
void skip_line_rest(FILE *input, const char *line)
{
  int ch;

  if (line_was_cut(line) == 0)
    {
      return;
    }

  ch = fgetc(input);
  while (ch != '\n' && ch != EOF)
    {
      ch = fgetc(input);
    }
}

/* Copies the instruction name and returns the part after it. */
const char *instruction_operands(const char *line, char *name)
{
  int pos;
  int length;

  pos = skip_white(line);
  length = 0;

  while (is_white(line[pos]) == 0 && is_line_end(line[pos]) == 0)
    {
      if (length < MAX_LABEL_LENGTH)
        {
          name[length] = line[pos];
          length++;
        }
      pos++;
    }

  name[length] = '\0';
  return line + pos;
}
