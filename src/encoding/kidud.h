#ifndef KIDUD_H
#define KIDUD_H

#include "instructions_f.h"
#include "instructions_f_f.h"

#define KODE_SIZE 4

unsigned long kidud_instruction(const Instruction *ins , const Operand *curr_ope);

int store_kode(unsigned char **code_image , int *code_size , unsigned long kode);

void update_i_label(unsigned char *code_image , int code_i, long distance);
void update_j_label(unsigned char *code_image, int code_i, unsigned long address);

#endif
