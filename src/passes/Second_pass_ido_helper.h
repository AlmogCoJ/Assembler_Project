/* Second_pass_ido_helper.h
Header file for Second_pass_ido_helper.
This module handles .entry directives during the second pass, after the symbol
table is complete.
 */

#ifndef SECOND_PASS_IDO_HELPER_H
#define SECOND_PASS_IDO_HELPER_H

#include "symbol_table.h"

/* Checks one .entry line and marks its symbol. */
void handle_entry(Symbol *table, const char *line, int operands_at,
                  int line_number, int *error);

#endif
