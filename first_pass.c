/* first_pass.c
   The first pass over an expanded assembler source file.

   The pass builds the symbol table, stores the data image and calculates ICF
   and DCF. Instruction encoding will be connected later, when the instruction
   table module is ready. Until then each instruction line advances IC by four
   bytes, which is the size of every instruction in the booklet. */

#include <stdio.h>
#include "first_pass.h"
#include "line_parser.h"

#define MAX_SOURCE_CHARS 80
#define PASS_CLEAN 0
#define PASS_ERROR 1

/* Tells whether the physical source line is longer than the booklet allows. */
static int line_too_long(const char *line)
{
  int length;

  length = 0;
  while (!is_line_end(line[length]))
    {
      length++;
    }
  return length > MAX_SOURCE_CHARS;
}

/* Tells whether fgets stopped before reading the whole physical line. */
static int line_was_cut(const char *line)
{
  int i;

  i = 0;
  while (line[i] != '\0')
    {
      if (line[i] == '\n' || line[i] == '\r')
        {
          return 0;
        }
      i++;
    }
  return i == FIRST_PASS_MAX_LINE - 1;
}

/* Discards the rest of a source line that was too long for the buffer. */
static void skip_line_rest(FILE *input, const char *line)
{
  int ch;

  if (!line_was_cut(line))
    {
      return;
    }

  do
    {
      ch = fgetc(input);
    }
  while (ch != '\n' && ch != EOF);
}

/* Adds the operand of .extern to the symbol table. */
static int handle_extern(Symbol **table, const char *line, int after,
                         int line_number, int *had_error)
{
  char operand[MAX_LABEL_LENGTH + 2];
  const char *message;
  Symbol *symbol;

  if (!single_operand(line, after, operand))
    {
      printf("line %d: .extern expects one label name\n", line_number);
      *had_error = PASS_ERROR;
      return 1;
    }

  if (!valid_label_name(operand, &message))
    {
      printf("line %d: %s: %s\n", line_number, operand, message);
      *had_error = PASS_ERROR;
      return 1;
    }

  symbol = find_symbol(*table, operand);
  if (symbol != NULL && symbol->kind != SYMBOL_EXTERNAL)
    {
      printf("line %d: %s: the symbol is already defined in this file\n",
             line_number, operand);
      *had_error = PASS_ERROR;
      return 1;
    }

  if (symbol == NULL && !add_symbol(table, operand, 0, SYMBOL_EXTERNAL))
    {
      printf("line %d: failed to allocate the symbol table\n", line_number);
      return 0;
    }
  return 1;
}

/* Adds a label definition with the value of the counter it belongs to. */
static int add_label(Symbol **table, const char *label, Line_kind kind,
                     int is_data, int ic, int dc, int line_number,
                     int *had_error)
{
  const char *message;

  if (!valid_label_name(label, &message))
    {
      printf("line %d: %s: %s\n", line_number, label, message);
      *had_error = PASS_ERROR;
      return 1;
    }

  if (find_symbol(*table, label) != NULL)
    {
      printf("line %d: %s: the label is already defined\n",
             line_number, label);
      *had_error = PASS_ERROR;
      return 1;
    }

  if (kind == LINE_INSTRUCTION)
    {
      if (!add_symbol(table, label, ic, SYMBOL_CODE))
        {
          printf("line %d: failed to allocate the symbol table\n",
                 line_number);
          return 0;
        }
    }
  else if (is_data)
    {
      if (!add_symbol(table, label, dc, SYMBOL_DATA))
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
      *had_error = PASS_ERROR;
    }

  return 1;
}

/* Runs the first pass on one expanded source file. */
int first_pass(FILE *input, Symbol **table, Data_image *image,
               int *icf, int *dcf)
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
  int ic;
  int dc;
  int is_data;
  int had_error;
  int has_label;

  *table = NULL;
  clear_data_image(image);
  ic = FIRST_PASS_IC_START;
  dc = 0;
  line_number = 0;
  had_error = PASS_CLEAN;

  while (fgets(line, FIRST_PASS_MAX_LINE, input) != NULL)
    {
      line_number++;

      if (line_too_long(line))
        {
          printf("line %d: line is longer than 80 characters\n",
                 line_number);
          had_error = PASS_ERROR;
          skip_line_rest(input, line);
          continue;
        }

      kind = classify_line(line);
      if (kind == LINE_BLANK || kind == LINE_COMMENT)
        {
          continue;
        }
      rest = find_label(line, label);
      has_label = (rest != 0);
      kind = classify_line(line + rest);
      is_data = 0;
      size = 0;
      after = 0;

      if (kind == LINE_DIRECTIVE)
        {
          if (!directive_kind(line + rest, &after, &dir))
            {
              printf("line %d: unknown directive\n", line_number);
              had_error = PASS_ERROR;
            }
          else if (dir == DIR_EXTERN)
            {
              if (!handle_extern(table, line + rest, after, line_number,
                                 &had_error))
                {
                  return PASS_ERROR;
                }
            }
                   else if (dir != DIR_ENTRY)
            {
              size = store_data(dir, line + rest, after, image, &message);
              if (message != NULL)
                {
                  printf("line %d: %s\n", line_number, message);
                  had_error = PASS_ERROR;
                }
              else
                {
                  is_data = 1;
                }
            }
          /* DIR_ENTRY stores nothing. the second pass marks the symbol */
        }

      if (has_label)
        {
          if (!add_label(table, label, kind, is_data, ic, dc, line_number,
                         &had_error))
            {
              return PASS_ERROR;
            }
        }

      /* the counters move only after the label was written down */
      if (kind == LINE_INSTRUCTION)
        {
          ic += FIRST_PASS_INSTRUCTION_SIZE;
        }
      if (is_data)
        {
          dc += size;
        }
    }

  update_data_symbols(*table, ic);
  *icf = ic;
  *dcf = dc;
  return had_error;
}
