/* Temporary test program for the first-pass helpers. It is not a part of the
   submitted assembler, where the real main lives in assembler.c. */

#include <stdio.h>
#include "symbol_table.h"
#include "line_parser.h"
#include "data_image.h"

#define MAX_LINE 83        /* 80 characters of source, which is the limit the
                              booklet sets, plus an optional '\r', the '\n'
                              and the '\0' */
#define IC_START 100       /* the address the code image is loaded at */
#define INSTRUCTION_SIZE 4 /* every instruction of this machine takes 4 bytes */

int main(int argc, char *argv[])
{
  FILE *input;
  Symbol *table;   /* head of the symbol table, empty while it is NULL */
  Data_image image; /* the bytes the data directives of this file store */
  char line[MAX_LINE];
  char label[MAX_LABEL_LENGTH + 1]; /* the label of the current line */
  char operand[MAX_LABEL_LENGTH + 2]; /* the operand of .extern */
  Line_kind kind;      /* the kind of the current line */
  Directive dir;       /* which directive, when the line holds one */
  Symbol *symbol;      /* an existing symbol, if one was found */
  const char *message; /* why something was refused, NULL when it is legal */
  int line_number;     /* for the messages, counts from one */
  int rest;            /* where the statement begins, after the label */
  int after;           /* where the operands of the directive begin */
  int size;            /* how many bytes a data directive stored */
  int ic;              /* instruction counter */
  int dc;              /* data counter */
  int is_data;         /* does the current line store data */
  int added;           /* did the symbol enter the table */

  if (argc < 2)
    {
      printf("There was no input file\n");
      return 1;
    }

  input = fopen(argv[1], "r");
  if (input == NULL)
    {
      printf("Failed to open file %s\n", argv[1]);
      return 1;
    }

  table = NULL;
  ic = IC_START;
  dc = 0;
  clear_data_image(&image);
  line_number = 0;

  while (fgets(line, MAX_LINE, input) != NULL)
    {
      line_number++;

      /* the booklet checks for a comment or an empty line first. a label
         is looked for only on a line that actually holds a statement, so
         a ';' line that happens to hold a ':' is not read as a label */
      kind = classify_line(line);
      rest = 0;
      label[0] = '\0';
      if (kind != LINE_COMMENT && kind != LINE_BLANK)
        {
          rest = find_label(line, label);
          kind = classify_line(line + rest);
        }

      printf("line %2d: %-12s%s\n", line_number, kind_name(kind), label);

      /* which directive it is decides whether the line stores data, and a
         label is only meaningful on a data line or on an instruction */
      is_data = 0;
      size = 0;
      after = 0;
      added = 1;

      if (kind == LINE_DIRECTIVE)
        {
          if (!directive_kind(line + rest, &after, &dir))
            {
              printf("line %d: unknown directive\n", line_number);
            }
          else if (dir == DIR_EXTERN)
            {
              if (!single_operand(line + rest, after, operand))
                {
                  printf("line %d: .extern expects one label name\n",
                         line_number);
                }
              else if (!valid_label_name(operand, &message))
                {
                  printf("line %d: %s: %s\n", line_number, operand, message);
                }
              else
                {
                  symbol = find_symbol(table, operand);
                  if (symbol != NULL && symbol->kind != SYMBOL_EXTERNAL)
                    {
                      printf("line %d: %s: the symbol is already defined "
                             "in this file\n", line_number, operand);
                    }
                  else if (symbol == NULL)
                    {
                      added = add_symbol(&table, operand, 0, SYMBOL_EXTERNAL);
                    }
                }
            }
          else if (dir != DIR_ENTRY)
            {
              size = store_data(dir, line + rest, after, &image, &message);
              if (message != NULL)
                {
                  printf("line %d: %s\n", line_number, message);
                }
              else
                {
                  is_data = 1;
                }
            }
          /* DIR_ENTRY stores nothing. the second pass marks the symbol */
        }

      /* a label receives the counter of the image its line belongs to */
      if (added && label[0] != '\0')
        {
          if (!valid_label_name(label, &message))
            {
              printf("line %d: %s: %s\n", line_number, label, message);
            }
          else if (find_symbol(table, label) != NULL)
            {
              printf("line %d: %s: the label is already defined\n",
                     line_number, label);
            }
          else if (kind == LINE_INSTRUCTION)
            {
              added = add_symbol(&table, label, ic, SYMBOL_CODE);
            }
          else if (is_data)
            {
              added = add_symbol(&table, label, dc, SYMBOL_DATA);
            }
        }

      if (!added)
        {
          printf("Failed to get memory for the symbol table\n");
          free_symbols(table);
          fclose(input);
          return 1;
        }

      /* the counters move only after the label was written down */
      if (kind == LINE_INSTRUCTION)
        {
          ic += INSTRUCTION_SIZE;
        }
      if (is_data)
        {
          dc += size;
        }
    }

  update_data_symbols(table, ic);

  printf("\nICF = %d   DCF = %d   (image holds %d bytes)\n\n",
         ic, dc, image.count);
  print_symbols(table);

  free_symbols(table);
  fclose(input);
  return 0;
}
