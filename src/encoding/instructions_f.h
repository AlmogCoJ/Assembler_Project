#ifndef INSTR_F_H
#define INSTR_F_H

#define R 1
#define I 2
#define J 3

#define REG_REG_REG 1
#define REG_REG 2

#define REG_IMM_REG 3
#define REG_REG_LABEL 4

#define LABEL_OR_REG 5
#define LABEL 6
#define NONE 0

#define IMM_MIN -32768
#define IMM_MAX 32767
#define IMM_FAIL 32768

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

int store_ins_name(const char *line , char *name);

#endif
