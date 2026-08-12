#ifndef FIRST_PASS_H
#define FIRST_PASS_H

#include <stdio.h>
#include "symbol_table.h"
#include "data_image.h"

/* 80 source characters, optional '\r', '\n' and '\0'. */
#define FIRST_PASS_MAX_LINE 83
#define FIRST_PASS_IC_START 100
#define FIRST_PASS_INSTRUCTION_SIZE 4

/* Runs the first pass on one open .am file.
   Builds the symbol table and data image and saves the final IC and DC.
   Returns 1 if an error was found, otherwise 0. */
int first_pass(FILE *input, Symbol **table, Data_image *image,
               int *ICF, int *DCF);

#endif
