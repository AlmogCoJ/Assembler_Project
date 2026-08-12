/* first_pass.c
   Goes over the .am file once and builds the symbol table and data image.
   The instruction part will be connected when Almog's module is ready. */

#include <stdio.h>
#include "first_pass.h"
#include "line_parser.h"

#define MAX_SOURCE_CHARS 80

/* Checks if the source line has more than 80 characters. */
static int line_too_long(const char *line)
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

/* Checks if fgets stopped before it reached the end of the line. */
static int line_was_cut(const char *line)
{
  int i;

  i = 0;
  while (line[i] != '\0')
    {
      if (line[i] == '\n')
        {
          return 0;
        }
      i++;
    }

  if (i == FIRST_PASS_MAX_LINE - 1)
    {
      return 1;
    }
  return 0;
}

/* Skips the part of a long line that did not fit in the buffer. */
static void skip_line_rest(FILE *input, const char *line)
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

/* Checks an .extern line and adds its symbol to the table. */
static int handle_extern(Symbol **table, const char *line, int after,
                         int line_number, int *error)
{
  char operand[MAX_LABEL_LENGTH + 2];
  const char *message;
  Symbol *symbol;

  if (single_operand(line, after, operand) == 0)
    {
      printf("line %d: .extern expects one label name\n", line_number);
      *error = 1;
      return 1;
    }

  if (valid_label_name(operand, &message) == 0)
    {
      printf("line %d: %s: %s\n", line_number, operand, message);
      *error = 1;
      return 1;
    }

  symbol = find_symbol(*table, operand);
  if (symbol != NULL && symbol->kind != SYMBOL_EXTERNAL)
    {
      printf("line %d: %s: the symbol is already defined in this file\n",
             line_number, operand);
      *error = 1;
      return 1;
    }

  /* Writing the same external symbol more than once is allowed. */
  if (symbol == NULL)
    {
      if (add_symbol(table, operand, 0, SYMBOL_EXTERNAL) == 0)
        {
          printf("line %d: failed to allocate the symbol table\n",
                 line_number);
          return 0;
        }
    }

  return 1;
}

/* Checks a label and adds it with the current IC or DC value. */
static int add_label(Symbol **table, const char *label, Line_kind kind,
                     int is_data, int IC, int DC, int line_number,
                     int *error)
{
  const char *message;

  if (valid_label_name(label, &message) == 0)
    {
      printf("line %d: %s: %s\n", line_number, label, message);
      *error = 1;
      return 1;
    }

  if (find_symbol(*table, label) != NULL)
    {
      printf("line %d: %s: the label is already defined\n",
             line_number, label);
      *error = 1;
      return 1;
    }

  if (kind == LINE_INSTRUCTION)
    {
      if (add_symbol(table, label, IC, SYMBOL_CODE) == 0)
        {
          printf("line %d: failed to allocate the symbol table\n",
                 line_number);
          return 0;
        }
    }
  else if (is_data == 1)
    {
      if (add_symbol(table, label, DC, SYMBOL_DATA) == 0)
        {
          printf("line %d: failed to allocate the symbol table\n",
                 line_number);
          return 0;
        }
    }
  else if (kind == LINE_BLANK || kind == LINE_COMMENT)
    {
      printf("line %d: %s: a label must be followed by a statement\n",
             line_number, label);
      *error = 1;
    }

  return 1;
}

/* Runs the first pass on one .am file. */
int first_pass(FILE *input, Symbol **table, Data_image *image,
               int *ICF, int *DCF)
{
  char line[FIRST_PASS_MAX_LINE];
  char label[MAX_LABEL_LENGTH + 2];
  Line_kind kind;
  Directive dir;
  const char *message;
  int line_number;
  int rest;
  int after;
  int size;
  int IC;
  int DC;
  int is_data;
  int error; /* 1 if an error was found, otherwise 0 */
  int has_label;

  *table = NULL;
  clear_data_image(image);
  IC = FIRST_PASS_IC_START;
  DC = 0;
  line_number = 0;
  error = 0;

  while (fgets(line, FIRST_PASS_MAX_LINE, input) != NULL)
    {
      line_number++;

      if (line_too_long(line) == 1)
        {
          printf("line %d: line is longer than 80 characters\n",
                 line_number);
          error = 1;
          skip_line_rest(input, line);
          continue;
        }

      /* Empty lines and comments do not affect the first pass. */
      if (kind == LINE_BLANK || kind == LINE_COMMENT)
        {
          continue;
        }
      kind = classify_line(line);

      rest = find_label(line, label);
      if (rest != 0)
        {
          has_label = 1;
        }
      else
        {
          has_label = 0;
        }

      kind = classify_line(line + rest);
      is_data = 0;
      size = 0;
      after = 0;
      message = NULL;

      if (kind == LINE_DIRECTIVE)
        {
          if (directive_kind(line + rest, &after, &dir) == 0)
            {
              printf("line %d: unknown directive\n", line_number);
              error = 1;
            }
          else if (dir == DIR_EXTERN)
            {
              if (handle_extern(table, line + rest, after, line_number,
                                &error) == 0)
                {
                  return 1;
                }
            }
          else if (dir == DIR_ENTRY)
            {
              /* .entry is handled in the second pass. */
            }
          else
            {
              size = store_data(dir, line + rest, after, image, &message);
              if (message != NULL)
                {
                  printf("line %d: %s\n", line_number, message);
                  error = 1;
                }
              else
                {
                  is_data = 1;
                }
            }
        }

      /* A label is saved only when it belongs to code or data. */
      if (has_label == 1 &&
          (kind == LINE_INSTRUCTION || is_data == 1 ||
           kind == LINE_BLANK || kind == LINE_COMMENT))
        {
          if (add_label(table, label, kind, is_data, IC, DC, line_number,
                        &error) == 0)
            {
              return 1;
            }
        }

      /* Save the label first, then move the correct counter. */
      if (kind == LINE_INSTRUCTION)
        {
          IC += FIRST_PASS_INSTRUCTION_SIZE;
        }
      if (is_data == 1)
        {
          DC += size;
        }
    }

  *ICF = IC;
  *DCF = DC;

  if (error == 1)
    {
      return 1;
    }

  update_data_symbols(*table, IC);
  return 0;
}
