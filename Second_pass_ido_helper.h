#ifndef SECOND_PASS_IDO_HELPERS_H
#define SECOND_PASS_IDO_HELPERS_H

#include "symbol_table.h"

/* Checks one .entry line and marks its symbol. */
void handle_entry(Symbol *table, const char *line, int operands_at,
                  int line_number, int *error);

#endif
