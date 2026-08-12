/* symbol_table.c
   Keeps the labels that were found in the source file.
   A linked list is used because the number of labels is not known in advance. */

#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "symbol_table.h"

/* Looks for a symbol by its name. */
Symbol *find_symbol(Symbol *head, const char *name)
{
  while (head != NULL)
    {
      if (strcmp(head->name, name) == 0)
        {
          return head;
        }
      head = head->next;
    }

  return NULL;
}

/* Adds a new symbol to the end of the table. */
int add_symbol(Symbol **head, const char *name, int value, Symbol_kind kind)
{
  Symbol *new_symbol;
  Symbol *last;

  new_symbol = malloc(sizeof(Symbol));
  if (new_symbol == NULL)
    {
      return 0;
    }

  strcpy(new_symbol->name, name);
  new_symbol->value = value;
  new_symbol->kind = kind;
  new_symbol->is_entry = 0;
  new_symbol->next = NULL;

  if (*head == NULL)
    {
      *head = new_symbol;
    }
  else
    {
      last = *head;
      while (last->next != NULL)
        {
          last = last->next;
        }
      last->next = new_symbol;
    }

  return 1;
}

/* Marks a symbol as entry. */
int mark_entry(Symbol *head, const char *name)
{
  Symbol *symbol;

  symbol = find_symbol(head, name);
  if (symbol == NULL)
    {
      return 0;
    }

  symbol->is_entry = 1;
  return 1;
}

/* Adds ICF to the address of every data symbol. */
void update_data_symbols(Symbol *head, int ICF)
{
  while (head != NULL)
    {
      if (head->kind == SYMBOL_DATA)
        {
          head->value += ICF;
        }
      head = head->next;
    }
}

/* Frees the whole symbol table. */
void free_symbols(Symbol *head)
{
  Symbol *next;

  while (head != NULL)
    {
      next = head->next;
      free(head);
      head = next;
    }
}

/* Checks if a name is an instruction name. */
static int is_operation_name(const char *name)
{
  const char *operations[] = {
    "add", "sub", "and", "or", "nor",
    "move", "mvhi", "mvlo",
    "addi", "subi", "andi", "ori", "nori",
    "bne", "beq", "blt", "bgt",
    "lb", "sb", "lw", "sw", "lh", "sh",
    "jmp", "la", "call", "hlt",
    NULL
  };
  int i;

  for (i = 0; operations[i] != NULL; i++)
    {
      if (strcmp(name, operations[i]) == 0)
        {
          return 1;
        }
    }

  return 0;
}

/* Checks if a name is reserved by the assembler. */
int is_reserved_word(const char *name)
{
  const char *other_names[] = {
    "db", "dh", "dw", "asciz", "entry", "extern",
    "mcro", "mcroend",
    NULL
  };
  int i;

  if (is_operation_name(name) == 1)
    {
      return 1;
    }

  for (i = 0; other_names[i] != NULL; i++)
    {
      if (strcmp(name, other_names[i]) == 0)
        {
          return 1;
        }
    }

  return 0;
}

/* Checks if a name can be used as a label. */
int valid_label_name(const char *name, const char **message)
{
  int length;
  int i;

  length = (int)strlen(name);

  if (length == 0)
    {
      *message = "a label was expected before the ':'";
      return 0;
    }
  if (length > MAX_LABEL_LENGTH)
    {
      *message = "a label may hold at most 31 characters";
      return 0;
    }
  if (isalpha((unsigned char)name[0]) == 0)
    {
      *message = "a label must open with a letter";
      return 0;
    }

  for (i = 1; i < length; i++)
    {
      if (isalnum((unsigned char)name[i]) == 0)
        {
          *message = "a label may hold letters and digits only";
          return 0;
        }
    }

  if (is_reserved_word(name) == 1)
    {
      *message = "a label may not be a reserved word of the language";
      return 0;
    }

  *message = NULL;
  return 1;
}
