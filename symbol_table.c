/* symbol_table.c
   This file keeps all the labels that were found in the source file.
   For each label we save its name, value and kind.

   I used a linked list because I dont know in advance how many labels
   the source file will have. New symbols are added to the end of the list. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol_table.h"
#include <ctype.h>

/* find_symbol
   Looks for a symbol by name returns a pointer to it if it exists, or NULL if it was not found. */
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

/* add_symbol
   Adds a new symbol to the end of the table.
   The caller should already check that the name is legal and not already used.
   Returns 1 if the symbol was added, or 0 if malloc failed. */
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
  new_symbol->is_entry = 0; /* .entry can turn this on later */
  new_symbol->next = NULL;

  if (*head == NULL)
    {
      *head = new_symbol;
    }
  else
    {
      /* stop on the last link, that is the one whose next is empty */
      last = *head;
      while (last->next != NULL)
        {
          last = last->next;
        }
      last->next = new_symbol;
    }
  return 1;
}

/* Marks a symbol as one that other files may use. */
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

/* Adds ICF to every data symbol, as required at the end of the first pass. */
void update_data_symbols(Symbol *head, int icf)
{
  while (head != NULL)
    {
      if (head->kind == SYMBOL_DATA)
        {
          head->value += icf;
        }
      head = head->next;
    }
}

/* Frees all the symbols in the table. */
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

/* Returns a short name for the symbol kind. mostly used for testing. */
const char *symbol_kind_name(Symbol_kind kind)
{
  if (kind == SYMBOL_CODE)
    {
      return "code";
    }
  if (kind == SYMBOL_DATA)
    {
      return "data";
    }
  return "external";
}

/* Prints the whole table. used for testing only. */
void print_symbols(Symbol *head)
{
  printf("%-12s %-6s %s\n", "SYMBOL", "VALUE", "KIND");
  while (head != NULL)
    {
      printf("%-12s %-6d %s", head->name, head->value,
             symbol_kind_name(head->kind));
      if (head->is_entry)
        {
          printf(", entry");
        }
      putchar('\n');
      head = head->next;
    }
}

/* is_operation_name
   receives: a name. must not be NULL.
   returns : 1 when the name is one of the operation names of the machine,
             0 when it is not.
   to do: the operation names belong to the module that holds the
          instruction table. when that module is ready, the whole body of
          this function becomes one line:
              return find_ins(name) != NULL;
          the list below is here only so that the symbol table can be
          tested before that module exists. */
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

/* is_reserved_word
   receives: a name. must not be NULL.
   returns : 1 when the name is a reserved word of the assembly language,
             0 when it is free to be used as a label.
   algorithm: an operation name is refused by is_operation_name, and the
             directive names and the two macro keywords are checked here.
             the comparison is case sensitive, because the booklet refuses
             add and asciz but allows Add and ASCiz. the directive names are
             kept without their leading dot, because a label holds letters
             and digits only and could never carry one. */
int is_reserved_word(const char *name)
{
  const char *others[] = {
    "db", "dh", "dw", "asciz", "entry", "extern",
    "mcro", "mcroend",
    NULL
  };
  int i;

  if (is_operation_name(name))
    {
      return 1;
    }

  for (i = 0; others[i] != NULL; i++)
    {
      if (strcmp(name, others[i]) == 0)
        {
          return 1;
        }
    }
  return 0;
}

/* valid_label_name
   receives: a name, taken from a label definition or from the operand of an
             .extern or an .entry directive, and the address of a pointer
             that receives the reason the name was refused. neither may be
             NULL.
   returns : 1 when the name may be used as a symbol, 0 when it may not.
             when 0 is returned, message points at a constant string that
             says which rule was broken, so that the caller can print it
             together with the number of the line. when 1 is returned,
             message is set to NULL.
   algorithm: the rules of the booklet are checked one after another, from
             the cheapest to the most expensive, and the first rule that
             fails decides the message. */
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
  if (!isalpha((unsigned char)name[0]))
    {
      *message = "a label must open with a letter";
      return 0;
    }
  for (i = 1; i < length; i++)
    {
      if (!isalnum((unsigned char)name[i]))
        {
          *message = "a label may hold letters and digits only";
          return 0;
        }
    }
  if (is_reserved_word(name))
    {
      *message = "a label may not be a reserved word of the language";
      return 0;
    }

  *message = NULL;
  return 1;
}
