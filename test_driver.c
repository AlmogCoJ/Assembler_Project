/* Temporary test program for the first-pass helpers. */

#include <stdio.h>
#include <string.h>
#include "line_parser.h"
#include "data_image.h"
#include "symbol_table.h"

#define MAX_LINE 83        /* 80 characters + optional '\r' + '\n' + '\0' */
#define IC_START 100       /* the address the code image is loaded at */
#define INSTRUCTION_SIZE 4 /* every instruction of this machine takes 4 bytes */
#define EXTERN_DIRECTIVE "extern"
#define ENTRY_DIRECTIVE "entry"

int main(int argc, char *argv[])
{
  FILE *input;   /* the source file being read */
  Symbol *table; /* head of the symbol table, empty while it is NULL */
  char line[MAX_LINE];
  char label[MAX_LABEL_LENGTH + 1]; /* the label of the current line */
  Line_kind kind;                   /* the kind of the current line */
  int line_number;                  /* for the messages, counts from one */
  int rest;                         /* where the statement begins */
  int ic;                           /* instruction counter */
  int dc;                           /* data counter */
  int added;                        /* did the symbol enter the table */
  const char *message; /* why a label was refused, NULL when it is legal */
  Symbol *symbol;                   /* an existing symbol, if found */
  char directive[MAX_DIRECTIVE_LENGTH + 1];
  char operand[MAX_LABEL_LENGTH + 2];
  int after;                         /* where the operands begin */
  int size;       /* how many bytes a data directive stores */
  int is_data;    /* is the current line a data directive */
  int data_error; /* did the data directive hold an error */
  Data_image image; /* the bytes the data directives of this file store */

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
      rest = find_label(line, label);
      kind = classify_line(line + rest);

      printf("line %2d: %-12s", line_number, kind_name(kind));
      if (label[0] != '\0')
        {
          printf("label=%s", label);
        }
      printf("\n");

      /* the name of the directive decides whether the line stores data, and
         a label is only meaningful on a data line or on an instruction */
      is_data = 0;
      data_error = 0;
      size = 0;
      after = 0;
      directive[0] = '\0';
      if (kind == LINE_DIRECTIVE)
        {
          after = directive_name(line + rest, directive);
          size = store_data(directive, line + rest, after, &image,
                            &message);
          if (message != NULL)
            {
              printf("line %d: .%s: %s\n", line_number, directive, message);
              data_error = 1;
            }
          else if (size > 0)
            {
              is_data = 1;
            }
        }

      /* A label receives the current value of IC or DC. */
      if (label[0] != '\0')
        {
          added = 1;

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

          if (!added)
            {
              printf("Failed to get memory for the symbol table\n");
              free_symbols(table);
              fclose(input);
              return 1;
            }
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

      /* the directives that store no data. .entry is left to the second pass */
      if (kind == LINE_DIRECTIVE && !is_data && !data_error)
        {
          if (strcmp(directive, EXTERN_DIRECTIVE) == 0)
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
                  else if (symbol == NULL &&
                           !add_symbol(&table, operand, 0, SYMBOL_EXTERNAL))
                    {
                      printf("Failed to get memory for the symbol table\n");
                      free_symbols(table);
                      fclose(input);
                      return 1;
                    }
                }
            }
          else if (strcmp(directive, ENTRY_DIRECTIVE) != 0)
            {
              printf("line %d: .%s: unknown directive\n",
                     line_number, directive);
            }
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
