#ifndef INSTR_F_H
#define INSTR_F_H


typedef struct
{
    const char *name;
    int format;
    int funct;
    int opcode;
    int operand_count;
    int operand_pattern;
} Instruction;

const Instruction *find_ins(const char *name);

int ins_check(const char *line ,const Instruction *ins);

int check_reg(const char *line , int *pos);

long check_imm(const char *line , int *pos);

#endif
