/* symbol_table.c
   The symbol table of the assembler.
   Every label that the first pass finds in the source file is kept here,
   together with the address that was given to it and the kind of thing it
   marks. The second pass then looks up the address of any label by name.

   The table is a linked list because the number of labels in a source file
   is not known in advance. Each link is allocated on its own, and new links
   are attached at the end, so the table keeps the order in which the labels
   were found in the source file. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol_table.h"
#include <ctype.h>

/* find_symbol
   receives: the head of the symbol table, which may be NULL, and a name.
   returns : a pointer to the symbol that carries that name, or NULL if the
             name is not in the table.
   algorithm: walks the links one after another and compares the names.
              head is a local copy of the pointer, so moving it does not
              change the table of the caller. */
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
   receives: the address of the table head, the name of the new symbol, its
             value and its kind. the head may point to NULL, which means the
             table is still empty. the name must be at most
             MAX_LABEL_LENGTH characters long, and the caller must have
             checked that it is not already in the table.
   returns : 1 when the symbol was added, 0 when memory could not be
             allocated.
   algorithm: allocates one link and fills it. an empty table receives the
              new link as its head, otherwise the list is walked to its last
              link and the new one is attached after it. the address of the
              head is received, and not the head itself, because attaching
              the first link changes the head of the caller. */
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
  new_symbol->is_entry = 0; /* only a .entry directive turns this on */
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

/* Adds ICF to the value of every data symbol. Step 19 of the algorithm. */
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

/* free_symbols
   receives: the head of the table. may be NULL, and then nothing is done.
   algorithm: the address of the next link is kept before the current link
              is released, because a link may not be read after it was
              freed. */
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

/* symbol_kind_name
   receives: a symbol kind.
   returns : a printable name for that kind. used for testing only. */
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
