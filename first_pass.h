#ifndef FIRST_PASS_H
#define FIRST_PASS_H

#include <stdio.h>
#include "symbol_table.h"
#include "data_image.h"

#define FIRST_PASS_MAX_LINE 83 /* 80 source characters, optional '\r',
                                  '\n' and '\0' */
#define FIRST_PASS_IC_START 100
#define FIRST_PASS_INSTRUCTION_SIZE 4

/* Runs the first pass on one expanded source file.
   receives: the open .am file, the address of the symbol-table head, the
             data image, and addresses that receive ICF and DCF. the table is
             initialized here and belongs to the caller after the pass ends.
   returns : 1 when an error was found, 0 when the pass ended cleanly.

   This pass currently builds the parts that do not depend on the instruction
   table: labels, .extern symbols, data directives, ICF and DCF. Instruction
   lines only advance IC by four bytes until the instruction table and encoder
   module are connected. */
int first_pass(FILE *input, Symbol **table, Data_image *image,
               int *icf, int *dcf);
#endif
