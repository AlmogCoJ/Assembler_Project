/* Second_pass_ido_helper.c
Helper functions for the second pass.
This file handles one .entry directive, checks its label, finds it in the
symbol table, and marks it as entry.
 */

#include <stdio.h>
#include "symbol_table.h"
#include "line_parser.h"
#include "Second_pass_ido_helper.h"



/* Handles one .entry line. */
void handle_entry(Symbol *table, const char *line, int operands_at,
                         int line_number, int *error)
{
  char name[MAX_LABEL_LENGTH + 2]; /* The name after .entry. */
  const char *message;             /* Why the name is not legal. */
  Symbol *symbol;                  /* The symbol we find in the table. */

  /* Read one name and make sure there is no extra text. */
  if (single_operand(line, operands_at, name) == 0)
    {
      printf("Line %d: .entry needs one label name\n", line_number);
      *error = 1;
      return;
    } 

  /* Check that this is a legal label name. */
  if (valid_label_name(name, &message) == 0)
    {
      printf("Line %d: %s: %s\n", line_number, name, message);
      *error = 1;
      return;
    }

  /* The first pass should already have added this symbol. */
  symbol = find_symbol(table, name);

  if (symbol == NULL)
    {
      printf("Line %d: entry symbol %s was not defined\n",
             line_number, name);
      *error = 1;
      return;
    }

  /* A symbol cannot belong to this file and another file together. */
  if (symbol->kind == SYMBOL_EXTERNAL)
    {
      printf("Line %d: external symbol %s cannot be entry\n",
             line_number, name);
      *error = 1;
      return;
    }

  /* The symbol is legal and belongs to this file, so mark it as entry. */
  symbol->is_entry = 1;
}
