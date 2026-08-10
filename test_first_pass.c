/* test_first_pass.c
   A temporary driver, used only while the first pass is being built.

   Goal: to see, on a real source file, that the parts of the first pass
   that are already written behave as the course booklet expects.

   What it does: reads one source file line by line. For every line it
   prints the kind of statement it holds and the label it defines, if any,
   and it enters that label into the symbol table together with the value
   of the matching counter. When the file ends it prints the final value of
   IC and the whole table.

   Input : one file name on the command line.
   Output: the classification of every line, and the symbol table.

   Assumptions: the instruction counter starts at 100 and grows by four
   after every instruction line, as the machine of this project keeps every
   instruction in four bytes. The data counter is not advanced yet, because
   the size of a data directive is counted by a part that is not written,
   and therefore every data label still receives the value zero. The value
   of a data label also still misses the addition of ICF, which the first
   pass performs only after the whole file was read.

   This file is not a part of the submitted assembler. The real main of the
   project lives in assembler.c. */

#include <stdio.h>
#include "first_pass.h"

#define MAX_LINE 82        /* 80 characters of source + '\n' + '\0' */
#define IC_START 100       /* the address the code image is loaded at */
#define INSTRUCTION_SIZE 4 /* every instruction of this machine takes 4 bytes */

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

      /* a label on an instruction line receives IC, and on a data line it
         receives DC. the counter is read before it is advanced. */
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
          else if (kind == LINE_DIRECTIVE)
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

      if (kind == LINE_INSTRUCTION)
        {
          ic += INSTRUCTION_SIZE;
        }
    }

  printf("\nICF = %d\n\n", ic);
  print_symbols(table);

  free_symbols(table);
  fclose(input);
  return 0;
}
