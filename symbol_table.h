/* symbol_table.h
Header file for symbol_table.
This module stores the labels found in the first pass, together with their
address and type. It also lets the second pass find labels by name.
 */

#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#define MAX_LABEL_LENGTH 31

/* The place that a symbol points to. */
typedef enum
{
  SYMBOL_CODE,
  SYMBOL_DATA,
  SYMBOL_EXTERNAL
} Symbol_kind;

typedef struct symbol
{
  char name[MAX_LABEL_LENGTH + 1];
  int value;
  Symbol_kind kind;
  int is_entry;
  struct symbol *next;
} Symbol;

/* Looks for a symbol by name.
   Returns the symbol, or NULL if it was not found. */
Symbol *find_symbol(Symbol *head, const char *name);

/* Adds a symbol to the end of the table.
   The caller must check the name and make sure it is not already used.
   Returns 1 if it was added, or 0 if memory allocation failed. */
int add_symbol(Symbol **head, const char *name, int value, Symbol_kind kind);

/* Checks if a name can be used as a label.
   Returns 1 if it is legal. On an error, message explains the problem. */
int valid_label_name(const char *name, const char **message);

/* Returns 1 if the name is reserved by the assembler, otherwise 0. */
int is_reserved_word(const char *name);

/* Frees the whole symbol table. */
void free_symbols(Symbol *head);

/* Marks a symbol as entry.
   Returns 1 if the symbol was found, otherwise 0. */
int mark_entry(Symbol *head, const char *name);

/* Adds ICF to the address of every data symbol. */
void update_data_symbols(Symbol *head, int ICF);

int add_label(Symbol **table, const char *label, int value,
              Symbol_kind symbol_kind, int line_number, int *error);

int handle_extern(Symbol **table, const char *line, int operands_at,
                  int line_number, int *error);

#endif
