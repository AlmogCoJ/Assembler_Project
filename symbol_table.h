#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#define MAX_LABEL_LENGTH 31 /* longest symbol name, not counting '\0' */

typedef enum /* what the address kept in a symbol points at */
{
  SYMBOL_CODE,    /* the symbol marks an instruction */
  SYMBOL_DATA,    /* the symbol marks data */
  SYMBOL_EXTERNAL /* the symbol is defined in another source file */
}Symbol_kind;

typedef struct symbol
{
  char name[MAX_LABEL_LENGTH + 1];
  int value;
  Symbol_kind kind; /* where the symbol sits: code, data or another file */
  int is_entry;     /* 1 when a .entry directive named this symbol */
  struct symbol *next;
}Symbol;

/*-----prototypes---------*/

/* Looks for a symbol by its name.
   receives: the head of the table, which may be NULL when the table is
             empty, and the name to look for.
   returns : a pointer to the symbol that carries that name, or NULL when
             the name is not in the table. */
Symbol *find_symbol(Symbol *head, const char *name);

/* Adds a new symbol at the end of the table.
   receives: the address of the head, so that the first symbol can be
             attached to an empty table, the name of the symbol, its value
             and its kind. the name must be at most MAX_LABEL_LENGTH
             characters long, and the caller must have checked that it is
             not already in the table.
   returns : 1 when the symbol was added, 0 when memory ran out. */
int add_symbol(Symbol **head, const char *name, int value, Symbol_kind kind);

/* Tells whether a name may be used as a symbol.
   receives: the name to check, and the address of a pointer that receives
             the reason it was refused. neither may be NULL.
   returns : 1 when the name is legal, 0 when it is not. on 0 the message
             points at a constant string explaining which rule was broken,
             and on 1 it is set to NULL. */
int valid_label_name(const char *name, const char **message);

/* Tells whether a name is a reserved word of the assembly language.
   receives: the name to check. must not be NULL.
   returns : 1 when the name is reserved, 0 when it is free to use.
             the comparison is case sensitive. */
int is_reserved_word(const char *name);

/* Releases every link of the table.
   receives: the head of the table. may be NULL, and then nothing is done. */
void free_symbols(Symbol *head);

/* Prints the whole table. used for testing only.
   receives: the head of the table. may be NULL. */
void print_symbols(Symbol *head);

/* Returns a printable name for a symbol kind. used for testing only. */
const char *symbol_kind_name(Symbol_kind kind);


/* Marks a symbol as one that other files may use. Called by the second pass
   when it meets a .entry directive.
   receives: the head of the table, and the name from the directive.
   returns : 1 when the symbol was found and marked, 0 when it is not in the
             table, which the caller reports as an error. */
int mark_entry(Symbol *head, const char *name);

/* Adds the final value of IC to every data symbol, because the data image
   sits in memory right after the code image and its real address is only
   known once the whole file was read. Step 19 of the booklet's algorithm.
   receives: the head of the table, and ICF. */
void update_data_symbols(Symbol *head, int icf);

#endif
