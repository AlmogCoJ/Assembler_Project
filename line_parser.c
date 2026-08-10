/* line_parser.c
   Helpers for the first pass of the assembler. The full pass will use these
   functions to read labels, directives and line kinds from the .am file. */

#include <ctype.h>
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
#define NO_DIRECTIVE 0


int is_white(char ch)
{
  return ch == SPACE_CHAR || ch == TAB_CHAR;
}

int is_line_end(char ch)
{
  return ch == NEWLINE_CHAR || ch == CARRIAGE_RETURN_CHAR || ch == STR_END;
}

/* Skip spaces and tabs at the start of a line. */
int skip_white(const char *line)
{
  int i;

  i = 0;
  while (is_white(line[i]))
    {
      i++;
    }
  return i;
}

/* Copy a label from the start of the line, if one exists. */
int find_label(const char *line, char *name)
{
  int start;
  int pos;
  int length;

  name[0] = STR_END;

  start = skip_white(line);
  pos = start;

  while (line[pos] != LABEL_END_CHAR && !is_white(line[pos]) &&
         !is_line_end(line[pos]))
    {
      pos++;
    }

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

  strncpy(name, line + start, length);
  name[length] = STR_END;

  return pos + 1;
}

/* Decide whether a line is blank, comment, directive or instruction. */
Line_kind classify_line(const char *line)
{
  int pos;
  char first;

  pos = skip_white(line);
  first = line[pos];

  if (is_line_end(first))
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

/* Copy a directive name without its leading dot. */
int directive_name(const char *line, char *name)
{
  int pos;
  int length;

  name[0] = STR_END;

  pos = skip_white(line);
  if (line[pos] != DIRECTIVE_CHAR)
    {
      return NO_DIRECTIVE;
    }
  pos++;

  length = 0;
  while (!is_white(line[pos]) && !is_line_end(line[pos]))
    {
      if (length < MAX_DIRECTIVE_LENGTH)
        {
          name[length] = line[pos];
          length++;
        }
      pos++;
    }
  name[length] = STR_END;

  return pos;
}

/* Read one word operand, used for directives like .extern. */
int single_operand(const char *line, int pos, char *word)
{
  int length;

  word[0] = STR_END;

  pos += skip_white(line + pos);

  length = 0;
  while (!is_white(line[pos]) && !is_line_end(line[pos]))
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
  if (!is_line_end(line[pos]))
    {
      return 0;
    }
  return 1;
}


/* A printable name for test output. */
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
