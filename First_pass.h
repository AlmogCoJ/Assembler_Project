#ifndef FIRST_PASS_H
#define FIRST_PASS_H

#include "symbol_table.h"
#include "data_image.h"
#include "Pre_assembler.h"

typedef struct 
{
  Symbol *table;
  Data_image data_image;
  unsigned char *code_image;
  int code_size;
  int ICF;
  int DCF;S
}First_pass_result;

int first_pass(const char *am_file, First_pass_result *result,const Macro *mcros, int mcros_count);
int comment_line (const char *line);
int empty_line(const char *line);

#endif
