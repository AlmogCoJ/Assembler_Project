#ifndef INSTR_F_F_H
#define INSTR_F_F_H

#include "instructions_f.h"
#include "symbols_table.h"

typedef struct
{
    int reg1;
    int reg2;
    int reg3;
    long imm1;
    char label[MAX_LABEL_LENGTH + 1]; /* form ido -- symbol_table*/
    int is_reg;
} Operand;


void extract_insdata(Operand *curr_ope , const char *line ,const Instruction *ins )

#endif
